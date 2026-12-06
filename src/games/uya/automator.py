#!/usr/bin/env python3
"""Batch-integrate verified leaf functions into the Metropolis overlay split.

For each address-contiguous group of not-yet-integrated candidates this writes a
C shelf, inserts the matching boundaries into level44_metropolis.yaml, re-splits,
runs the full build gate, and keeps the change only if the rebuilt image is still
byte-identical to retail. Anything else is reverted.

    python3 automator.py                 # dry run: show what would be attempted
    python3 automator.py --apply         # actually integrate
    python3 automator.py --apply --limit 1

IMPORTANT -- what this tool does and does not prove
---------------------------------------------------
The build gate proves the *bytes* are right. It does not prove the *prototype*
is right: argument count, pointer vs integer roles, signedness, float ABI and
unused-but-required callback parameters are all invisible to a byte comparison.
Task 07's prototype gate (inspect call sites and function-table references
before integrating) still has to be done by a human or by a reviewing agent.
Treat a green run here as "safe to review", not "done".

Naming
------
Trailing asm subsegments are named  <dir>/0x<ROM>__<descriptor>  where the
descriptor is the first function the subsegment contains, taken from the splat
symbol file, with the universal _Metropolis suffix dropped and clamped. The
address prefix carries uniqueness, so clamping can never collide. Do not
reintroduce the old cumulative "_after_<function>" chaining: it grew one
component per shelf and reached 255 characters, exactly Linux NAME_MAX, at
which point `splat split` fails outright.
"""

from __future__ import annotations

import argparse
import fcntl
import json
import os
import re
import shutil
import subprocess
import sys

UYA_ROOT = os.path.dirname(os.path.abspath(__file__))
YAML_PATH = "config/overlays/level44_metropolis.yaml"
SYMBOLS_PATH = "config/overlays/level44_metropolis_symbols.txt"
C_OUT_DIR = "code/overlays/level44_metropolis/game"
BUILD_SCRIPT = "config/overlays/build_level44_metropolis.py"

DEFAULT_MANIFEST = (
    "/mnt/c/Users/Max/Documents/uya_decomp_local/.agents/results/"
    "01_exact_c_leaf_harvest.md"
)

VRAM_BASE, ROM_BASE = 0x003BC400, 0x17A880
CLAMP = 40


def vram_to_rom(vram: int) -> int:
    return vram - VRAM_BASE + ROM_BASE


# --------------------------------------------------------------------------
# inputs
# --------------------------------------------------------------------------
def load_manifest(path: str) -> list[dict]:
    """Task 01's machine-checkable manifest: the authoritative candidate list.

    Read directly rather than via a hand-maintained candidates.json so there is
    no second copy to drift out of sync.
    """
    if path.endswith(".json"):
        with open(path, encoding="utf-8") as f:
            return json.load(f)

    out, in_fence = [], False
    with open(path, encoding="utf-8") as f:
        for line in f:
            if line.startswith("```jsonl"):
                in_fence = True
                continue
            if in_fence and line.startswith("```"):
                if out:
                    break
                in_fence = False
                continue
            if in_fence and line.lstrip().startswith("{"):
                out.append(json.loads(line))
    return out


def load_symbols(path: str) -> dict[int, str]:
    syms = {}
    with open(path, encoding="utf-8") as f:
        for line in f:
            m = re.match(r"(\w+)\s*=\s*(0x[0-9A-Fa-f]+);\s*//\s*type:func", line.strip())
            if m:
                syms[int(m.group(2), 16)] = m.group(1)
    return syms


def parse_subsegments(path: str) -> list[tuple[int, int, str, str]]:
    """-> [(line_index, rom_start, kind, name)] in file order."""
    subs = []
    with open(path, encoding="utf-8") as f:
        for i, line in enumerate(f):
            m = re.match(r"\s*-\s*\[(0x[0-9A-Fa-f]+),\s*([^,\]]+),\s*([^\]]+)\]", line)
            if m:
                subs.append((i, int(m.group(1), 16), m.group(2).strip(), m.group(3).strip()))
    return subs


