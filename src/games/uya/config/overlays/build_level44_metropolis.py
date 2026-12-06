#!/usr/bin/env python3
"""Build and byte-compare the split UYA Metropolis multiplayer overlay."""

from __future__ import annotations

import hashlib
import os
import re
import shutil
import subprocess
from pathlib import Path


UYA_ROOT = Path(__file__).resolve().parents[2]
GAMES_ROOT = UYA_ROOT.parent
NAME = "level44_metropolis"
ASM_ROOT = UYA_ROOT / "code" / "asm" / "overlays" / NAME
SOURCE_ROOT = UYA_ROOT / "code" / "overlays" / NAME
ASSET_ROOT = UYA_ROOT / "assets" / "overlays" / NAME
BUILD_ROOT = UYA_ROOT / "build" / "overlays" / NAME
LINKER_SCRIPT = UYA_ROOT / "config" / "overlays" / f"{NAME}.ld"
EXTERNS_SCRIPT = UYA_ROOT / "config" / "overlays" / f"{NAME}_externs.ld"
YAML_CONFIG = UYA_ROOT / "config" / "overlays" / f"{NAME}.yaml"
VERIFY_SCRIPT = UYA_ROOT / "config" / "overlays" / f"verify_{NAME}.py"
ORIGINAL_ROM = UYA_ROOT / "config" / "overlays" / f"{NAME}.rom"

PS2DEV_ROOT = Path(os.environ.get("PS2DEV_DIR", Path.home() / ".local" / "ps2dev"))
EE_GCC = PS2DEV_ROOT / "ee" / "bin" / "ee-gcc"
PRODG_EE_GCC = Path(os.environ.get("PRODG_EE_GCC", "/mnt/h/ps2/toolchains/prodg301/wrapper/ee-gcc2953"))
SONY991111_EE_GCC = Path(os.environ.get("SONY_EE_GCC_991111", "/mnt/h/ps2/toolchains/ee-gcc-991111/bin/ee-gcc"))
ASSEMBLER = Path("/usr/bin/mips-linux-gnu-as")
LINKER = Path("/usr/bin/mips-linux-gnu-ld")
OBJCOPY = Path("/usr/bin/mips-linux-gnu-objcopy")
ASM_PREPROCESSOR = GAMES_ROOT / "tools" / "asm_preprocess.py"


def run(command: list[str], *, stdin: bytes | None = None) -> None:
    subprocess.run(command, cwd=UYA_ROOT, input=stdin, check=True)


def object_path(source: Path, source_base: Path, object_base: Path) -> Path:
    relative = source.relative_to(source_base).with_suffix(".o")
    output = object_base / relative
    output.parent.mkdir(parents=True, exist_ok=True)
    return output


def compile_assembly(source: Path) -> Path:
    output = object_path(source, UYA_ROOT / "code", BUILD_ROOT / "code")
    preprocessed = subprocess.run(
        ["python3", str(ASM_PREPROCESSOR), str(source)],
        cwd=UYA_ROOT,
        check=True,
        stdout=subprocess.PIPE,
    ).stdout
    run(
        [
            str(ASSEMBLER),
            "-I",
            str(UYA_ROOT / "include"),
            "-EL",
            "-no-pad-sections",
            "-march=5900",
            "-mabi=eabi",
            "-",
            "-o",
            str(output),
        ],
        stdin=preprocessed,
    )
    return output


