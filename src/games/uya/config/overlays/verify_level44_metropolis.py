#!/usr/bin/env python3
"""Static invariant checks for the Metropolis overlay reconstruction.

Byte-exactness is necessary but not sufficient. The linker script places objects
by filename, not by symbol, so a shelf can define the wrong symbol name and still
produce a byte-identical image -- right bytes, wrong meaning, and no existing gate
notices. Several other failure modes are equally silent. Each check below exists
because that failure actually happened and cost hours to find.

Run standalone, or let the build run it (it does, and refuses to proceed on a
failure):

    python3 config/overlays/verify_level44_metropolis.py
    python3 config/overlays/verify_level44_metropolis.py --totals

Exit code 0 = all invariants hold, 1 = at least one violated. Warnings do not
fail the build; they flag cross-pipeline drift this task does not own.
"""

from __future__ import annotations

import argparse
import json
import os
import re
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

UYA_ROOT = Path(__file__).resolve().parents[2]
NAME = "level44_metropolis"
YAML = UYA_ROOT / "config" / "overlays" / f"{NAME}.yaml"
LD = UYA_ROOT / "config" / "overlays" / f"{NAME}.ld"
SYMBOLS = UYA_ROOT / "config" / "overlays" / f"{NAME}_symbols.txt"
EXTERNS = UYA_ROOT / "config" / "overlays" / f"{NAME}_externs.ld"
SRC_ROOT = UYA_ROOT / "code" / "overlays" / NAME
ASM_ROOT = UYA_ROOT / "code" / "asm" / "overlays" / NAME
TSV = Path("/mnt/c/Users/Max/Documents/uya_decomp_local/decomp_exports/"
           "level44_overlay_wrench.elf.functions.tsv")

ROM_BASE, VRAM_BASE = 0x17A880, 0x003BC400

errors: list[str] = []
warnings: list[str] = []


def fail(check: str, detail: str) -> None:
    errors.append(f"[{check}] {detail}")


def warn(check: str, detail: str) -> None:
    warnings.append(f"[{check}] {detail}")


def rom_to_vram(rom: int) -> int:
    return rom - ROM_BASE + VRAM_BASE


# --------------------------------------------------------------------------
# inputs
# --------------------------------------------------------------------------
def load_subsegments() -> list[tuple[int, str, str]]:
    subs = []
    for line in YAML.read_text(encoding="utf-8").splitlines():
        m = re.match(r"\s*-\s*\[(0x[0-9A-Fa-f]+),\s*(\w+),\s*([^\]]+)\]", line)
        if m:
            subs.append((int(m.group(1), 16), m.group(2), m.group(3).strip()))
    subs.sort(key=lambda s: s[0])
    return subs


def load_symbols() -> dict[int, str]:
    syms = {}
    if not SYMBOLS.exists():
        return syms
    for line in SYMBOLS.read_text(encoding="utf-8").splitlines():
        m = re.match(r"(\w+)\s*=\s*(0x[0-9A-Fa-f]+);\s*//\s*type:func", line.strip())
        if m:
            syms[int(m.group(2), 16)] = m.group(1)
    return syms


# The brace may sit on the next line -- several shelves use Allman style, and
# requiring it on the signature line made this report five working shelves as
# defining nothing.
DEFN = re.compile(
    r"(?:^|\n)[ \t]*(?:static[ \t]+)?[A-Za-z_][\w \t\*]*?\b(\w+)[ \t]*"
    r"\([^;{)]*\)[ \t\r\n]*\{")
NOT_FUNCS = {"if", "while", "for", "switch", "return", "sizeof", "do"}


def shelf_definitions() -> dict[str, list[str]]:
    """-> {shelf path relative to SRC_ROOT (no suffix): [defined function names]}"""
    out = {}
    for path in sorted(SRC_ROOT.rglob("*.c")):
        # semantic/ reconstructions are not linked and own no subsegment, so the
        # shelf invariants do not apply to them. The prototype arity check below
        # still does -- caller evidence is just as valid for unlinked code.
        if "semantic" in path.relative_to(SRC_ROOT).parts:
            continue
        text = re.sub(r"/\*.*?\*/", "", path.read_text(encoding="utf-8", errors="replace"),
                      flags=re.S)
        text = re.sub(r"//[^\n]*", "", text)
        names = [m.group(1) for m in DEFN.finditer(text) if m.group(1) not in NOT_FUNCS]
        out[path.relative_to(SRC_ROOT).with_suffix("").as_posix()] = names
    return out