# --------------------------------------------------------------------------
# naming
# --------------------------------------------------------------------------
def descriptor_for(rom: int, syms: dict[int, str], next_rom: int | None) -> str:
    v0 = rom - ROM_BASE + VRAM_BASE
    v1 = (next_rom - ROM_BASE + VRAM_BASE) if next_rom else None
    for addr in sorted(syms):
        if addr >= v0 and (v1 is None or addr < v1):
            name = syms[addr]
            if name.endswith("_Metropolis"):
                name = name[: -len("_Metropolis")]
            return name[:CLAMP]
    return "pad"


def asm_name(rom: int, syms: dict[int, str], next_rom: int | None, old_name: str) -> str:
    prefix = f"{old_name.rsplit('/', 1)[0]}/" if "/" in old_name else "text_"
    return f"{prefix}0x{rom:06X}__{descriptor_for(rom, syms, next_rom)}"


ASM_ROOT = os.path.join(UYA_ROOT, "code", "asm", "overlays", "level44_metropolis")
ORPHAN_DIR = os.path.join(UYA_ROOT, "..", "..", "..", "scratch", "asm_orphans")


def sweep_orphans() -> int:
    """Move .s files that no subsegment names out of the asm tree.

    A reverted attempt leaves behind the .s its trailing subsegment generated.
    Restoring the YAML does not delete it, and every .s under the asm root is
    assembled and linked, so without this a failed attempt silently poisons all
    later builds. The build refuses to run while any orphan is present.
    """
    named = set()
    for line in open(YAML_PATH, encoding="utf-8"):
        m = re.match(r"\s*-\s*\[0x[0-9A-Fa-f]+,\s*asm,\s*([^\]]+)\]", line)
        if m:
            named.add(m.group(1).strip().replace("/", os.sep))
    moved = 0
    os.makedirs(ORPHAN_DIR, exist_ok=True)
    for root, _, files in os.walk(ASM_ROOT):
        parts = os.path.relpath(root, ASM_ROOT).split(os.sep)
        if {"matchings", "nonmatchings", "build"} & set(parts):
            continue
        for f in files:
            if not f.endswith(".s"):
                continue
            rel = os.path.relpath(os.path.join(root, f), ASM_ROOT)[:-2]
            if rel in named:
                continue
            shutil.move(os.path.join(root, f),
                        os.path.join(ORPHAN_DIR, rel.replace(os.sep, "__") + ".s"))
            moved += 1
    if moved:
        print(f"  swept {moved} orphaned .s")
    return moved


DECL_RE = re.compile(r"^\s*(typedef|extern)\b.*;\s*$")
DEFN_RE = re.compile(r"\b(\w+)\s*\([^;{)]*\)\s*\{")


def rename_to_canonical(c_source: str, canonical: str) -> tuple[str, str | None]:
    """Make the shelf define the symbol the rest of the build expects.

    Manifest sources often name the function generically -- `fn` for trivial
    bodies, or a leftover placeholder. Written verbatim the shelf defines that
    name instead of the real one, which the whole-image gate does not catch,
    because the linker script places by object rather than by symbol. It also
    makes several entries in one group collide, since they are all called `fn`.

    `canonical` must come from symbols.txt, not from the manifest's `name`.
    Splat generates the surrounding assembly against symbols.txt, so calls
    resolve to that spelling; defining a nicer name from the Ghidra TSV instead
    leaves the referenced symbol undefined and the link fails. Where the two
    disagree the fix is to regenerate symbols.txt from the TSV, so the assembly
    and the shelf move together.
    """
    if canonical in c_source:
        return c_source, None
    externs = {m.group(1) for line in c_source.splitlines()
               if line.lstrip().startswith("extern")
               for m in [re.search(r"\b(\w+)\s*\(", line)] if m}
    names = [m.group(1) for m in DEFN_RE.finditer(c_source)
             if m.group(1) not in externs and m.group(1) not in ("if", "while", "for", "switch")]
    if len(set(names)) != 1:
        return c_source, f"cannot identify the defined function (found {sorted(set(names))})"
    return re.sub(rf"\b{re.escape(names[0])}\b", canonical, c_source), None