SHARED_CFLAGS = ["-G8", "-O2", "-ffast-math", "-fno-exceptions", "-fno-reorder-blocks"]
O1_CFLAGS = ["-G8", "-O1", "-falign-functions=8", "-ffast-math", "-fno-exceptions", "-fno-reorder-blocks"]
G0_CFLAGS = ["-G0", "-O2", "-ffast-math", "-fno-exceptions", "-fno-reorder-blocks"]
PACKED_FRAME_CFLAGS = [
    "-G8", "-O2", "-march=r4000", "-mtune=r5900", "-mfp32",
    "-ffast-math", "-fno-exceptions", "-fno-reorder-blocks",
]
PROFILE_CFLAGS = {
    "o1": O1_CFLAGS,
    "packed_frame": PACKED_FRAME_CFLAGS,
}
PRODG_PROFILE_CFLAGS = {
    "shared": ["-O2", "-G8", "-ffast-math", "-fno-exceptions"],
    "g0": ["-O2", "-G0", "-mno-check-zero-division"],
    "opt_stack": ["-O2", "-G0", "-fopt-stack", "-mno-check-zero-division"],
    "opt_stack_nosplit": ["-O2", "-G0", "-fopt-stack", "-mno-check-zero-division", "-mno-split-addresses"],
    "g8_opt_stack": ["-O2", "-G8", "-fopt-stack", "-mno-check-zero-division"],
    "g8_opt_stack_nosplit": ["-O2", "-G8", "-fopt-stack", "-mno-check-zero-division", "-mno-split-addresses"],
    "g8_opt_stack_fast": ["-O2", "-G8", "-fopt-stack", "-ffast-math", "-mno-check-zero-division"],
    "g8_o1_opt_stack": ["-O1", "-G8", "-fopt-stack", "-mno-check-zero-division"],
    "g8_nosched1": ["-O2", "-G8", "-fno-schedule-insns", "-mno-check-zero-division"],
    "g0_nosched1": ["-O2", "-G0", "-fno-schedule-insns", "-mno-check-zero-division"],
    "opt_stack_nosched1": ["-O2", "-G0", "-fopt-stack", "-fno-schedule-insns", "-mno-check-zero-division"],
    "g8_opt_stack_nosched1": ["-O2", "-G8", "-fopt-stack", "-fno-schedule-insns", "-mno-check-zero-division"],
    "os_g8_opt_stack": ["-Os", "-G8", "-fopt-stack", "-mno-check-zero-division"],
}
SONY991111_PROFILE_CFLAGS = {
    "sony991111_g8_o2": ["-O2", "-G8", "-ffast-math", "-fno-exceptions"],
    "sony991111_g0_o2": ["-O2", "-G0", "-ffast-math", "-fno-exceptions"],
    "sony991111_g8_o2_plain": ["-O2", "-G8"],
    "sony991111_g0_o2_plain": ["-O2", "-G0"],
    "sony991111_g8_o1": ["-O1", "-G8"],
    "sony991111_g0_o1": ["-O1", "-G0"],
}
PROFILE_MARKER_RE = re.compile(r"shelf-compile-profile:\s*(\w+)")

# A handful of functions match retail only under a different compiler profile.
# Keyed by path relative to the overlay source root. Prefer the shared profile:
# a profile recorded during reconstruction is the one that happened to work, not
# necessarily the only one that does, and several candidates recorded under -G0
# turned out to match under the shared flags anyway.
#
# "strip" means the object needs its non-alloc sections removed before it will
# link, which packed-frame objects do.
PER_FILE_PROFILES: dict[str, dict] = {
    # -O1 keeps the guarded early return that -O2 merges away.
        "game/mode/modeOverlaySetInternalState3.c": {
        "flags": ["-G8", "-O2", "-falign-functions=4", "-ffast-math", "-fno-exceptions", "-fno-reorder-blocks"],
    },
    "game/effects/effect109dBlendAnimIfChanged.c": {
        "flags": ["-G8", "-O1", "-ffast-math", "-fno-exceptions", "-fno-reorder-blocks"],
    },
    # Packed frame: retail preserves $16/$31 in a 16-byte frame, which the
    # default profile builds as 32.
    "game/ui/uiInitWidgetIdMap.c": {
        "flags": PACKED_FRAME_CFLAGS,
        "strip": True,
    },
    "game/misc/modeIsCurrentOrPendingLevelStreamFade.c": {
        "flags": ["-G0", "-O1", "-falign-functions=8", "-ffast-math", "-fno-exceptions", "-fno-reorder-blocks"],
    },
    "game/misc/func_0045D030.c": {
        "flags": SHARED_CFLAGS,
    },
    "game/ui/uiRegisterProviderSlot.c": {
        "flags": O1_CFLAGS,
    },
    "game/ui/fontInitTextWindow.c": {
        "flags": ["-O1", "-G0", "-mno-check-zero-division"],
        "prodg": True,
        "strip": True,
    },
    "game/ui/guiBehaviorHeaderInit.c": {
        "flags": ["-O1", "-G0", "-mno-check-zero-division"],
        "prodg": True,
        "strip": True,
    },
    "game/ui/guiAnimBehaviorBaseCtor.c": {
        "flags": ["-O1", "-G0", "-mno-check-zero-division"],
        "prodg": True,
        "strip": True,
    },
    "game/player/playerQueueDelayedHeroSound.c": {
        "flags": ["-O1", "-G0", "-mno-check-zero-division"],
        "prodg": True,
        "strip": True,
    },
    "game/ui/uiGetMatchTimerHudHandle.c": {
        "flags": PRODG_PROFILE_CFLAGS["shared"],
        "prodg": True,
        "strip": True,
    },
    "game/ui/uiRefCountedDestroyBaseOrFree.c": {
        "flags": PRODG_PROFILE_CFLAGS["shared"],
        "prodg": True,
        "strip": True,
    },
}