# --------------------------------------------------------------------------
# checks
# --------------------------------------------------------------------------
def check_boundaries(subs) -> None:
    """Monotonic, non-overlapping, and every C shelf spanning a multiple of 8.

    The compiler pads .text to an 8-byte boundary and so did retail. A shelf that
    stops at its last function body lets the object overrun the subsegment and the
    image mismatches -- this silently broke every early automator run.
    """
    seen = set()
    for i, (rom, kind, name) in enumerate(subs):
        if rom in seen:
            fail("boundaries", f"duplicate subsegment start 0x{rom:X} ({name})")
        seen.add(rom)
        if kind != "c":
            continue
        if i + 1 >= len(subs):
            fail("boundaries", f"C shelf {name} at 0x{rom:X} has no following subsegment")
            continue
        span = subs[i + 1][0] - rom
        if span <= 0:
            fail("boundaries", f"C shelf {name} at 0x{rom:X} has non-positive span")
        elif span % 8:
            fail("alignment",
                 f"C shelf {name} spans {span} bytes, not a multiple of 8 "
                 f"(0x{rom:X}..0x{subs[i+1][0]:X}) -- pad to the 8-byte boundary")


def check_shelf_symbols(subs, syms, defs) -> None:
    """Each C shelf must define the symbol Splat names at its address.

    The linker script places by object file, so defining a different name still
    yields a byte-identical image. This is the one wrong-but-green failure mode,
    and the reason it needs a check rather than trust. Where symbols.txt has no
    explicit entry, Splat's canonical spelling is ``func_<ADDRESS>``.
    """
    for i, (rom, kind, name) in enumerate(subs):
        if kind != "c":
            continue
        defined = defs.get(name)
        if defined is None:
            fail("shelf-source", f"YAML names C shelf {name} but no such .c file exists")
            continue
        if not defined:
            fail("shelf-source", f"C shelf {name} defines no functions")
            continue
        vram = rom_to_vram(rom)
        expected = syms.get(vram, f"func_{vram:08X}")
        if expected not in defined:
            fail("shelf-symbols",
                 f"shelf {name} starts at 0x{vram:X} where Splat expects "
                 f"`{expected}`, but the file defines {defined}. The image can still "
                 f"match byte-for-byte while the symbol is wrong -- generated assembly "
                 f"calls the canonical spelling.")


def check_stale_assembly(subs) -> None:
    """Any .s no subsegment names is still assembled and linked."""
    named = {n for _, k, n in subs if k == "asm"}
    if not ASM_ROOT.exists():
        return
    for path in sorted(ASM_ROOT.rglob("*.s")):
        rel_parts = path.relative_to(ASM_ROOT).parts
        if {"matchings", "nonmatchings", "build"} & set(rel_parts):
            continue
        rel = path.relative_to(ASM_ROOT).with_suffix("").as_posix()
        if rel not in named:
            fail("stale-asm",
                 f"{rel}.s is named by no subsegment but is still linked "
                 f"(-z muldefs hides it). Move it out of the asm tree.")


def check_linker_script(subs) -> None:
    """The generated .ld must agree with the YAML.

    An interrupted run can leave the .ld describing subsegments the YAML no longer
    has. The link then fails with a missing-object error that names neither cause
    nor remedy.
    """
    if not LD.exists():
        warn("linker-script", f"{LD.name} not generated yet; run splat")
        return
    text = LD.read_text(encoding="utf-8", errors="replace")
    referenced = set(re.findall(r"code/overlays/" + NAME + r"/([\w/]+)\.o", text))
    yaml_c = {n for _, k, n in subs if k == "c"}
    for missing in sorted(referenced - yaml_c):
        fail("linker-script",
             f"{LD.name} references {missing}.o but the YAML has no such C shelf "
             f"-- the script is stale, re-run splat")


def check_externs() -> None:
    """Data externs live in the fragment; functions must not."""
    if not EXTERNS.exists():
        return
    syms = load_symbols()
    for m in re.finditer(r"^\s*(\w+)\s*=\s*(0x[0-9A-Fa-f]+);", EXTERNS.read_text(
            encoding="utf-8"), re.M):
        name, addr = m.group(1), int(m.group(2), 16)
        if addr in syms:
            warn("externs",
                 f"{name} = 0x{addr:X} duplicates function `{syms[addr]}`; call the "
                 f"canonical name directly instead of aliasing it")


LEDGER_GEN = Path("/mnt/c/Users/Max/Documents/uya_decomp_local/scripts/build_leaf_ledger.py")