def merge_bodies(bodies: list[str]) -> str:
    """Concatenate shelf members, emitting each distinct declaration once.

    Manifest entries are self-contained, so several in one group typically
    repeat the same `typedef struct Moby ...;`. Concatenating verbatim is a
    redefinition error. Only exactly-identical declaration lines are collapsed;
    two different structs sharing a name are left alone so the combined
    verification rejects the group instead of silently picking one.
    """
    if len(bodies) == 1:
        return bodies[0].rstrip("\n") + "\n"
    decls, rest = [], []
    for body in bodies:
        kept = []
        for line in body.splitlines():
            if DECL_RE.match(line):
                if line not in decls:
                    decls.append(line)
            else:
                kept.append(line)
        rest.append("\n".join(kept).strip("\n"))
    head = "\n".join(decls)
    return (head + "\n\n" if head else "") + "\n\n".join(rest) + "\n"


def load_externs_fragment() -> set[str]:
    """Symbol names the tracked externs fragment already defines."""
    path = os.path.join(UYA_ROOT, "config", "overlays",
                        "level44_metropolis_externs.ld")
    if not os.path.exists(path):
        return set()
    return set(re.findall(r"^\s*(\w+)\s*=", open(path, encoding="utf-8").read(), re.M))


def resolve_externs(c_source: str, defsyms: dict, syms: dict[int, str]) -> tuple[str, list[str]]:
    """Rewrite t_<addr> function aliases to the canonical name at that address.

    The manifest records calls as `extern RET t_<addr>(...)` because the harvest
    linked with --defsym. In the real build those addresses already carry
    canonical names, and functions are deliberately kept out of the externs
    fragment -- so the alias would not link, and calling the real name reads as
    a genuine cross-reference. Data externs are left alone; the fragment
    defines those.
    """
    defined = load_externs_fragment()
    unresolved = []
    for name, addr in (defsyms or {}).items():
        a = int(str(addr).replace("0x", ""), 16)
        canon = syms.get(a)
        if canon:
            c_source = re.sub(rf"\b{re.escape(name)}\b", canon, c_source)
        elif name in defined:
            pass                       # the externs fragment supplies this one
        elif not name.startswith(("g_", "__gp", "D_")):
            unresolved.append(f"{name}=0x{a:x}")
    return c_source, unresolved


SUBSYSTEMS = [
    ("stream", ("stream",)),
    ("ui", ("ui", "menu", "widget", "font", "gui")),
    ("effects", ("effect",)),
    ("guber", ("moby", "player", "weapon", "guber", "oclass", "turret", "hovership")),
]


def get_subsystem(name: str) -> str:
    """Heuristic only -- verify the placement is sensible before committing."""
    low = name.lower()
    for subsystem, keys in SUBSYSTEMS:
        if any(k in low for k in keys):
            return subsystem
    return "misc"


INSN_RE = re.compile(r"^\s*([0-9a-f]+):\s+([0-9a-f]{8})\s")
FUNCSYM_RE = re.compile(r"^\s*\d+:\s+([0-9a-f]+)\s+(\d+)\s+FUNC\s")
INC_FLAG = "-I" + os.path.join(UYA_ROOT, "code", "include")
CFLAGS = ["-c", "-G8", "-O2", "-ffast-math", "-fno-exceptions", "-fno-reorder-blocks", INC_FLAG]
PROFILE_CFLAGS = {
    "shared": CFLAGS,
    "o1": ["-c", "-G8", "-O1", "-falign-functions=8", "-ffast-math", "-fno-exceptions", "-fno-reorder-blocks", INC_FLAG],
    "g0": ["-c", "-G0", "-O2", "-ffast-math", "-fno-exceptions", "-fno-reorder-blocks", INC_FLAG],
    "packed_frame": [
        "-c", "-G8", "-O2", "-march=r4000", "-mtune=r5900", "-mfp32",
        "-ffast-math", "-fno-exceptions", "-fno-reorder-blocks", INC_FLAG,
    ],
}