def compile_c(source: Path) -> Path:
    output = object_path(source, UYA_ROOT / "code", BUILD_ROOT / "code")
    output.parent.mkdir(parents=True, exist_ok=True)
    relative = source.relative_to(SOURCE_ROOT).as_posix()
    profile = PER_FILE_PROFILES.get(relative, {})
    marker = PROFILE_MARKER_RE.search(source.read_text(encoding="utf-8")[:1024])
    profile_name = None
    if marker and not profile:
        profile_name = marker.group(1)
        if profile_name in PRODG_PROFILE_CFLAGS:
            profile = {
                "flags": PRODG_PROFILE_CFLAGS[profile_name],
                "prodg": True,
                "strip": True,
            }
        elif profile_name in SONY991111_PROFILE_CFLAGS:
            profile = {
                "flags": SONY991111_PROFILE_CFLAGS[profile_name],
                "sony991111": True,
                "strip": True,
            }
        elif profile_name in PROFILE_CFLAGS:
            profile = {
                "flags": PROFILE_CFLAGS[profile_name],
                "strip": profile_name == "packed_frame",
            }
        else:
            raise RuntimeError(f"unknown shelf compile profile {profile_name!r}: {relative}")

    if profile.get("sony991111"):
        if not SONY991111_EE_GCC.exists():
            raise FileNotFoundError(f"missing Sony 991111 compiler for profile {profile_name!r}: {SONY991111_EE_GCC}")
        stage_root = Path("/tmp/uya_sony991111_stage")
        inc_common = stage_root / "include"
        inc_overlay = stage_root / NAME
        if not inc_common.exists():
            shutil.copytree(UYA_ROOT / "code" / "include", inc_common)
        if not inc_overlay.exists():
            shutil.copytree(UYA_ROOT / "code" / "overlays" / NAME, inc_overlay)
        key = hashlib.md5(relative.encode("utf-8")).hexdigest()[:12]
        tmp_c = stage_root / f"{key}.c"
        tmp_o = stage_root / f"{key}.o"
        shutil.copyfile(source, tmp_c)
        env = dict(os.environ)
        env["TMPDIR"] = str(stage_root)
        subprocess.run(
            [
                str(SONY991111_EE_GCC),
                "-c",
                *profile["flags"],
                f"-I{inc_common}",
                f"-I{inc_overlay}",
                str(tmp_c),
                "-o",
                str(tmp_o),
            ],
            cwd=stage_root,
            env=env,
            check=True,
        )
        shutil.copyfile(tmp_o, output)
    elif profile.get("prodg"):
        if not PRODG_EE_GCC.exists():
            raise FileNotFoundError(f"missing ProDG compiler for profile {profile_name!r}: {PRODG_EE_GCC}")
        run(
            [
                str(PRODG_EE_GCC),
                "-c",
                *profile["flags"],
                "-Icode/include",
                f"-Icode/overlays/{NAME}",
                str(source.relative_to(UYA_ROOT)),
                "-o",
                str(output.relative_to(UYA_ROOT)),
            ]
        )
    else:
        run(
            [
                str(EE_GCC),
                "-c",
                *profile.get("flags", SHARED_CFLAGS),
                "-Wa,-EL",
                f"-Wa,-I{UYA_ROOT / 'code' / 'include'}",
                "-I",
                str(UYA_ROOT / "code" / "include"),
                str(source),
                "-o",
                str(output),
            ]
        )
    if profile.get("strip"):
        run(
            [
                str(OBJCOPY),
                "--remove-section=.pdr",
                "--remove-section=.reginfo",
                "--remove-section=.mdebug",
                "--remove-section=.mdebug.eabi64",
                "--remove-section=.comment",
                str(output),
            ]
        )
    return output


def convert_asset(source: Path) -> Path:
    output = object_path(source, UYA_ROOT, BUILD_ROOT)
    run(
        [
            str(OBJCOPY),
            "-I",
            "binary",
            "-O",
            "elf32-tradlittlemips",
            "-B",
            "mips",
            str(source),
            str(output),
        ]
    )
    return output


def verify_invariants() -> None:
    """Run the static invariant checks before building anything.

    Byte-exactness does not imply correctness: the linker script places objects by
    filename, so a shelf defining the wrong symbol still yields an identical image.
    The verifier holds every such check, and this build refuses to proceed if any
    invariant is violated -- so no agent can get a green build on a broken tree.
    """
    result = subprocess.run(
        ["python3", str(VERIFY_SCRIPT), "--quiet"], cwd=UYA_ROOT)
    if result.returncode != 0:
        raise SystemExit(
            "invariant checks failed -- fix the errors above before building "
            f"(run: python3 {VERIFY_SCRIPT.relative_to(UYA_ROOT)})")


def first_mismatch(expected: bytes, actual: bytes) -> int | None:
    for offset, (left, right) in enumerate(zip(expected, actual)):
        if left != right:
            return offset
    return min(len(expected), len(actual)) if len(expected) != len(actual) else None