def check_ledger_current() -> None:
    """Warn when the integration ledger no longer matches the build.

    A stale ledger previously failed nothing, which is how integration counts
    drifted into four mutually inconsistent versions. This is a warning rather
    than an error because the ledger is legitimately stale between integrating a
    batch and regenerating it.
    """
    if not LEDGER_GEN.exists():
        return
    r = subprocess.run(["python3", str(LEDGER_GEN), "--check"],
                       capture_output=True, text=True)
    if r.returncode == 1:
        warn("ledger",
             "the integration ledger no longer matches the build -- run "
             "`python3 scripts/build_leaf_ledger.py` in uya_decomp_local")
    elif r.returncode != 0:
        # Exit 1 means stale; anything else means the check itself broke, and
        # reporting that as staleness sends the reader after the wrong problem.
        warn("ledger",
             f"the ledger check could not run (exit {r.returncode}): "
             f"{(r.stderr or '').strip().splitlines()[:1]}")


def check_symbols_vs_tsv(syms) -> None:
    """symbols.txt is generated from the Ghidra TSV and can fall behind it."""
    if not TSV.exists():
        return
    stale = 0
    for line in TSV.read_text(encoding="utf-8", errors="replace").splitlines():
        parts = line.split("\t")
        if len(parts) < 2:
            continue
        try:
            addr = int(parts[0], 16)
        except ValueError:
            continue
        tsv_name = parts[1].strip()
        have = syms.get(addr)
        if have and have != tsv_name and have.startswith("FUN_"):
            stale += 1
    if stale:
        warn("symbols-drift",
             f"{stale} address(es) carry a FUN_ placeholder in symbols.txt that the "
             f"Ghidra TSV has already named. Reconstruction source must keep spelling "
             f"the placeholder until symbols.txt is regenerated (Task 05).")


ARGS = ["$a0", "$a1", "$a2", "$a3"]
INSN = re.compile(r"/\*\s*[0-9A-Fa-f]+\s+[0-9A-Fa-f]+\s+[0-9A-Fa-f]+\s*\*/\s+(\S+)\s*(.*)")


def base_name(name: str) -> str:
    """Drop the overlay suffix so doc names and shelf symbols compare equal."""
    return name[:-len("_Metropolis")] if name.endswith("_Metropolis") else name


def hazard_functions() -> dict[str, str]:
    """-> {function name: source file} for every `hazard:` in the semantic tree.

    Read from the sources rather than from the generated ledger so this check has
    no dependency on the notes repository, and cannot go stale relative to the
    code it is guarding.
    """
    semantic = SRC_ROOT / "semantic"
    if not semantic.is_dir():
        return {}
    out: dict[str, str] = {}
    # Header blocks name the retail function without the overlay suffix
    # ("guberEventReadBytes  19 instructions") while shelves define the suffixed
    # symbol. Key on the base name so the two sides meet.
    head = re.compile(r"^\s*(?:/\*|\*)\s*(\w+)\s+\d+\s+instructions\s*$")
    for path in sorted(semantic.rglob("*.c")):
        cur = None
        for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
            m = head.match(line)
            if m:
                cur = base_name(m.group(1))
                continue
            if cur and re.match(r"^\s*\*\s*hazard\s*:", line):
                out[cur] = str(path.relative_to(SRC_ROOT)).replace("\\", "/")
                cur = None
            elif line.strip().startswith("*/"):
                cur = None
    return out


def check_hazard_promotion(defs) -> None:
    """Warn when a function carrying a recorded hazard enters the linked build.

    The hazard annotations describe unsafe behaviour in the ORIGINAL code that the
    semantic reconstructions reproduce faithfully. While semantic/ is excluded from
    linking that is inert. The moment such a function becomes a shelf it ships, and
    whoever promoted it should have seen decomp_notes/hazard_ledger.md first.

    Matched by function NAME, deliberately. Promotion usually means rewriting the
    function into a new shelf file, and a comment block -- including any #warning
    beside it -- is exactly what gets dropped in the move. The name survives.

    A warning rather than an error: promoting a hazardous function is allowed, it
    just may not happen silently.
    """
    hazards = hazard_functions()
    if not hazards:
        return
    for shelf, names in sorted(defs.items()):
        for name in names:
            key = base_name(name)
            if key in hazards:
                warn("hazard-promotion",
                     f"shelf {shelf} defines {name}, which carries a recorded "
                     f"hazard in {hazards[key]}; see decomp_notes/hazard_ledger.md")


STORE_OR_BRANCH = re.compile(r"^(s[bhwdq]|s[wd]c1|sq|sync|b|j|jr|jalr|beq|bne|blez|"
                             r"bgtz|bltz|bgez|beqz|bnez|bc1[tf])")