def verify_words(c_source: str, want: list[str], profile: str = "shared") -> tuple[bool, str]:
    """Compile in isolation and compare against the recorded retail words.

    Run before any YAML edit so a bad entry costs nothing. Compares only words
    inside FUNC symbol ranges: the whole .text carries nop padding to 8-byte
    alignment, which would make every function whose size is not a multiple of
    8 look four bytes long.
    """
    import tempfile
    d = tempfile.mkdtemp()
    try:
        src, obj = os.path.join(d, "v.c"), os.path.join(d, "v.o")
        with open(src, "w", encoding="utf-8", newline="\n") as f:
            f.write(c_source)
        gcc = os.path.join(os.environ.get("PS2DEV_DIR",
                           os.path.expanduser("~/.local/ps2dev")), "ee", "bin", "ee-gcc")
        if profile not in PROFILE_CFLAGS:
            return False, f"unknown compile profile {profile}"
        r = subprocess.run([gcc] + PROFILE_CFLAGS[profile] + [src, "-o", obj],
                           capture_output=True, text=True)
        if r.returncode != 0:
            return False, "compile-error"
        dis = subprocess.run(["mips-linux-gnu-objdump", "-d", obj],
                             capture_output=True, text=True).stdout
        insns = {int(m.group(1), 16): m.group(2)
                 for m in (INSN_RE.match(l) for l in dis.splitlines()) if m}
        syms = subprocess.run(["mips-linux-gnu-readelf", "-sW", obj],
                              capture_output=True, text=True).stdout
        spans = [(int(m.group(1), 16), int(m.group(2)))
                 for m in (FUNCSYM_RE.match(l) for l in syms.splitlines())
                 if m and int(m.group(2))]
        # Words carrying a relocation are filled in at final link, so in an
        # isolated compile they read as zero and would look like mismatches.
        # Exclude them here and let the whole-image gate judge them.
        rel = subprocess.run(["mips-linux-gnu-readelf", "-rW", obj],
                             capture_output=True, text=True).stdout
        relocated = {int(m, 16) for m in
                     re.findall(r"^([0-9a-f]{8})\s+[0-9a-f]+\s+R_MIPS", rel, re.M)}

        got, mask = [], []
        for v, s in sorted(spans):
            for a in range(v, v + s, 4):
                if a in insns:
                    got.append(insns[a])
                    mask.append(a in relocated)
        want = [w.lower() for w in want]
        if len(got) != len(want):
            return False, f"size {len(got)*4}B vs {len(want)*4}B"
        diff = [i for i, (a, b) in enumerate(zip(got, want))
                if a != b and not mask[i]]
        if not diff:
            n = sum(mask)
            return True, f"exact ({n} relocated word(s) deferred)" if n else "exact"
        return False, f"{len(diff)} words differ"
    finally:
        shutil.rmtree(d, ignore_errors=True)