def main() -> int:
    required = [
        EE_GCC,
        ASSEMBLER,
        LINKER,
        OBJCOPY,
        ASM_PREPROCESSOR,
        LINKER_SCRIPT,
        EXTERNS_SCRIPT,
        ORIGINAL_ROM,
        BUILD_ROOT / "undefined_funcs_auto.txt",
        BUILD_ROOT / "undefined_syms_auto.txt",
    ]
    missing = [str(path) for path in required if not path.exists()]
    if missing:
        raise FileNotFoundError("missing build inputs: " + ", ".join(missing))

    verify_invariants()

    BUILD_ROOT.mkdir(parents=True, exist_ok=True)
    for generated_dir in (BUILD_ROOT / "code", BUILD_ROOT / "assets"):
        if generated_dir.exists():
            shutil.rmtree(generated_dir)

    assembly_sources = [
        path
        for path in sorted(ASM_ROOT.rglob("*.s"))
        if "matchings" not in path.parts and "nonmatchings" not in path.parts
    ]
    objects = [compile_assembly(path) for path in assembly_sources]
    # `semantic/` holds faithful-but-not-byte-exact reconstructions. They are
    # deliberately not linked: the image must keep rebuilding byte-identically
    # from assembly plus matched C, so semantic work can accumulate in parallel
    # without ever putting the retail gate at risk.
    linked_c = [p for p in sorted(SOURCE_ROOT.rglob("*.c"))
                if "semantic" not in p.relative_to(SOURCE_ROOT).parts]
    objects.extend(compile_c(path) for path in linked_c)
    objects.extend(convert_asset(path) for path in sorted(ASSET_ROOT.rglob("*.bin")))

    linked_elf = BUILD_ROOT / f"{NAME}.elf"
    linked_rom = BUILD_ROOT / f"{NAME}.rebuilt.rom"
    map_file = BUILD_ROOT / f"{NAME}.map"
    rodata_noload = {
        "weaponPickupMapOClassToWeaponId.o(.rodata)": 0x0039E920,
        "weaponPickupMapWeaponIdToHeldOClass.o(.rodata)": 0x0039EA70,
        "weaponAvailabilityMapWeaponIdToBitIndex.o(.rodata)": 0x0039E3C0,
    }
    aligned_ld = BUILD_ROOT / f"{NAME}.aligned.ld"
    ld_lines = []
    in_text_section = False
    rodata_sections = []
    for line in LINKER_SCRIPT.read_text(encoding="utf-8").splitlines():
        if any(k in line for k in rodata_noload):
            continue
        if "/DISCARD/" in line:
            for idx, (obj_sec, vram) in enumerate(rodata_noload.items()):
                sec_name = f".rodata_noload_{idx}"
                rodata_sections.extend(["-R", sec_name])
                ld_lines.append(
                    f"    {sec_name} 0x{vram:08X} : AT(0x{0x00800000 + idx * 0x1000:08X}) {{ build/overlays/level44_metropolis/code/overlays/level44_metropolis/game/weapons/{obj_sec}; }}"
                )
        ld_lines.append(line)
        if "text_TEXT_START = .;" in line:
            in_text_section = True
        elif "text_TEXT_END = .;" in line:
            in_text_section = False
        elif in_text_section and "(.text);" in line:
            ld_lines.append("        . = ALIGN(8);")
    aligned_ld.write_text("\n".join(ld_lines) + "\n", encoding="utf-8")
    run(
        [
            str(LINKER),
            "-EL",
            "-G0",
            "-z",
            "muldefs",
            "--no-warn-mismatch",
            "--no-check-sections",
            "--defsym=_gp=0x1DC8B0",
            "-T",
            str(BUILD_ROOT / "undefined_funcs_auto.txt"),
            "-T",
            str(BUILD_ROOT / "undefined_syms_auto.txt"),
            "-T",
            str(EXTERNS_SCRIPT),
            "-T",
            str(aligned_ld),
            "-Map",
            str(map_file),
            *map(str, objects),
            "-o",
            str(linked_elf),
        ]
    )
    run([str(OBJCOPY), "-O", "binary", *rodata_sections, str(linked_elf), str(linked_rom)])

    expected = ORIGINAL_ROM.read_bytes()
    actual = linked_rom.read_bytes()
    mismatch = first_mismatch(expected, actual)
    print(f"objects: {len(objects)}")
    print(f"original: {len(expected)} bytes sha1={hashlib.sha1(expected).hexdigest()}")
    print(f"rebuilt:  {len(actual)} bytes sha1={hashlib.sha1(actual).hexdigest()}")
    if mismatch is not None:
        print(f"first mismatch: 0x{mismatch:x}")
        return 1
    print("exact match: yes")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