def registers_read(body) -> set:
    """Argument registers the body actually READS.

    A register a callee never reads cannot be one of its parameters, whatever the
    caller happened to leave in it. That is the disambiguator the arity check was
    missing: `guberSetLocalOwner` stores $a0 and $a1 to globals and then calls
    `guberObjectCreateDeferredMasters`, which takes none -- the registers are still
    live at the `jal` purely because nothing clobbered them.

    Inferring an argument COUNT from the callee is hopeless, as the check below
    says. Inferring that a specific register is untouched is not, and it is the only
    thing used here.

    Destination-first is the MIPS convention, so operand 0 is a write for everything
    except stores and branches, which read all of theirs.

    Only the FIRST appearance of each register counts. A callee that zeroes $a1 and
    then uses it as a loop counter reads it constantly and takes it from nobody --
    `playerWeaponEventQueueHasActiveSwitchLock` does exactly that, and an
    order-insensitive scan called it a parameter. The register file at entry is what
    a parameter is; anything after the first write belongs to the callee.
    """
    read = set()
    settled = set()
    for mnem, ops in body:
        if not ops:
            continue
        parts = [p.strip() for p in ops.split(",")]
        first_is_read = bool(STORE_OR_BRANCH.match(mnem))
        for idx, part in enumerate(parts):
            for reg in ARGS:
                if reg not in part:
                    continue
                i = ARGS.index(reg)
                if i in settled:
                    continue
                settled.add(i)
                # `off($a0)` is always a read, wherever it sits.
                if "(" in part or idx > 0 or first_is_read:
                    read.add(i)
    return read


def check_prototype_arity(defs) -> None:
    """Warn where every caller sets an argument register the prototype omits.

    Consensus across all call sites, $a0-$a3 only, contiguous prefix. Looser rules
    produce nonsense: $t0-$t3 double as temporaries, and inferring from the callee
    is hopeless because v0 is scratch and float returns use $f0.

    One callee-side fact is used, though: a register the body never reads is not a
    parameter. See registers_read().
    """
    if not ASM_ROOT.exists():
        return
    params: dict[str, int] = {}
    for path in sorted(SRC_ROOT.rglob("*.c")):
        text = re.sub(r"/\*.*?\*/", "", path.read_text(encoding="utf-8", errors="replace"),
                      flags=re.S)
        for m in re.finditer(
                r"(?:^|\n)[ \t]*(?:static[ \t]+)?[A-Za-z_][\w \t\*]*?\b(\w+)[ \t]*"
                r"\(([^;{)]*)\)[ \t\r\n]*\{", text):
            nm, ps = m.group(1), m.group(2).strip()
            if nm in NOT_FUNCS:
                continue
            if "semantic" in path.relative_to(SRC_ROOT).parts and nm in params:
                continue
            plist = [] if ps in ("", "void") else [p.strip() for p in ps.split(",")]
            params[nm] = sum(1 for p in plist
                             if not (re.search(r"\b(float|double)\b", p) and "*" not in p))

    sites: dict[str, list[set[int]]] = defaultdict(list)
    bodies: dict[str, list] = defaultdict(list)
    for path in sorted(ASM_ROOT.rglob("*.s")):
        if {"matchings", "nonmatchings", "build"} & set(path.relative_to(ASM_ROOT).parts):
            continue
        parsed = []
        # `glabel NAME` .. `endlabel NAME` rather than label-to-next-label: splat
        # cuts extra `func_ADDR` labels at some internal `j` targets, and stopping
        # at one would hide the rest of the body from registers_read().
        open_names: list[str] = []
        for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
            s = line.strip()
            g = re.match(r"glabel (\w+)", s)
            if g:
                open_names.append(g.group(1))
            e = re.match(r"endlabel (\w+)", s)
            if e and e.group(1) in open_names:
                open_names.remove(e.group(1))
            m = INSN.match(s)
            parsed.append((m.group(1), m.group(2).strip()) if m else None)
            if m:
                for nm in open_names:
                    bodies[nm].append((m.group(1), m.group(2).strip()))
        for i, item in enumerate(parsed):
            if not item or item[0] != "jal":
                continue
            callee = item[1].split()[0].strip()
            if callee not in params:
                continue
            used = set()
            for j in [i + 1] + list(range(i - 1, max(-1, i - 5), -1)):
                if j < 0 or j >= len(parsed) or not parsed[j]:
                    continue
                mnem, ops = parsed[j]
                if j != i + 1:
                    # Stop at any branch or call: instructions before one are not
                    # necessarily on the path here, and scanning past a branch
                    # attributed a neighbouring call's argument to this one.
                    if mnem.startswith(("b", "j")):
                        break
                    # A delay slot belongs to the instruction before it, so an
                    # argument set there is that call's, not ours. This is how a
                    # preceding `jal f / addiu $a0` pair leaked into this call.
                    prev = parsed[j - 1] if j - 1 >= 0 else None
                    if prev and prev[0].startswith(("b", "j")):
                        break
                dest = ops.split(",")[0].strip() if ops else ""
                if dest in ARGS:
                    used.add(ARGS.index(dest))
            sites[callee].append(used)

    for name, observed in sorted(sites.items()):
        common = set.intersection(*observed)
        if name in bodies:
            common &= registers_read(bodies[name])
        arity = 0
        while arity in common:
            arity += 1
        if arity > params[name]:
            warn("prototype",
                 f"{name}: every one of {len(observed)} caller(s) sets $a0..$a{arity-1} "
                 f"but the prototype declares {params[name]} integer parameter(s)")