# --------------------------------------------------------------------------
# main
# --------------------------------------------------------------------------
def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--manifest", default=DEFAULT_MANIFEST)
    ap.add_argument("--apply", action="store_true", help="write changes (default: dry run)")
    ap.add_argument("--limit", type=int, default=0, help="stop after N successful groups")
    ap.add_argument(
        "--no-group",
        action="store_true",
        help="integrate adjacent candidates independently instead of merging their sources",
    )
    args = ap.parse_args()

    os.chdir(UYA_ROOT)
    lock_dir = os.path.join(UYA_ROOT, "build", "overlays", "level44_metropolis")
    os.makedirs(lock_dir, exist_ok=True)
    lock = open(os.path.join(lock_dir, ".automator.lock"), "a+", encoding="utf-8")
    try:
        fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
    except BlockingIOError:
        print("another automator process is active; refusing to touch the overlay YAML",
              file=sys.stderr)
        return 2
    if not os.path.exists(args.manifest):
        print(f"manifest not found: {args.manifest}", file=sys.stderr)
        return 2

    candidates = load_manifest(args.manifest)
    syms = load_symbols(SYMBOLS_PATH)
    subs = parse_subsegments(YAML_PATH)

    # Already integrated == covered by a `c` subsegment. Derived from the YAML
    # so it cannot go stale the way a hardcoded id list does.
    starts = sorted(s[1] for s in subs)
    integrated: set[int] = set()
    for _, rom, kind, _ in subs:
        if kind != "c":
            continue
        nxt = [s for s in starts if s > rom]
        end = nxt[0] if nxt else rom
        for c in candidates:
            if rom <= vram_to_rom(int(c["address"], 16)) < end:
                integrated.add(int(c["address"], 16))

    pending = [
        c for c in candidates
        if int(c["address"], 16) not in integrated and c.get("c_source")
    ]
    pending.sort(key=lambda c: int(c["address"], 16))

    groups, cur = [], []
    for c in pending:
        addr = int(c["address"], 16)
        if (not args.no_group and cur
                and cur[-1].get("compile_profile", "shared") == c.get("compile_profile", "shared")
                and int(cur[-1]["address"], 16) + cur[-1]["size"] == addr):
            cur.append(c)
        else:
            if cur:
                groups.append(cur)
            cur = [c]
    if cur:
        groups.append(cur)
    groups.sort(key=lambda g: (-len(g), -sum(x["size"] for x in g)))

    print(f"candidates: {len(candidates)}   already integrated: {len(integrated)}   "
          f"pending: {len(pending)}   groups: {len(groups)}")
    if not args.apply:
        print("\n(dry run -- pass --apply to integrate)\n")
        for g in groups[:20]:
            first = g[0]
            print(f"  {len(g):>2} fns  {sum(x['size'] for x in g):>3} B  "
                  f"{first['address']}  game/{get_subsystem(first['name'])}/"
                  f"{first['name'].replace('_Metropolis', '')}")
        return 0

    done = 0
    for group in groups:
        if args.limit and done >= args.limit:
            break
        first = group[0]
        subsystem = get_subsystem(first["name"])
        c_name = first["name"].replace("_Metropolis", "")
        c_dir = os.path.join(C_OUT_DIR, subsystem)
        os.makedirs(c_dir, exist_ok=True)
        c_path = os.path.join(c_dir, c_name + ".c")
        if os.path.exists(c_path):
            print(f"skip {c_name}: source already exists")
            continue

        rom_start = vram_to_rom(int(first["address"], 16))
        body_end = rom_start + sum(c["size"] for c in group)
        # The compiler pads .text to an 8-byte boundary, and retail did too, so
        # a shelf's subsegment must span to that boundary rather than stopping
        # at the last function body. Ending mid-padding makes the object overrun
        # the subsegment and the image mismatches -- every existing C shelf in
        # this overlay spans a multiple of 8.
        rom_end = (body_end + 7) & ~7
        next_fn = min((vram_to_rom(a) for a in syms
                       if vram_to_rom(a) >= body_end and vram_to_rom(a) > rom_start),
                      default=None)
        if next_fn is not None and rom_end > next_fn:
            print(f"skip {c_name}: padding to 0x{rom_end:X} would overrun the next "
                  f"function at 0x{next_fn:X}")
            continue

        # Resolve t_<addr> aliases, then prove every member reproduces before
        # touching the YAML. A failure here is a report defect to record, not a
        # candidate to force.
        bodies, bad = [], None
        for c in group:
            body, unresolved = resolve_externs(c["c_source"], c.get("link_defsyms"), syms)
            if unresolved:
                bad = f"{c['name']}: unresolved extern(s) {', '.join(unresolved)}"
                break
            # symbols.txt is the authority here, not the manifest name.
            wanted = syms.get(int(c["address"], 16), c["name"])
            body, why_name = rename_to_canonical(body, wanted)
            if why_name:
                bad = f"{c['name']}: {why_name}"
                break
            ok, why = verify_words(
                body, c["retail_words"], c.get("compile_profile", "shared")
            )
            if not ok:
                bad = f"{c['name']}: does not reproduce ({why})"
                break
            bodies.append(body)
        if bad:
            print(f"skip {c_name}: {bad}")
            continue

        # Individually-correct bodies can still fail once concatenated -- most
        # commonly because two entries each carry their own `typedef struct
        # Moby`. Where those declarations are textually identical, hoist one
        # copy; where they genuinely differ the duplicate remains and the
        # combined check below rejects the group for manual merging.
        shelf = merge_bodies(bodies)
        shelf_profile = first.get("compile_profile", "shared")
        if shelf_profile != "shared":
            shelf = f"/* shelf-compile-profile: {shelf_profile} */\n" + shelf
        if len(group) > 1:
            want = [w for c in group for w in c["retail_words"]]
            ok, why = verify_words(shelf, want, shelf_profile)
            if not ok:
                print(f"skip {c_name}: {len(group)} fns do not combine into one "
                      f"shelf ({why}) -- needs manual merge")
                continue

        with open(c_path, "w", encoding="utf-8", newline="\n") as f:
            f.write(shelf)

        shutil.copy(YAML_PATH, YAML_PATH + ".bak")
        with open(YAML_PATH, encoding="utf-8") as f:
            lines = f.readlines()

        cur_subs = parse_subsegments(YAML_PATH)
        inserted = False
        for idx, (line_idx, split_start, split_kind, split_name) in enumerate(cur_subs):
            next_start = cur_subs[idx + 1][1] if idx + 1 < len(cur_subs) else None
            if not (split_start <= rom_start and (next_start is None or next_start > rom_start)):
                continue
            if split_kind != "asm":
                print(f"skip {c_name}: target subsegment is {split_kind}, not asm")
                break
            if next_start is not None and rom_end > next_start:
                print(f"skip {c_name}: group overruns the subsegment it lands in")
                break

            indent = lines[line_idx][: lines[line_idx].find("-")]
            repl = []
            if split_start < rom_start:
                repl.append(f"{indent}- [0x{split_start:X}, asm, {split_name}]\n")
            repl.append(f"{indent}- [0x{rom_start:X}, c, game/{subsystem}/{c_name}]\n")
            if next_start is None or rom_end < next_start:
                trailing = asm_name(rom_end, syms, next_start, split_name)
                repl.append(f"{indent}- [0x{rom_end:X}, asm, {trailing}]\n")
            lines[line_idx] = "".join(repl)
            inserted = True
            break

        if not inserted:
            os.remove(c_path)
            os.remove(YAML_PATH + ".bak")
            continue

        with open(YAML_PATH, "w", encoding="utf-8", newline="\n") as f:
            f.writelines(lines)

        def revert(reason: str) -> None:
            print(f"{c_name}: {reason} -- reverting")
            shutil.copy(YAML_PATH + ".bak", YAML_PATH)
            os.remove(YAML_PATH + ".bak")
            if os.path.exists(c_path):
                os.remove(c_path)
            subprocess.run([sys.executable, "-m", "splat", "split", YAML_PATH,
                            "--disassemble-all"],
                           check=False, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
            sweep_orphans()

        try:
            subprocess.run([sys.executable, "-m", "splat", "split", YAML_PATH,
                            "--disassemble-all"],
                           check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
            # Turning an asm subsegment into a c one retires that subsegment's
            # name, orphaning the .s it generated. The build refuses to run
            # while an orphan is present, so sweep before building rather than
            # only on revert -- otherwise the guard fails the build and the
            # candidate looks like a mismatch when nothing is wrong with it.
            sweep_orphans()
            res = subprocess.run([sys.executable, BUILD_SCRIPT],
                                 capture_output=True, text=True)
            if "exact match: yes" in res.stdout:
                print(f"{c_name}: integrated {len(group)} fn / "
                      f"{sum(c['size'] for c in group)} B -- image still exact")
                os.remove(YAML_PATH + ".bak")
                done += 1
            else:
                output_lines = (res.stdout + "\n" + res.stderr).strip().splitlines()
                diagnostic_lines = [
                    line for line in output_lines
                    if re.search(
                        r"error|failed|undefined|original:|rebuilt:|exact match|"
                        r"traceback|overlap|section",
                        line,
                        re.I,
                    )
                ]
                diagnostic = "\n  ".join((diagnostic_lines or output_lines)[-12:])
                reason = "build gate failed"
                if diagnostic:
                    reason += "\n  " + diagnostic
                revert(reason)
        except Exception as exc:                                  # noqa: BLE001
            revert(f"error: {exc}")

    print(f"\nintegrated {done} group(s). Prototypes still need review -- see the "
          f"header note.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