def totals(subs, defs) -> dict:
    span = 0
    shelves = 0
    funcs = 0
    for i, (rom, kind, name) in enumerate(subs):
        if kind != "c" or i + 1 >= len(subs):
            continue
        shelves += 1
        span += subs[i + 1][0] - rom
        funcs += len(defs.get(name, []))
    return {"shelves": shelves, "functions": funcs, "span_bytes": span}


README = UYA_ROOT / "config" / "overlays" / "README.md"
BEGIN = "<!-- totals:begin (generated by verify_level44_metropolis.py --update-readme) -->"
END = "<!-- totals:end -->"


def update_readme(t: dict) -> int:
    """Rewrite the marked totals block in README.md.

    Only figures this repository can derive on its own: shelf, function and span
    counts. The body-versus-padding split needs the Task 01 manifest, which lives
    in the analysis repository, so the integration ledger owns that.

    These numbers were hand-maintained until they existed in four mutually
    inconsistent versions across this README, the ledger, the Task 07 brief and
    the report's own prose. Generate them; never type them.
    """
    if not README.exists():
        print(f"{README} not found", file=sys.stderr)
        return 1
    text = README.read_text(encoding="utf-8")
    block = (f"{BEGIN}\nThe split currently supplies **{t['functions']} functions** "
             f"across **{t['shelves']} C source shelves**, spanning "
             f"**{t['span_bytes']:,} bytes** of the text segment. The body-versus-"
             f"padding split is tracked in the integration ledger at\n"
             f"`uya_decomp_local/decomp_notes/metropolis_leaf_reconstruction.md`.\n{END}")
    if BEGIN in text and END in text:
        text = re.sub(re.escape(BEGIN) + r".*?" + re.escape(END), block, text, flags=re.S)
    else:
        print(f"no totals block in {README.name}; add the markers first", file=sys.stderr)
        return 1
    README.write_text(text, encoding="utf-8", newline="\n")
    print(f"updated totals in {README.name}: {t['functions']} functions, "
          f"{t['shelves']} shelves, {t['span_bytes']} bytes")
    return 0


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--totals", action="store_true",
                    help="print derived totals as JSON and exit")
    ap.add_argument("--update-readme", action="store_true",
                    help="rewrite the generated totals block in README.md")
    ap.add_argument("--quiet", action="store_true")
    args = ap.parse_args()

    subs = load_subsegments()
    syms = load_symbols()
    defs = shelf_definitions()

    if args.totals:
        print(json.dumps(totals(subs, defs), indent=1))
        return 0

    if args.update_readme:
        return update_readme(totals(subs, defs))

    check_boundaries(subs)
    check_shelf_symbols(subs, syms, defs)
    check_stale_assembly(subs)
    check_linker_script(subs)
    check_externs()
    check_symbols_vs_tsv(syms)
    check_ledger_current()
    check_prototype_arity(defs)
    check_hazard_promotion(defs)

    t = totals(subs, defs)
    if not args.quiet:
        print(f"C shelves {t['shelves']}, functions {t['functions']}, "
              f"span {t['span_bytes']} bytes")
    for w in warnings:
        print(f"warning: {w}")
    for e in errors:
        print(f"ERROR:   {e}", file=sys.stderr)
    if errors:
        print(f"\n{len(errors)} invariant(s) violated", file=sys.stderr)
        return 1
    if not args.quiet:
        print(f"invariants hold ({len(warnings)} warning(s))")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
