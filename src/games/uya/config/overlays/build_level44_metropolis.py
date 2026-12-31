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
PS2EEAS = Path(os.environ.get("PS2EEAS", "/mnt/h/ps2/toolchains/prodg301/usr/local/sce/ee/gcc/ee/bin/Ps2EeAs.exe"))
PRODG_EE_AS = Path(os.environ.get("PRODG_EE_AS", "/mnt/h/ps2/toolchains/prodg301/usr/local/sce/ee/gcc/bin/ee-as.exe"))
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
    "g8_opt_stack_ps2eeas": ["-O2", "-G8", "-fopt-stack"],
    "opt_stack_ps2eeas": ["-O2", "-G0", "-fopt-stack"],
    "g8_opt_stack_ps2eeas_hoist": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_nosplit_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mno-split-addresses"],
    "opt_stack_nosplit_ps2eeas": ["-O2", "-G0", "-fopt-stack", "-mno-split-addresses"],
    "g8_opt_stack_nosched1_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-fno-schedule-insns"],
    "g16_opt_stack_nosched1_ps2eeas_g32": ["-O2", "-G16", "-fopt-stack", "-fno-schedule-insns"],
    "g32_opt_stack_nosched1_ps2eeas_g32": ["-O2", "-G32", "-fopt-stack", "-fno-schedule-insns"],
    "g8_opt_stack_nosched1_nodelay_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-fno-schedule-insns", "-fno-delayed-branch"],
    "g8_opt_stack_nosched12_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-fno-schedule-insns", "-fno-schedule-insns2"],
    "g8_opt_stack_nosched12_sphereresult_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-fno-schedule-insns", "-fno-schedule-insns2"],
    "g8_opt_stack_nosched12_nodelay_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-fno-schedule-insns", "-fno-schedule-insns2", "-fno-delayed-branch"],
    "g8_opt_stack_nosched12_nodelay_storeloop_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-fno-schedule-insns", "-fno-schedule-insns2", "-fno-delayed-branch"],
    "g8_opt_stack_nosched12_scalarret_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-fno-schedule-insns", "-fno-schedule-insns2"],
    "g8_opt_stack_nosched12_scalarret_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack", "-fno-schedule-insns", "-fno-schedule-insns2"],
    "g8_opt_stack_nosched1_ps2eeas_g0": ["-O2", "-G8", "-fopt-stack", "-fno-schedule-insns"],
    "g64_opt_stack_vu0_ps2eeas_g64": ["-O2", "-G64", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g64_opt_stack_vu0_ps2eeas_g0": ["-O2", "-G64", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_vu0_billboard_ps2eeas_g0": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_stripsetup_ps2eeas_g0": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_indexfloat_ps2eeas_g0": ["-O2", "-G8", "-fopt-stack", "-malign-loops=2"],
    "g8_opt_stack_vu0_framesaves_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_framesaves_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g16_opt_stack_framesaves_divindex_ps2eeas_g8": ["-O2", "-G16", "-fopt-stack"],
    "g8_opt_stack_vu0_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_vu0_fourquads_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_vu0_effectcorners_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_vu0_pathribbon_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2", "-mno-check-zero-division"],
    "g8_opt_stack_vu0_scatterprobes_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_vu0_blitzimpact_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_vu0_stateburst_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_vu0_lockrings_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_vu0_viewportquad_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_vu0_axisopacity_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_vu0_axisfade_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_vu0_phasepart_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_vu0_impactburst_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_vu0_minesparks_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_vu0_beamquads_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_vu0_childpackets_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_vu0_aimscan_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_vu0_quadexit_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_vu0_cameraloads_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_vu0_spawnargs_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_vu0_singleloop_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2", "-fno-rerun-loop-opt"],
    "g32_opt_stack_vu0_ps2eeas_g32": ["-O2", "-G32", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g32_opt_stack_vu0_padcursors_ps2eeas_g32": ["-O2", "-G32", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_vu0_nosplit_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2", "-mno-split-addresses"],
    "g8_opt_stack_vu0_scalarret_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g16_opt_stack_vu0_fpu1_ps2eeas_g8": ["-O2", "-G16", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g16_opt_stack_vu0_fpu2_orbit_ps2eeas_g8": ["-O2", "-G16", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g16_opt_stack_vu0_fpu2_ps2eeas_g8": ["-O2", "-G16", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g64_opt_stack_vu0_fpu2_ps2eeas_g8": ["-O2", "-G64", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_vu0_fpu2_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_noczd_vu0_fpu2_driftchildren_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2", "-mno-check-zero-division"],
    "g8_opt_stack_vu0_fpu2_texturereflect_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_vu0_fpu2_texturefade_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_vu0_fpu2_spherefade_eeas_loop6_g1": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_vu0_fpu2_parttint_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_vu0_fpu1_chainproj_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_vu0_fpu2_teambeam_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_vu0_fpu2_recordpoints_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_vu0_fpu2_minevelocity_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_vu0_fpu2_sideprobe_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_vu0_fpu2_sparkloop_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_vu0_fpu2_debris_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_vu0_fpu2_history_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_vu0_fpu2_divmove_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_vu0_fpu2_divsteps_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_vu0_fpu2_divconst_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_vu0_fpu2_cvtsrc_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_noczd_vu0_fpu2_cvtsrc_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2", "-mno-check-zero-division"],
    "g8_opt_stack_vu0_noczd_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2", "-mno-check-zero-division"],
    "g8_opt_stack_vu0_nogcse_ps2eeas": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2", "-fno-gcse"],
    "g32_opt_stack_vu0_nogcse_fpu2_ps2eeas_g0": ["-O2", "-G32", "-fopt-stack", "-mvu0-use-vf0-vf2", "-fno-gcse"],
    "g8_opt_stack_vu0_nosched1_ps2eeas_g0": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2", "-fno-schedule-insns"],
    "g16_opt_stack_vu0_ps2eeas_g0": ["-O2", "-G16", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g16_opt_stack_vu0_ps2eeas_g16": ["-O2", "-G16", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g16_opt_stack_vu0_ringhistory_ps2eeas_g16": ["-O2", "-G16", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g16_opt_stack_vu0_camconstants_ps2eeas_g16": ["-O2", "-G16", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_ps2eeas": ["-O2", "-G8"],
    "g0_ps2eeas": ["-O2", "-G0"],
    "g8_nosched1_ps2eeas": ["-O2", "-G8", "-fno-schedule-insns"],
    "g8_opt_stack_maskslots_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_contactbits_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_busywait_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_wrappi_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_emitters_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_spritefields_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_viewportlayout_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_streamslot_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_atlascolors_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_scriptedview_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_deferredindex_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_notifyevent_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_vehiclefields_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_bindingformats_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_widgetframe_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_volumeblend_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_caption_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_shotowner_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_startargs_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_loopargs_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_transitionargs_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_widgetstores_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_outstores_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_fieldstores_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_noexpensive_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack", "-fno-expensive-optimizations"],
    "g8_opt_stack_fpu2_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_fpu2_burstcursor_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_fpu2_vectorpair_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_fpu2_sqrtzero_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_fpu2_immnum_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_fpu2_addsrc_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g16_opt_stack_fpu2_ps2eeas_g8": ["-O2", "-G16", "-fopt-stack"],
    "g16_opt_stack_nofollow_ps2eeas_g0": ["-O2", "-G16", "-fopt-stack", "-fno-cse-follow-jumps"],
    "g64_opt_stack_nofollow_ps2eeas_g64": ["-O2", "-G64", "-fopt-stack", "-fno-cse-follow-jumps"],
    "g8_opt_stack_fpu2_divadd_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_fpu2_divdouble_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_fpu2_divmul_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_vu0_fpu2_divzero_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_fpu2_divsub_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_fpu2_divret_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_fpu2_keeppairs_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_fpu1_divscale_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_fpu1_keeppairs_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack"],
    "g16_opt_stack_fpu1_divla_ps2eeas_g0": ["-O2", "-G16", "-fopt-stack"],
    "g8_opt_stack_fpu2_divnum_ps2eeas": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_noczd_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack", "-mno-check-zero-division"],
    "g8_opt_stack_noczd_displaystrips_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack", "-mno-check-zero-division"],
    "g8_opt_stack_noczd_nogcse_norerun_ps2eeas_g8": [
        "-O2", "-G8", "-fopt-stack", "-mno-check-zero-division",
        "-fno-rerun-cse-after-loop", "-fno-gcse",
    ],
    "g8_opt_stack_noczd_fpu2_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack", "-mno-check-zero-division"],
    "g8_opt_stack_noczd_fpu2_subsrc_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack", "-mno-check-zero-division"],
    "g32_strict_ps2eeas_g32": ["-O2", "-G32", "-fstrict-aliasing"],
    "g32_opt_stack_ps2eeas_g32": ["-O2", "-G32", "-fopt-stack"],
    "g32_opt_stack_bindingwidth_ps2eeas_g32": ["-O2", "-G32", "-fopt-stack"],
    "g8_opt_stack_strict_ps2eeas_g8": ["-O2", "-G8", "-fopt-stack", "-fstrict-aliasing"],
    "g16_opt_stack_ps2eeas_g16": ["-O2", "-G16", "-fopt-stack"],
    "g16_opt_stack_eventbits_ps2eeas": ["-O2", "-G16", "-fopt-stack"],
    "g32_opt_stack_noczd_ps2eeas_g32": ["-O2", "-G32", "-fopt-stack", "-mno-check-zero-division"],
    "g8_opt_stack_eeas_loop6_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_gifpages_eeas_loop6_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_norerun_eeas_loop6_g8": ["-O2", "-G8", "-fopt-stack", "-fno-rerun-cse-after-loop"],
    "g8_opt_stack_eeas_loop6_packed_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_eeas_loop6_single_pulse_g1": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_eeas_loop6_single_g1": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_noczd_eeas_loop6_single_shifted_g1": ["-O2", "-G8", "-fopt-stack", "-mno-check-zero-division"],
    "g8_opt_stack_eeas_loop6_g1": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_eeas_loop6_transfer_g1": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_nosplit_eeas_loop6_g8": ["-O2", "-G8", "-fopt-stack", "-mno-split-addresses"],
    "g8_opt_stack_nosplit_reversepair_eeas_loop6_g8": ["-O2", "-G8", "-fopt-stack", "-mno-split-addresses"],
    "g8_opt_stack_eeas_loop6_g0": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_eeas_loop6_mips4_g0": ["-O2", "-G8", "-fopt-stack"],
    "g32_opt_stack_vu0_eeas_loop6_keep_g1": ["-O2", "-G32", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_vu0_eeas_loop6_mips4_g1": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_quadframe_leaf_ps2eeas": ["-O2", "-G8"],
    "g8_quadframe_ps2eeas": ["-O2", "-G8"],
    "g64_quadframe_fpu2_ps2eeas_g64": ["-O2", "-G64"],
    "g8_quadframe_fpu2_sqrtonly_ps2eeas": ["-O2", "-G8"],
    "g8_quadframe_branch_ps2eeas": ["-O2", "-G8"],
    "g8_quadframe_vu0_ps2eeas": ["-O2", "-G8", "-mvu0-use-vf0-vf2"],
    "g8_quadframe_vu0_branch_surfaceprobes_ps2eeas": ["-O2", "-G8", "-mvu0-use-vf0-vf2"],
    "g8_quadframe_vu0_burstfields_ps2eeas": ["-O2", "-G8", "-mvu0-use-vf0-vf2"],
    "g8_quadframe_vu0_quadentry_ps2eeas": ["-O2", "-G8", "-mvu0-use-vf0-vf2"],
    "g8_quadframe_eeas_loop6_g0": ["-O2", "-G8"],
    "g8_quadframe_fpu2_eeas_loop6_g0": ["-O2", "-G8"],
    "g8_opt_stack_fpu2_eeas_loop6_g0": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_fpu2_eeas_loop6_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_fpu2_eeas_loop6_g1": ["-O2", "-G8", "-fopt-stack"],
    "g32_opt_stack_noexp_eeas_loop6_g1": ["-O2", "-G32", "-fopt-stack", "-fno-expensive-optimizations"],
    "g8_opt_stack_nofollow_fpu2_divload_eeas_loop6_g0": ["-O2", "-G8", "-fopt-stack", "-fno-cse-follow-jumps"],
    "g8_opt_stack_vu0_fpu2_eeas_loop6_g0": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g8_opt_stack_vu2_eeas_loop6_g0": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-2"],
    "g8_opt_stack_vu2_eeas_loop6_keep_g8": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-2"],
    "g8_opt_stack_nosched1_eeas_loop6_g0": ["-O2", "-G8", "-fopt-stack", "-fno-schedule-insns"],
    "g8_o1_opt_stack_eeas_loop6_g0": ["-O1", "-G8", "-fopt-stack"],
    "g8_opt_stack_eeas_loop6_keep_g8": ["-O2", "-G8", "-fopt-stack"],
    "g8_opt_stack_noczd_eeas_loop6_g8": ["-O2", "-G8", "-fopt-stack", "-mno-check-zero-division"],
    "g32_opt_stack_noczd_eeas_loop6_g32": ["-O2", "-G32", "-fopt-stack", "-mno-check-zero-division"],
    "g8_opt_stack_noczd_eeas_loop6_keep_g8": ["-O2", "-G8", "-fopt-stack", "-mno-check-zero-division"],
    "g0_opt_stack_eeas_loop6": ["-O2", "-G0", "-fopt-stack"],
    "g8_eeas_loop6_g8": ["-O2", "-G8"],
    "g16_opt_stack_eeas_loop6_g16": ["-O2", "-G16", "-fopt-stack"],
    "g16_opt_stack_vu0_orbit_eeas_loop6_g1": ["-O2", "-G16", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    "g32_opt_stack_eeas_loop6_g32": ["-O2", "-G32", "-fopt-stack"],
    "g64_opt_stack_eeas_loop6_g64": ["-O2", "-G64", "-fopt-stack"],
    "g64_opt_stack_eeas_loop6_g1": ["-O2", "-G64", "-fopt-stack"],
    "g64_opt_stack_eeas_loop6_g0": ["-O2", "-G64", "-fopt-stack"],
}
SONY991111_PROFILE_CFLAGS = {
    "sony991111_g8_o2": ["-O2", "-G8", "-ffast-math", "-fno-exceptions"],
    "sony991111_g0_o2": ["-O2", "-G0", "-ffast-math", "-fno-exceptions"],
    "sony991111_g8_o2_plain": ["-O2", "-G8"],
    "sony991111_g0_o2_plain": ["-O2", "-G0"],
    "sony991111_g8_o1": ["-O1", "-G8"],
    "sony991111_g0_o1": ["-O1", "-G0"],
}


def overlay_gp_profile(*addresses: int, split_addresses: bool = True) -> dict:
    """Keep one C variable for absolute and delay-slot accesses to overlay data."""
    flags = ["-O2", "-G8", "-fopt-stack"]
    if not split_addresses:
        flags.append("-mno-split-addresses")
    # The overlay runs with GP 0x248140. The linker uses the executable GP.
    aliases = {}
    for address in addresses:
        offset = address - 0x248140
        if not -0x8000 <= offset < 0x8000:
            raise ValueError(f"overlay GP offset out of range: {address:#x}")
        aliases[f"D_{address:08X}"] = f"D_{0x1DC8B0 + offset:08X}"
    return {
        "flags": flags,
        "as_flags": ["-G8"],
        "prodg": True,
        "strip": True,
        "ps2eeas": True,
        "gprel_aliases": aliases,
    }


PROFILE_MARKER_RE = re.compile(r"shelf-compile-profile:\s*(\w+)")
HOIST_ONLY_MARKER_RE = re.compile(r"shelf-hoist-only:\s*([^\r\n]+)")

# A handful of functions match retail only under a different compiler profile.
# Keyed by path relative to the overlay source root. Prefer the shared profile:
# a profile recorded during reconstruction is the one that happened to work, not
# necessarily the only one that does, and several candidates recorded under -G0
# turned out to match under the shared flags anyway.
#
# "strip" means the object needs its non-alloc sections removed before it will
# link, which packed-frame objects do.
PER_FILE_PROFILES: dict[str, dict] = {
    "game/level/levelLoadRelocateTextureDictionary.c": {
        **overlay_gp_profile(0x24881C),

    },
    "game/ui/uiRenderMissionDefHudCallback.c": {
        **overlay_gp_profile(0x241298),
        "hoist_only": ["D_001DADE4", "D_001DADE8"],
    },
    "game/guber/teamControlHandleTeamEvent.c": {
        **overlay_gp_profile(0x2412A0, 0x2485DC),
        "pad_fpu": True, "count_ratio_slots": True,
    },
    "game/camera/cameraUpdateDistanceVectorFromInput.c": {
        **overlay_gp_profile(0x24129C),
        "flags": ["-O2", "-G16", "-fopt-stack"],
    },
    "game/guber/vaFlagHandleGuberEvent.c": {
        **overlay_gp_profile(0x2412A0),
        "flags": ["-O2", "-G32", "-fopt-stack", "-fno-expensive-optimizations"],
    },
    "game/sound/ambientBuildRadialTransformAlt.c": {
        **overlay_gp_profile(0x2481EC),
        "flags": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    },
    "game/moby/playerTurretTryFire.c": {
        **overlay_gp_profile(0x2417C0),
        "flags": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
        "hoist_only": ["D_001DB320"],
        "pad_fpu": True,
    },
    "game/ui/loadingImageBuildPrimaryMainPacket.c": {
        **overlay_gp_profile(0x24161C, 0x241624, 0x241628),
        "hoist_only": ["D_001DA4A8", "D_001DA4AC", "D_001DA4B0", "D_001DA4B4", "D_001DA4C8"],
    },
    "game/ui/mode4PageCarouselUploadTextureRect.c": overlay_gp_profile(0x249150),
    "game/level/levelLoadUploadTexturePages.c": overlay_gp_profile(0x240470, 0x240474),
    "game/hud/hudTextureDrawFrameQuadRotatedColoredCorners.c": {
        **overlay_gp_profile(0x249150),
        "flags": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    },
    "game/hud/hudTextureDrawFrameQuadColored.c": overlay_gp_profile(0x249150),
    "game/hud/vaGetFrameTex.c": overlay_gp_profile(0x240470),
    "game/render/renderEmitBaseVu1GsState.c": overlay_gp_profile(0x249150),
    "game/render/renderBuildTextureWindowPacket.c": overlay_gp_profile(0x249150, 0x240500),
    "game/collision/vaCollMovingSphere.c": {
        **overlay_gp_profile(0x248288),
        "flags": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
        "pad_fpu": True,
    },
    "game/collision/collisionClipSegmentAgainstStaticPolygonList.c": {
        **overlay_gp_profile(0x2487A0),
        "flags": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
        "hoist_only": ["D_001D7C84"],
        "pad_fpu": True,
        "count_div_sub": True,
        "keep_length_reciprocal": True,
    },
    "game/collision/collisionClipSegmentAgainstStaticEdgeList.c": {
        **overlay_gp_profile(0x2487A4),
        "flags": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
        "pad_fpu": True,
        "count_div_sub": True,
    },
    "game/moby/mobyRegisterOClassEffectHandle.c": overlay_gp_profile(0x242B88),
    "game/stream/levelLoadTickEntryFadeState.c": {
        **overlay_gp_profile(0x2496A8),
        "pad_fpu": True,
        "keep_loaded_divisor": True,
    },
    "game/hud/matchHudPushScoreEvent.c": overlay_gp_profile(0x2412A0),
    "game/camera/cameraResolveScriptedModeTargetGate.c": {
        **overlay_gp_profile(0x240508),
        "flags": ["-O2", "-G16", "-fopt-stack", "-mvu0-use-vf0-vf2"],
        "as_flags": ["-G16"],
        "hoist_only": ["D_001DC560"],
    },
    "game/level/levelLoadAdvanceStagedBootstrap.c": overlay_gp_profile(0x240408, 0x2405A8, 0x2405AC, 0x241264),
    "game/hud/uiRefreshPlayerScoreStatusHud.c": {
        **overlay_gp_profile(0x2412A0),
        "flags": ["-O2", "-G8", "-fopt-stack", "-mno-check-zero-division"],
        "pad_fpu": True, "count_bar_ratios": True,
    },
    "game/hud/matchHudDrawEndStateMessageCallback.c": overlay_gp_profile(0x2412A0, 0x2415F0),
    "game/hud/matchStateUpdateFrameAndHudQueues.c": {
        **overlay_gp_profile(0x2412A0, 0x249620, 0x2417C0),
        "flags": ["-O2", "-G32", "-fopt-stack"],
        "hoist_only": ["D_001DACD0"],
    },
    "game/ui/uiApplyModeChangePromptDecision.c": {
        **overlay_gp_profile(0x24057C, 0x2412E4, 0x242B2D, 0x2484F0, 0x240578),
        "hoist_only": ["D_001D8294"],
    },
    "game/camera/cameraAdvanceTargetModeState.c": {
        **overlay_gp_profile(0x2481C4, 0x247ED0),
        "flags": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    },
    "game/mode/modeUpdateLevelStreamFade.c": {
        **overlay_gp_profile(0x248050, 0x2405E8, 0x2412E4),
        "flags": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    },
    "game/ui/uiEnterPlayerPauseVisualMenu.c": {
        **overlay_gp_profile(0x2412A0),
        "hoist_only": ["D_001D835C", "D_001D8378", "D_001D8370", "D_001D837C",
                       "D_001D8380", "D_001D8384", "D_001D8374"],
    },
    "game/ui/uiDrawModeChangePromptText.c": overlay_gp_profile(0x2484F0, 0x242B2D),
    "game/ui/uiTextWidgetComputeTextRect.c": {
        **overlay_gp_profile(0x245DB8),
        "pad_fpu": True,
        "count_text_extents": True,
    },
    "game/hud/matchHudDrawScoreEventListCallback.c": {
        **overlay_gp_profile(0x2412A0, 0x2415F0),
        "flags": ["-O2", "-G64", "-fopt-stack"],
        "as_flags": ["-G64"],
        "hoist_only": ["D_001DACD8", "D_001DAD18"],
    },
    "game/guber/guberMobyUpdateMasterMigration.c": {
        **overlay_gp_profile(0x2412A0),
        "hoist_only": ["D_001DAC44", "D_001DAC48"],
    },
    "game/vehicle/vehicleChildQueuePendingSeatAndDeathEvents.c": {
        **overlay_gp_profile(0x2412A0),
        "flags": ["-O2", "-G32", "-fopt-stack"],
        "hoist_only": ["D_001DAAE8"],
    },
    "game/player/playerUpdateWeaponMobySlots.c": overlay_gp_profile(0x248048),
    "game/mode/mode8Update.c": {
        **overlay_gp_profile(0x248808, 0x248810, split_addresses=False),
        "hoist_only": ["D_001D4CEC", "D_001DCD58"],
    },
    "game/render/vaSetScissor.c": overlay_gp_profile(0x249150),
    "game/gfx/gfxFlushFrameDmaBuffer.c": {
        **overlay_gp_profile(0x249160),
        "hoist_only": ["D_001D9798"],
    },
    "game/font/fontGetMaxGlyphSize.c": overlay_gp_profile(0x2415CC),
    "game/moby/mobyRegisterClassRecord.c": overlay_gp_profile(0x2485C4),
    "game/hud/hudNotifyInitSlotsAndBuffers.c": overlay_gp_profile(0x2483D8, 0x2483E0, 0x2483FC),
    "game/hud/hudNotifyRequestSlot.c": overlay_gp_profile(0x248360),
    "game/hud/hudNotifyRenderSlotsAndFade.c": overlay_gp_profile(0x2482B8, 0x2482BC, 0x2412A8),
    "game/hud/hudTextureUploadGroupEntries.c": overlay_gp_profile(0x242CB0),
    "game/hud/hudTextureEmitUploadPacket.c": overlay_gp_profile(0x249150),
    "game/render/renderFlushClipVolumeQueue.c": overlay_gp_profile(0x2480FC),
    "game/render/vaLoadTexToGs.c": overlay_gp_profile(0x240470, 0x249150),
    "game/render/renderTickMenuFadePanel.c": overlay_gp_profile(0x248060, 0x249150),
    "game/render/vaDrawScreenOverlay.c": overlay_gp_profile(0x249150),
    "game/mode/mode4PageCarouselResolveTextX.c": overlay_gp_profile(0x240480),
    "game/mode/mode4PageCarouselDrawCurrentHeader.c": {
        **overlay_gp_profile(0x240480),
        "flags": PRODG_PROFILE_CFLAGS["g8_opt_stack_noczd_ps2eeas_g8"],
        "hoist_only": ["D_001D6D78"],
    },
    "game/misc/splitScreenRenderViewSlot.c": {
        **overlay_gp_profile(0x241298),
        "flags": PRODG_PROFILE_CFLAGS["g16_opt_stack_fpu2_ps2eeas_g8"],
        "pad_fpu": True,
    },
    "game/mode/modeUpdateTransitionPromptOverlay.c": {
        **overlay_gp_profile(0x247E88, 0x2412A8),
        "flags": PRODG_PROFILE_CFLAGS["g8_opt_stack_noczd_ps2eeas_g8"],
    },
    "game/camera/func_00434A28.c": {
        **overlay_gp_profile(0x2412A8),
        "pad_fpu": True,
    },
    "game/weapon/weaponImpactBurstEmitCoreParticles.c": {
        **overlay_gp_profile(0x2481CC),
        "flags": PRODG_PROFILE_CFLAGS["g8_opt_stack_vu0_ps2eeas"],
        "hoist_only": ["D_001DC388", "D_001DC38C", "D_001DC390", "D_001DC394",
                       "D_001DC398", "D_001DC39C", "D_001DC3A0"],
    },
    "game/guber/teamDamageObjectiveHandleGuberEvent.c": overlay_gp_profile(0x2412A0),
    "game/mode/frameStepRenderNormalMode.c": {
        **overlay_gp_profile(0x248048),
        "hoist_only": ["D_001D6330", "D_001D6334"],
    },
    "game/camera/cameraUpdateProjectionScaleController.c": overlay_gp_profile(0x2412A0),
    "game/guber/teamControlActivatePathNode.c": overlay_gp_profile(0x248618),
    "game/guber/teamControlUpdate.c": overlay_gp_profile(0x248618, 0x2485DC),
    "game/turret/nodeOrTurretDamageCallback.c": {
        **overlay_gp_profile(),
        "schedule_damage_burst": True,
    },
    "game/turret/nodeOrTurretHandleGuberEvent.c": {
        **overlay_gp_profile(0x2412A0),
        "hoist_only": ["D_001DCD88"],
        "schedule_burst_arguments": True,
    },
    "game/turret/gatlingTurretHandleGuberEvent.c": {
        **overlay_gp_profile(0x2485DC),
        "flags": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
    },
    "game/effect/oClass0cbeUpdate.c": {
        **overlay_gp_profile(0x2485DC, 0x2412A0, 0x248618),
        "eeas_loop6": True,
        "as_flags": ["-G1"],
    },
    "game/effect/effect109fDeferredTargetSearch.c": overlay_gp_profile(0x24145C),
    "game/effect/effect109fControllerUpdate.c": {
        **overlay_gp_profile(0x2485DC),
        "hoist_only": ["D_001DBB44"],
    },
    "game/effect/effect19f6ControllerUpdate.c": {
        **overlay_gp_profile(0x2485DC),
        "schedule_stack_argument": True,
    },
    "game/effect/oClass166fUpdate.c": overlay_gp_profile(0x248618),
    "game/level/levelRegionApplyVisibilityFilter.c": overlay_gp_profile(0x2485DC, 0x2485E0),
    "game/mode/modeOverlayDispatchCurrentState.c": overlay_gp_profile(0x240578, 0x2484F4),
    "game/ui/uiRunHudUpdateCallbacks.c": overlay_gp_profile(0x242BD0),
    "game/ui/uiRenderHudAndCallbacks.c": overlay_gp_profile(0x242BD0, 0x2412A8),
    "game/moby/mobyApplyNearestColorTrigger.c": {
        **overlay_gp_profile(0x24862C, 0x248640, 0x2480F4),
        "flags": PRODG_PROFILE_CFLAGS["g8_opt_stack_vu0_ps2eeas"],
    },
    "game/moby/mobyRenderFlushDeferredPacketList.c": {
        **overlay_gp_profile(0x249150),
        "flags": ["-O2", "-G8", "-fopt-stack", "-fno-gcse"],
    },
    "game/moby/mobyRenderFlushOverlayShapeList.c": overlay_gp_profile(0x2481F4),
    "game/render/renderApplyWideLayoutTuning.c": overlay_gp_profile(0x24130C, 0x24131C),
    "game/moby/mobyTerrainInstanceUpdateBinding.c": {
        **overlay_gp_profile(0x2412AC, 0x249064),
        "flags": ["-O2", "-G8", "-fopt-stack", "-mno-check-zero-division"],
    },
    "game/moby/terrainInstanceFindNearestFallbackAnyGroup.c": overlay_gp_profile(0x242B64, 0x242B68),
    "game/moby/mobyTerrainInstanceMarkNearestDirty.c": overlay_gp_profile(0x249064),
    "game/moby/chunkDoCollision.c": {
        **overlay_gp_profile(0x248288),
        "flags": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
        "ps2eeas": False,
        "eeas_loop6": True,
    },
    "game/stream/levelRunStreamCopyTransaction.c": overlay_gp_profile(*range(0x249260, 0x24928C, 4)),
    "game/stream/streamCopyPumpLoop.c": overlay_gp_profile(0x249290, 0x249260, 0x2405E8),
    "game/stream/streamCopyEmitUploadAndStatusTextDma.c": overlay_gp_profile(0x249150),
    "game/stream/streamReaderFillCallback.c": overlay_gp_profile(0x24928C),
    "game/stream/streamDecodeThreadLoop.c": {
        **overlay_gp_profile(0x249260),
        "ps2eeas": False, "eeas_loop6": True, "as_flags": ["-G8", "-g"],
    },
    "game/player/playerQueueRespawnStateEventNotifications.c": {
        **overlay_gp_profile(0x24145C),
        "flags": PRODG_PROFILE_CFLAGS["g8_opt_stack_noczd_ps2eeas_g8"],
    },
    "game/level/levelLoadInitMatchSetupUiState.c": {
        **overlay_gp_profile(0x2417C0),
        "flags": PRODG_PROFILE_CFLAGS["g8_opt_stack_noczd_ps2eeas_g8"],
    },
    "game/mode/vaModeApplyPendingChange.c": {
        **overlay_gp_profile(0x24355C, 0x243560, 0x243564, 0x24356C, 0x2403FC),
        "hoist_only": ["D_001D71FC", "D_001D7204"],
    },
    "game/level/levelRunBlockingReload.c": {
        **overlay_gp_profile(0x2481C0),
        "ps2eeas": False, "eeas_loop6": True, "as_flags": ["-G8", "-g"],
    },
    "game/level/levelPrepareSceneTransition.c": {
        "prodg": True, "strip": True, "ps2eeas": True,
        "flags": PRODG_PROFILE_CFLAGS["g8_opt_stack_ps2eeas"],
        "hoist_only": ['D_001DA104', 'D_001DA108', 'D_001DA10C', 'D_001DA110', 'D_001DA114', 'D_001DA118', 'D_001DA11C', 'D_001DA138', 'D_001DA13C'],
        "absolute_clears": {"D_0024040C"},
    },
    "game/gfx/renderStepBlackFadeFrames.c": {
        **overlay_gp_profile(0x248048, 0x249150),
        "flags": PRODG_PROFILE_CFLAGS["g8_opt_stack_noczd_ps2eeas_g8"],
    },
    "game/level/levelRenderLoadingSceneFrame.c": {
        **overlay_gp_profile(0x245D4C),
        "hoist_only": ["D_001DA124"],
    },
    "game/gfx/gfxDrawDynamicModelAlphaList.c": overlay_gp_profile(0x249150),
    "game/ui/guiEmitAnimDrawPackets.c": {
        **overlay_gp_profile(0x249150),
        "flags": ["-O2", "-G16", "-fopt-stack"],
        "as_flags": ["-G16"],
        "hoist_only": ["D_001D9970", "D_001D99B0", "D_001D99C0"],
        "pad_fpu": True,
        "schedule_anim_texture": True,
    },
    "game/level/levelLoadRelocateTerrainPackets.c": {
        **overlay_gp_profile(0x249020),
        "eeas_loop6": True,
        "ps2eeas": False,
        "schedule_terrain_packets": True,
    },
    "game/mode/modeUpdateGameplay.c": {
        **overlay_gp_profile(0x24057C, 0x2412A8, 0x2412A0, 0x2482A8, 0x2417C0, 0x242A94, 0x242B80),
        "schedule_gameplay_loops": True,
    },
    "game/mode/modeUpdateLevelStream.c": {
        **overlay_gp_profile(0x249134, 0x249138, 0x249140),
        "hoist_only": ["D_001D4BE0", "D_001D4D58"],
        "schedule_stream_directory": True,
    },
    "game/effect/effectPathFindInactiveChildByOClass.c": {
        **overlay_gp_profile(0x2485DC, 0x248618),
        "eeas_loop6": True,
        "ps2eeas": False,
        "schedule_path_search": True,
    },
    "game/ui/guiMemoryMapInit.c": {
        **overlay_gp_profile(0x242E20),
        "flags": ["-O2", "-G8", "-fopt-stack", "-mno-check-zero-division"],
        "eeas_loop6": True,
        "ps2eeas": False,
        "schedule_gui_arena": True,
    },
    "game/guber/family2ObjectCreateOrReuseMoby.c": {
        **overlay_gp_profile(0x2485DC),
        "schedule_family_slot": True,
    },
    "game/weapon/func_003F7930.c": {
        "flags": ["-O2", "-G64", "-fopt-stack", "-mvu0-use-vf0-vf2", "-fno-gcse"],
        "as_flags": ["-G64"],
        "prodg": True,
        "strip": True,
        "eeas_loop6": True,
        "hoist_only": ["D_001DBA28"],
        "schedule_id_cache": True,
    },
    "game/render/splitScreenRenderMultiplayerViews.c": {
        **overlay_gp_profile(0x242B80, 0x2481C4, 0x248048, 0x242A94),
        "hoist_only": ["D_001D5A0C", "D_001DC7B4"],
        "schedule_view_dividers": True,
    },
    "game/mode/mode4PageCarouselEnter.c": {
        **overlay_gp_profile(0x249158),
        "schedule_carousel_buffers": True,
    },
    "game/gfx/gfxDrawOverlayShapePacketList.c": {
        **overlay_gp_profile(0x249150),
        "hoist_only": ["D_001DD6D0", "D_001D8660"],
    },
    "game/gfx/gfxDrawDynamicModelOpaqueList.c": overlay_gp_profile(0x249150, 0x245D30),
    "game/gfx/mobyRenderEmitWorldStateChain.c": overlay_gp_profile(0x240470),
    "game/gfx/gfxFlushWorldGeometryDmaChain.c": overlay_gp_profile(0x240470, 0x248F94),
    "game/gfx/gfxFlushTerrainRenderDma.c": overlay_gp_profile(0x240470, 0x249054),
    "game/gfx/renderQueueClearAndDefaultGifState.c": overlay_gp_profile(0x249150),
    "game/va/vaPartType17UpdateStagedAlphaVelocity.c": {
        "flags": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
        "prodg": True,
        "strip": True,
        "ps2eeas": True,
        "keep_cvt_div": 2,
    },
    "game/weapon/weaponPickupUpdateLinkedHeldVisual.c": {
        **overlay_gp_profile(0x2412AC),
        "flags": ["-O2", "-G8", "-fopt-stack", "-mvu0-use-vf0-vf2"],
        "hoist_only": ["D_001DC038", "D_001DC03C", "D_001DC040", "D_001DC044"],
        "keep_cvt_div": 1,
    },
    "game/effect/effect109dAttitudeAdvanceTowardTarget.c": overlay_gp_profile(0x2412AC),
    "game/effect/effect109fRefreshAttitudeGateForTarget.c": overlay_gp_profile(0x2412AC),

    "game/guber/ammoPickupEmitDrawParticles.c": {
        **overlay_gp_profile(0x2412AC),
        "hoist_only": ['D_001DB248', 'D_001DB24C', 'D_001DB250', 'D_001DB254'],
        "keep_cvt_div": 1,
    },
    "game/effect/weaponRewardDrawOrbitingEffects.c": {
        **overlay_gp_profile(0x2412AC),
        "hoist_only": ['D_001DC0EC', 'D_001DC0F0', 'D_001DC0F4', 'D_001DC0F8'],
        "keep_cvt_div": 1,
    },

    "game/effect/effect109fRefreshAttitudeControllerState.c": overlay_gp_profile(0x2412AC),
    "game/moby/mobyAttitudeUpdateController.c": overlay_gp_profile(0x2412AC),

    "game/frame/frameUpdateGameplayCounters.c": {
        **overlay_gp_profile(0x240508),
        "hoist_only": ["D_001D9718", "D_001D5BCC"],
    },
    "game/mode/mode8RefreshTrackedMobies.c": {
        **overlay_gp_profile(0x2485E4),
        "flags": ["-O2", "-G64", "-fopt-stack"],
        "eeas_loop6": True,
    },
    "game/level/levelLoadBuildFrameTexTable.c": overlay_gp_profile(0x248080),
    # The first (constant-index) probe uses a full address. Only the
    # loop's load of the table base is relative to the overlay GP.
    "game/stream/levelStreamNormalizeLevelIndex.c": {
        **overlay_gp_profile(0x244EB0),
        "flags": ["-O2", "-G64", "-fopt-stack"],
        "as_flags": ["-G64"],
        "gp_address_size": 60,
    },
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
    "game/guber/family2ObjectFreeOutgoingPacket.c": {
        "flags": PRODG_PROFILE_CFLAGS["g8_ps2eeas"],
        "prodg": True,
        "strip": True,
        "ps2eeas": True,
        "gprel_aliases": {
            "D_2495EC": "D_001DDD5C",
            "D_2495E8": "D_001DDD58",
        },
    },
    "game/guber/family2ObjectFreeQueuedPacket.c": {
        "flags": PRODG_PROFILE_CFLAGS["g8_ps2eeas"],
        "prodg": True,
        "strip": True,
        "ps2eeas": True,
        "gprel_aliases": {
            "D_2495E0": "D_001DDD50",
        },
    },
    "game/guber/attachedMoby1080ListRemove.c": {
        "flags": ["-O2", "-G64"],
        "as_flags": ["-G64"],
        "prodg": True,
        "strip": True,
        "ps2eeas": True,
        "gprel_aliases": {"D_00249700": "D_001DDE70"},
    },
    "game/effects/effectChildListRemove.c": {
        "flags": ["-O2", "-G64"],
        "as_flags": ["-G64"],
        "prodg": True,
        "strip": True,
        "ps2eeas": True,
        "gprel_aliases": {"D_00249750": "D_001DDEC0"},
    },
    "game/guber/attachedMoby10adListRemove.c": {
        "flags": ["-O2", "-G64"],
        "as_flags": ["-G64"],
        "prodg": True,
        "strip": True,
        "ps2eeas": True,
        "gprel_aliases": {"D_002498A0": "D_001DE010"},
    },
    "game/camera/func_004346C0.c": {
        "flags": ["-O2", "-G8"],
        "as_flags": ["-G8"],
        "prodg": True,
        "strip": True,
        "ps2eeas": True,
        "hoist_only": ["D_001DC934"],
    },
    "game/render/renderQueueLoadingFadeStatePacket.c": {
        "flags": ["-O2", "-G8"],
        "as_flags": ["-G8"],
        "prodg": True,
        "strip": True,
        "ps2eeas": True,
        "gprel_aliases": {"D_00249150": "D_001DD8C0"},
    },
    "game/level/levelLoadCacheHeaderVectors.c": {
        "flags": ["-O2", "-G16"],
        "as_flags": ["-G16"],
        "prodg": True,
        "strip": True,
        "ps2eeas": True,
        "hoist_only": ["D_001DCC50"],
    },
    "game/moby/mobyResolveDamageSourceKind.c": {
        "flags": ["-O2", "-G32"],
        "as_flags": ["-G32"],
        "prodg": True,
        "strip": True,
        "ps2eeas": True,
        "trim_rodata_tail": 8,
    },
    "game/gfx/gfxEmitWorldGifStatePacket.c": {
        "flags": ["-O2", "-G8"],
        "as_flags": ["-G8"],
        "prodg": True,
        "strip": True,
        "ps2eeas": True,
        "gprel_aliases": {"D_00249150": "D_001DD8C0"},
    },
    "game/gfx/gfxEmitDefaultGifStatePacket.c": {
        "flags": ["-O2", "-G8"],
        "as_flags": ["-G8"],
        "prodg": True,
        "strip": True,
        "ps2eeas": True,
        "gprel_aliases": {"D_00249150": "D_001DD8C0"},
    },
    "game/gfx/gfxEmitExtendedGifStatePacket.c": {
        "flags": ["-O2", "-G8"],
        "as_flags": ["-G8"],
        "prodg": True,
        "strip": True,
        "ps2eeas": True,
        "gprel_aliases": {"D_00249150": "D_001DD8C0"},
    },
    "game/ui/uiEnginePopRenderState.c": {
        "flags": ["-O2", "-G8"],
        "as_flags": ["-G8"],
        "prodg": True,
        "strip": True,
        "ps2eeas": True,
    },
    "game/ui/matchHudGetPackedPlayerColor.c": {
        "flags": ["-O2", "-G32"],
        "as_flags": ["-G32"],
        "prodg": True,
        "strip": True,
        "ps2eeas": True,
        "hoist_only": ["D_1DABB8"],
    },
    "game/misc/renderAdjustGsDisplayOffset.c": {
        "flags": ["-O2", "-G8", "-fopt-stack"],
        "as_flags": ["-G8"],
        "prodg": True,
        "strip": True,
        "ps2eeas": True,
        "gprel_aliases": {'D_002405B4': 'D_001D4D24'},
    },
    "game/misc/renderQueueMainDrawEnvPacket.c": {
        "flags": ["-O2", "-G8", "-fopt-stack"],
        "as_flags": ["-G8"],
        "prodg": True,
        "strip": True,
        "ps2eeas": True,
        "gprel_aliases": {'D_00249150': 'D_001DD8C0'},
    },
    "game/misc/func_004C1498.c": {
        "flags": ["-O2", "-G8", "-fopt-stack"],
        "as_flags": ["-G8"],
        "prodg": True,
        "strip": True,
        "ps2eeas": True,
        "gprel_aliases": {'D_00249150': 'D_001DD8C0'},
    },
    "game/misc/vaLoadPalToGs.c": {
        "flags": ["-O2", "-G8", "-fopt-stack"],
        "as_flags": ["-G8"],
        "prodg": True,
        "strip": True,
        "ps2eeas": True,
        "gprel_aliases": {'D_00249150': 'D_001DD8C0'},
    },
    "game/misc/loadingImageEmitSecondaryPackets.c": {
        "flags": ["-O2", "-G8", "-fopt-stack"],
        "as_flags": ["-G8"],
        "prodg": True,
        "strip": True,
        "ps2eeas": True,
        "gprel_aliases": {'D_00249150': 'D_001DD8C0'},
    },
    "game/misc/func_004C1848.c": {
        "flags": ["-O2", "-G8", "-fopt-stack"],
        "as_flags": ["-G8"],
        "prodg": True,
        "strip": True,
        "ps2eeas": True,
        "gprel_aliases": {'D_00249150': 'D_001DD8C0'},
    },
    "game/misc/levelEmitLoadingClearGifState.c": {
        "flags": ["-O2", "-G8", "-fopt-stack"],
        "as_flags": ["-G8"],
        "prodg": True,
        "strip": True,
        "ps2eeas": True,
        "hoist_only": ['D_001DA150'],
        "gprel_aliases": {'D_00249150': 'D_001DD8C0'},
    },
    "game/misc/levelTickSceneLoadCallbacks.c": {
        "flags": ["-O2", "-G8", "-fopt-stack"],
        "as_flags": ["-G8"],
        "prodg": True,
        "strip": True,
        "ps2eeas": True,
        "hoist_only": ["D_001DA108", "D_001DA124", "D_001DA10C"],
        "gprel_aliases": {"D_002412AC": "D_001D5A1C"},
    },
    "game/misc/0x241A28__playerProbeNearestActiveCollisionVolume.c": {
        "flags": ["-O2", "-G8", "-fopt-stack"],
        "as_flags": ["-G8"],
        "prodg": True,
        "strip": True,
        "ps2eeas": True,
        "gprel_aliases": {'D_002412A0': 'D_001D5A10'},
    },
    "game/misc/0x2244D8__modeOverlayResolveAsyncState1.c": {
        "flags": ["-O2", "-G8", "-fopt-stack"],
        "as_flags": ["-G8"],
        "prodg": True,
        "strip": True,
        "ps2eeas": True,
        "hoist_only": ['D_001D7958'],
        "gprel_aliases": {'D_00240578': 'D_001D4CE8', 'D_0024057C': 'g_modeOverlayPromptFlags_Metropolis'},
    },
    "game/misc/0x1F19F0__cameraUpdateTargetModeAdvanceGate.c": {
        "flags": ["-O2", "-G8", "-fopt-stack"],
        "as_flags": ["-G8"],
        "prodg": True,
        "strip": True,
        "ps2eeas": True,
        "gprel_aliases": {'g_gfxFrameConfiguration_Metropolis': 'D_001D5BCC'},
    },
    "game/misc/0x2EF2C0__networkReceiveFamily2ObjectPacket.c": {
        "flags": ["-O2", "-G8", "-fopt-stack"],
        "as_flags": ["-G8"],
        "prodg": True,
        "strip": True,
        "ps2eeas": True,
        "gprel_aliases": {'D_002495F0': 'D_001DDD60'},
    },
    "game/misc/0x188568__effectChildListAdd.c": {
        "flags": ["-O2", "-G8", "-fopt-stack"],
        "as_flags": ["-G8"],
        "prodg": True,
        "strip": True,
        "ps2eeas": True,
        "gprel_aliases": {'D_00249750': 'D_001DDEC0'},
    },
    "game/misc/0x17DD40__attachedMoby1080ListAdd.c": {
        "flags": ["-O2", "-G8", "-fopt-stack"],
        "as_flags": ["-G8"],
        "prodg": True,
        "strip": True,
        "ps2eeas": True,
        "gprel_aliases": {'D_00249700': 'D_001DDE70'},
    },
    "game/misc/0x1C5528__attachedMoby10adListAdd.c": {
        "flags": ["-O2", "-G8", "-fopt-stack"],
        "as_flags": ["-G8"],
        "prodg": True,
        "strip": True,
        "ps2eeas": True,
        "gprel_aliases": {'D_002498A0': 'D_001DE010'},
    },
    "game/misc/0x284958__guiFixupWidgetAnimResources.c": {
        "flags": ["-O2", "-G8", "-fopt-stack"],
        "as_flags": ["-G8"],
        "prodg": True,
        "strip": True,
        "ps2eeas": True,
        "gprel_aliases": {'D_00242BDC': 'D_001D734C'},
    },
    "game/misc/0x2820B0__func_004C3C30.c": {
        "flags": ["-O2", "-G8", "-fopt-stack"],
        "as_flags": ["-G8"],
        "prodg": True,
        "strip": True,
        "ps2eeas": True,
        "hoist_only": ['g_shieldEffectSlotB'],
        "gprel_aliases": {'g_shieldEffectSlotA': 'g_mode8SharedMeterValue_Metropolis'},
    },
    "game/misc/0x2287F0__mobyRefreshReusableDynamicSlotCount.c": {
        "flags": ["-O2", "-G8", "-fopt-stack"],
        "as_flags": ["-G8"],
        "prodg": True,
        "strip": True,
        "ps2eeas": True,
        "gprel_aliases": {'D_00248500': 'D_001DCC70'},
    },
    "game/render/gfxRemoveDmaInterruptHandlers.c": overlay_gp_profile(0x249168),
    "game/render/gfxRenderWorldGeometryPass.c": overlay_gp_profile(0x249150),
    "game/render/loadingImageEmitPrimaryMainPacket.c": {
        **overlay_gp_profile(0x249150),
        "hoist_only": ["D_001DA4A4"],
    },
    "game/render/loadingImageEmitPrimaryOverlayPacket.c": {
        **overlay_gp_profile(0x249150),
        "hoist_only": ["D_001DA4A4"],
    },
    "game/mode/func_00465FD0.c": overlay_gp_profile(0x24057C, 0x240578),
    "game/mode/func_00465748.c": overlay_gp_profile(0x24057C, 0x240578),
    "game/ui/uiMsgRememberRecentId.c": {
        **overlay_gp_profile(0x241598),
        "eeas_loop6": True,
    },
    "game/misc/func_004830A8.c": overlay_gp_profile(0x2482CC),
    "game/moby/mobyRenderDrawRange.c": overlay_gp_profile(0x2485D8),
    "game/moby/mobyBuildAndDispatchActiveUpdateChain.c": overlay_gp_profile(0x2485E8),
    "game/vehicle/vehicleChildClearPendingSeatRequests.c": overlay_gp_profile(0x2412A0),
    "game/ui/uiUpdatePlayerHudBundles.c": overlay_gp_profile(0x242BD0),
    "game/mode/mode8Exit.c": overlay_gp_profile(0x248808, 0x248810),
    "game/render/renderToggleRecordFlag8.c": overlay_gp_profile(
        0x249070, 0x249064, split_addresses=False
    ),
    "game/vehicle/vehicleWeaponNetEventFree.c": overlay_gp_profile(0x2495F8, 0x2495FC),
    "game/misc/0x1A51B8__effect109dQueueDetachChildEvent.c": {
        "flags": ["-O2", "-G8", "-fopt-stack"],
        "as_flags": ["-G8"],
        "prodg": True,
        "strip": True,
        "ps2eeas": True,
        "gprel_aliases": {'D_002412A0': 'D_001D5A10'},
    },
}


_R5900_COND_BRANCHES = frozenset({
    "beq", "bne", "beqz", "bnez", "blez", "bgtz", "bltz", "bgez",
    "beql", "bnel", "blezl", "bgtzl", "bltzl", "bgezl",
    "bc1t", "bc1f", "bc1tl", "bc1fl",
})

_R5900_DELAY_SLOT_INSNS = _R5900_COND_BRANCHES | frozenset({
    "b", "j", "jr", "jal", "jalr",
})


def layout_ee_quad_frame(asm_text: str, *, leaf: bool = False, branch_restores: bool = False,
                         surface_probes: bool = False) -> str:
    """Use ascending 16-byte GPR slots for a ProDG full-width EE frame.

    Without -fopt-stack, ProDG reserves 16 bytes per saved GPR but lays
    them out high to low and spills only the low half of ra. The alternate
    ABI preserves all 128 bits in register order. Derive slots only from
    compiler metadata. Leave arguments, FP saves and frame size unchanged.
    """
    lines = asm_text.splitlines(keepends=True)
    frames = re.findall(r"(?m)^\s*\.frame\s+\$sp,(\d+),\$31\s+# vars= (\d+), regs= (\d+)/(\d+), args= (\d+), extra= 0$", asm_text)
    masks = re.findall(r"(?m)^\s*\.mask\s+(0x[\da-fA-F]+),(-?\d+)$", asm_text)
    if len(frames) != 1 or len(masks) != 1:
        raise ValueError("expected one fixed EE frame with known local size")
    size, local_bytes, words, floats, args = map(int, frames[0])
    base = local_bytes + args
    mask, offset = (int(x, 0) for x in masks[0])
    regs = [i for i in range(32) if mask & (1 << i)]
    end = base + 16 * len(regs)
    if leaf:
        # Straight-line leaf frames omit ra. Require a single return and
        # reject calls, branches and any other use of the return register.
        flow = []
        for line in lines:
            code = line.split("#", 1)[0].strip()
            if not code or code.startswith(".") or code.endswith(":"):
                continue
            if re.match(r"^(?:b|j)", code) or re.search(r"\$(?:31|ra)\b", code):
                flow.append(" ".join(code.split()))
        if flow != ["j $31"] or 31 in regs:
            raise ValueError("expected a straight-line leaf frame")
    if (not regs or (not leaf and regs[-1] != 31) or mask & ~0xC0FF0000 or words != 2 * len(regs)
            or (args | local_bytes) % 16 or size != end + 16 * ((floats + 1) // 2)
            or size + offset != end - 16):
        raise ValueError("unexpected EE frame layout")

    alternate = set()
    if branch_restores:
        # A branch to the second epilogue instruction can restore the
        # first register in its delay slot. Validate both routes before
        # assigning the same slot to all copies of that one load.
        if leaf or regs[0] != 16:
            raise ValueError("expected a non-leaf frame starting at s0")
        loads = [i for i, line in enumerate(lines) if re.match(r"\s*lq\s+\$16,", line)]
        if len(loads) < 2 or loads[-1] + 1 >= len(lines):
            raise ValueError("missing shared first restore")
        label = re.fullmatch(r"(\$L\d+):", lines[loads[-1] + 1].strip())
        if not label or sum(line.strip() == label[0] for line in lines) != 1:
            raise ValueError("missing unique epilogue label")
        for i in loads[:-1]:
            expected_branch = ["b", label[1]]
            if surface_probes and i == loads[-2]:
                # A zero sample count takes the likely branch. Otherwise
                # its restore is annulled and s0 remains the sample pointer.
                expected_branch = ["beql", "$4,$0," + label[1]]
            if (i < 3 or [line.split() for line in lines[i-3:i]] != [
                    [".set", "noreorder"], [".set", "nomacro"], expected_branch]
                    or [line.split() for line in lines[i+1:i+3]] != [
                        [".set", "macro"], [".set", "reorder"]]
                    or lines[i].split() != lines[loads[-1]].split()):
                raise ValueError("unexpected branch restore")
            alternate.add(i)

    seen = set()
    for index, line in enumerate(lines):
        ref = re.search(r"(-?\d+)\(\$sp\)", line)
        if not ref or not base <= int(ref[1]) < end:
            continue
        op = re.fullmatch(r"\s*([sl])([qd])\s+\$(fp|\d+),(\d+)\(\$sp\)\s*", line)
        if not op:
            raise ValueError("overlapping access in EE save area")
        reg = 30 if op[3] == "fp" else int(op[3])
        key = (op[1], reg)
        if (reg not in regs or op[2] != ("d" if reg == 31 else "q")
                or int(op[4]) != end - 16 * (regs.index(reg) + 1)
                or key in seen
                or (op[1] == "l" and ("s", reg) not in seen)):
            raise ValueError("unexpected EE save or restore")
        if index not in alternate:
            seen.add(key)
        slot = base + 16 * regs.index(reg)
        lines[index] = f"\t{op[1]}q\t${op[3]},{slot}($sp)\n"
    if len(seen) != 2 * len(regs):
        raise ValueError("incomplete EE save or restore set")
    return "".join(lines)



def schedule_ee_billboard_setup(source: str) -> str:
    """Keep the camera load and position copy together before preparing call arguments."""
    lines = source.splitlines(keepends=True)
    code = [" ".join(line.split()) for line in lines]
    reg = r"\$(?:[2-9]|1[0-9]|2[0-5])"
    pattern = re.compile(
        rf"lq ({reg}),0\(({reg})\)\n"
        rf"#APP\nlui ({reg}),%hi\((\w+)\)\n#NO_APP\n"
        rf"sw ({reg}),64\(\$sp\)\n"
        rf"addu \2,\$sp,144\n"
        rf"#APP\nlqc2 vf2,%lo\(\4\)\(\3\)\n#NO_APP\n"
        rf"mov\.s \$f12,\$f20\n"
        rf"#APP\nsq \1,192\(\$sp\)\n#NO_APP\n"
        rf"sw \5,76\(\$sp\)\nsw \5,72\(\$sp\)\nmove \$4,\2"
    )
    sites = []
    reorder = True
    for i, line in enumerate(code):
        if line in (".set noreorder", ".set reorder"):
            reorder = line == ".set reorder"
        if not reorder or not line.startswith("lq "):
            continue
        match = pattern.fullmatch("\n".join(code[i:i + 16]))
        if match:
            origin, axis, high, _, color = match.groups()
            if len({origin, axis, high, color}) != 4:
                raise ValueError("dependent billboard setup registers")
            sites.append(i)
    if len(sites) != 1:
        raise ValueError("expected one billboard matrix setup")
    i = sites[0] + 5
    # Only delay the frame address and FP move. All memory accesses retain order.
    address, load, scale, store, tint = (lines[i], lines[i+1:i+4], lines[i+4],
                                         lines[i+5:i+8], lines[i+8])
    lines[i:i+9] = [*load, *store, address, tint, scale]
    return "".join(lines)


def schedule_ee_orbit_loads(source: str) -> str:
    """Issue the orbit state and owner table loads before independent arithmetic."""
    lines = source.splitlines(keepends=True)
    code = [" ".join(line.split()) for line in lines]
    reg = r"\$(?:[2-9]|1[0-9]|2[0-5])"
    vector = re.compile(
        rf"lqc2 (vf\d+),\d+\({reg}\)\nlqc2 (vf\d+),\d+\(\$sp\)\n"
        rf"vadd\.xyz \2,\2,\1\n#NO_APP\nlw {reg},\d+\(\$sp\)\n"
        r"#APP\nsqc2 \2,\d+\(\$sp\)"
    )
    scalar = re.compile(
        rf"l\.s (\$f\d+),\d+\(({reg})\)\nmove ({reg}),({reg})\n"
        rf"lw \2,\d+\(({reg})\)\nadd\.s \1,\$f\d+,\1"
    )
    pairs = []
    reorder = True
    for i, line in enumerate(code):
        if line in (".set noreorder", ".set reorder"):
            reorder = line == ".set reorder"
        if not reorder:
            continue
        if line.startswith("lqc2 ") and vector.fullmatch("\n".join(code[i:i + 7])):
            pairs.append(("vector", i + 2, i + 4))
        if line.startswith("l.s "):
            match = scalar.fullmatch("\n".join(code[i:i + 4]))
            if match:
                _, table, dest, src, owner = match.groups()
                if len({table, dest, src, owner}) != 4:
                    raise ValueError("dependent owner load and color copy")
                pairs.append(("scalar", i + 1, i + 2))
    if [kind for kind, _, _ in pairs] != ["vector", "scalar"]:
        raise ValueError("expected one vector and one scalar orbit load pair")
    for kind, first, second in pairs:
        if kind == "vector":
            add, end, load, begin = lines[first:second + 2]
            lines[first:second + 2] = [end, load, begin, add]
        else:
            lines[first], lines[second] = lines[second], lines[first]
    return "".join(lines)



def schedule_ee_color_masks(source: str) -> str:
    """Fill empty FP branch slots with independent high-half color masks."""
    lines = source.splitlines(keepends=True)
    code = [" ".join(line.split("#", 1)[0].split()) for line in lines]
    labels = {op[:-1]: i for i, op in enumerate(code) if op.endswith(":")}
    enabled = True
    slots = []
    for i, op in enumerate(code):
        if op in (".set noreorder", ".set reorder"):
            enabled = op == ".set reorder"
            continue
        branch = re.fullmatch(r"bc1[tf] (\$L\d+)", op)
        if not enabled or not branch or i + 3 >= len(code):
            continue
        load = re.fullmatch(r"lbu (\$\d+),1\((\$\d+)\)", code[i + 1])
        if not load or code[i + 2] != "li $5,-2147483648":
            continue
        if "$5" in load.groups() or not re.fullmatch(r"c\.(lt|eq)\.s \$f\d+,\$f\d+", code[i - 2]):
            raise ValueError("unsafe byte load or missing floating comparison")
        if lines[i - 1].strip() != "#nop" or not re.fullmatch(r"lbu \$\d+,2\(" + re.escape(load[2]) + r"\)", code[i + 3]):
            raise ValueError("unexpected comparison or color load sequence")
        # The taken path executes the mask too. Require a fresh definition
        # before any use on every forward path, including branch delay slots.
        pending = [labels[branch[1]]]
        visited = set()
        while pending:
            j = pending.pop()
            if j in visited:
                continue
            visited.add(j)
            if j <= i + 3 or j >= len(code):
                raise ValueError("unproven color mask lifetime")
            ins = code[j]
            if not ins or ins.endswith(":") or ins.startswith((".set ", ".p2align ")):
                pending.append(j + 1)
                continue
            if re.fullmatch(r"li \$5,-?\d+|lw \$5,\d+\(\$(?!5\))\d+\)", ins):
                continue
            if re.search(r"\$5\b", ins):
                raise ValueError("color mask register live at branch target")
            jump = re.fullmatch(r"(?:b |bc1[tf]l? |b(?:ne|eq)l? \$\d+,\$\d+,)(\$L\d+)", ins)
            if jump:
                dest = labels[jump[1]]
                if dest <= j:
                    raise ValueError("loop in color mask lifetime")
                pending.append(dest)
                # Scan the slot and fallthrough even for unconditional jumps.
            elif ins not in ("jal randomFloatRange_Metropolis", "jal vaColorLerpFunc_Metropolis"):
                if ins.split()[0] not in {
                    "lbu", "lw", "li", "move", "sw", "sll", "srl", "or", "ori",
                    "mtc1", "mov.s", "c.eq.s", "c.lt.s", "li.s", "neg.s",
                    "l.s", "s.s", "add.s", "sub.s",
                }:
                    raise ValueError("unknown operation in color mask lifetime")
            elif ins.startswith("jal vaColor") and not re.fullmatch(r"lw \$5,\d+\(\$(?!5\))\d+\)", code[j + 1]):
                raise ValueError("expected color argument in call slot")
            pending.append(j + 1)
        slots.append(i)
    if len(slots) != 2:
        raise ValueError("expected two independent color masks")
    for i in reversed(slots):
        branch, load, mask = lines[i:i + 3]
        lines[i:i + 3] = ["\t.set\tnoreorder\n", branch, mask, "\t.set\treorder\n", load]
    return "".join(lines)


def schedule_ee_frame_setup(source: str) -> str:
    """Reorder independent frame saves and argument copies before the first call."""
    lines = source.splitlines(keepends=True)
    code = [" ".join(line.split("#", 1)[0].split()) for line in lines]
    frames = [i for i, op in enumerate(code) if op.startswith("subu $sp,$sp,")]
    if len(frames) != 1:
        raise ValueError("expected one frame allocation")
    begin = frames[0]
    if not begin or not code[begin - 1].startswith(".fmask "):
        raise ValueError("expected a frame after the register masks")
    if any(op.startswith(".set noreorder") for op in code[:begin]):
        raise ValueError("unexpected delay slot before frame")
    size = int(code[begin].split(",")[-1])
    if size <= 0 or size % 16:
        raise ValueError("unaligned EE frame")
    changes = []
    save = re.compile(r"sd \$(1[6-9]|2[0-3]|31),(\d+)\(\$sp\)")
    for i in range(begin + 1, len(code) - 2):
        op = code[i]
        if not op or op.split()[0] not in {"nor", "sd", "move", "li", "mult", "addu", "s.s", "movn", "movz", "lqc2"}:
            break
        pair = [save.fullmatch(x) for x in code[i:i + 2]]
        if all(pair):
            (left, a), (right, b) = [tuple(map(int, m.groups())) for m in pair]
            if a % 8 or b % 8 or max(a, b) >= size or a == b:
                raise ValueError("overlapping or invalid frame saves")
            if left > right and a > b:
                changes.append((i, i + 2, [1, 0]))
        # Keep the incoming argument copy after the return address and FP
        # saves. The VU arithmetic touches only the two loaded vector registers.
        if op.startswith("move ") and i == begin + 4:
            group = "\n".join(" ".join(s.split()) for s in lines[i - 3:i + 6])
            match = re.fullmatch(
                r"lqc2 (vf[12]),0\(\$[5-7]\)\nsd (\$1[6-9]),(\d+)\(\$sp\)\n"
                r"lqc2 (vf[12]),0\(\$[5-7]\)\nmove \2,\$4\n#APP\n"
                r"v(?:sub|add)\.xyz \1,\1,\4\n#NO_APP\n"
                r"sd \$31,(\d+)\(\$sp\)\ns\.s \$f2\d,(\d+)\(\$sp\)", group)
            if match:
                v, _, a, w, b, c = match.groups()
                if v == w or any(int(x) % 8 for x in (a, b, c)) or not (int(a) + 8 <= int(b) <= int(c) - 8 <= size - 12):
                    raise ValueError("unexpected VU frame layout")
                changes.append((i, i + 6, [4, 1, 2, 3, 5, 0]))
        # An unconditional argument copy may issue before a conditional
        # select into a different saved register and a return address spill.
        if re.fullmatch(r"mov[nz] \$(?:1[6-9]|2[0-3]),\$\d+,\$\d+", op):
            if re.fullmatch(r"sd \$31,\d+\(\$sp\)", code[i + 1]) and re.fullmatch(
                    r"move \$4,\$[5-7]", code[i + 2]):
                if "$4" in op.split()[1].split(",") or "$31" in op:
                    raise ValueError("dependent argument copy")
                changes.append((i, i + 3, [2, 1, 0]))
    if len(changes) != 1:
        raise ValueError("expected one independent frame scheduling group")
    start, end, order = changes[0]
    lines[start:end] = [lines[start + n] for n in order]
    return "".join(lines)

def pad_ee_index_divisions(source: str) -> str:
    """Allow one idle slot after scaling the index before paired divisions."""
    lines = source.splitlines(keepends=True)
    code = [" ".join(line.split()) for line in lines]
    divs = [i for i, op in enumerate(code) if op.startswith("div.s ")]
    if len(divs) != 2 or divs[1] != divs[0] + 2 or divs[0] < 4:
        raise ValueError("expected two divisions separated by an address load")
    first = divs[0]
    group = re.fullmatch(
        r"l\.s (\$f\d+),(\w+)\naddu (\$\d+),\3,-1\nl\.s (\$f\d+),(\w+)\nsll \3,\3,2\n"
        r"div\.s \1,\$f\d+,\1\nla \$\d+,\5\ndiv\.s \4,\$f\d+,\4\nla \$\d+,\2",
        "\n".join(code[first - 4:first + 4]))
    directives = [op for op in code[:first] if op in (".set noreorder", ".set reorder")]
    if directives and directives[-1] != ".set reorder":
        raise ValueError("unexpected division directive")
    if not group or group[1] == group[4] or group[2] == group[5]:
        raise ValueError("unexpected indexed scale operands")
    lines.insert(first, "\tnop\n")
    return "".join(lines)


def schedule_ee_damage_burst(source: str) -> str:
    """Interleave independent outgoing stores with argument loads for a burst."""
    import re

    lines = source.splitlines(keepends=True)
    code = [" ".join(line.partition("#")[0].split()) for line in lines]
    # Register roles are fixed here. Every source survives until its store,
    # including the old values in a1, a2 and t0-t3 before their new loads.
    forms = [
        r"ori \$2,\$2,0x[\da-fA-F]{1,4}", r"ori \$3,\$3,0x[\da-fA-F]{1,4}",
        r"sw \$5,", r"mov\.s \$f14,\$f13", r"sw \$6,", r"move \$4,\$16",
        r"sw \$8,", r"move \$5,\$0", r"sw \$9,", r"li \$6,",
        r"sw \$10,", r"li \$7,", r"sw \$11,", r"li \$8,",
        r"li\.s \$f12,[-+.\deE]+", r"li \$9,", r"li\.s \$f15,[-+.\deE]+",
        r"li \$10,", r"sw \$2,", r"move \$11,\$0", r"sw \$12,", r"sw \$3,",
    ]
    reorder = True
    sites = []
    for i, line in enumerate(code):
        if line in (".set noreorder", ".set reorder"):
            reorder = line == ".set reorder"
        if not reorder or not re.fullmatch(forms[0], line) or i + len(forms) > len(code):
            continue
        slots = set()
        for form, op in zip(forms, code[i:]):
            if form.startswith("sw "):
                match = re.fullmatch(form + r"(\d+)\(\$sp\)", op)
                if not match or int(match[1]) > 32767 or int(match[1]) % 8 or int(match[1]) in slots:
                    break
                slots.add(int(match[1]))
            elif form.startswith("li "):
                match = re.fullmatch(form + r"(\d+)", op)
                if not match or int(match[1]) > 32767:
                    break
            elif not re.fullmatch(form, op):
                break
        else:
            sites.append(i)
    if len(sites) != 1:
        raise ValueError("expected one independent damage burst setup")
    i = sites[0]
    order = (1, 2, 4, 0, 6, 3, 8, 5, 10, 7, 12, 9, 14, 11, 16, 13, 20, 15, 18, 17, 21, 19)
    lines[i:i + len(forms)] = [lines[i + j] for j in order]
    return "".join(lines)


def schedule_ee_burst_arguments(source: str) -> str:
    """Delay completion and spill of one split immediate during burst setup."""
    import re

    lines = source.splitlines(keepends=True)
    code = [" ".join(line.partition("#")[0].split()) for line in lines]
    # ORI may cross the other ORI and store only if neither touches its
    # destination. The later stack stores must name different aligned slots.
    low = re.compile(r"ori (\$\d+),\1,0x([0-9a-fA-F]{1,4})")
    spill = re.compile(r"sw (\$\d+),(\d+)\(\$sp\)")
    imm = re.compile(r"li (\$\d+),(\d+)")
    sites = []
    reorder = True
    for i, line in enumerate(code):
        if line in (".set noreorder", ".set reorder"):
            reorder = line == ".set reorder"
        if not reorder or i + 22 >= len(code):
            continue
        first = low.fullmatch(line)
        if not first or first[1] != "$2":
            continue
        second = low.fullmatch(code[i + 1])
        store = spill.fullmatch(code[i + 2])
        if not second or not store or "$2" in (second[1], store[1]):
            continue
        j = i + 17
        left = spill.fullmatch(code[j])
        load = imm.fullmatch(code[j + 1])
        right = spill.fullmatch(code[j + 2])
        if not left or not load or not right or left[1] != first[1]:
            continue
        if load[1] in (left[1], right[1], "$29") or int(load[2]) > 32767:
            continue
        if code[j + 3] != "move $11,$0" or not code[j + 4].startswith("sw " + second[1] + ","):
            continue
        offsets = [int(store[2]), int(left[2]), int(right[2])]
        if len(set(offsets)) != 3 or any(x > 32767 or x % 8 for x in offsets):
            continue
        # Require straight-line argument setup through the second spill.
        if not all(re.fullmatch(r"(?:sw|li|move|mov\.s|li\.s) [^;:]+", op)
                   for op in code[i + 3:j]):
            continue
        sites.append((i, j))
    if len(sites) != 1:
        raise ValueError("expected one independent burst argument setup")
    i, j = sites[0]
    lines[i:i + 3] = lines[i + 1:i + 3] + [lines[i]]
    lines[j], lines[j + 2] = lines[j + 2], lines[j]
    return "".join(lines)


def schedule_ee_vector_pair(source: str) -> str:
    """Finish x and z of the first stack vector before addressing the second."""
    import re

    lines = source.splitlines(keepends=True)
    code = [" ".join(line.partition("#")[0].split()) for line in lines]
    store = re.compile(r"s\.s \$f(?:[12]?\d|3[01]),(\d+)\(\$sp\)")
    sites = []
    reorder = True
    for i, line in enumerate(code):
        if line in (".set noreorder", ".set reorder"):
            reorder = line == ".set reorder"
        if not reorder or i < 2 or i + 2 >= len(code) or line != "addu $6,$sp,16":
            continue
        if code[i - 2] != "move $5,$sp":
            continue
        # Neither floating store can use the integer argument register.
        operands = [store.fullmatch(code[i + j]) for j in (-1, 1, 2)]
        if all(operands) and [int(m[1]) for m in operands] == [0, 8, 20]:
            sites.append(i)
    if len(sites) != 1:
        raise ValueError("expected one adjacent stack vector pair")
    i = sites[0]
    lines[i], lines[i + 1] = lines[i + 1], lines[i]
    return "".join(lines)


def schedule_ee_field_stores(source: str) -> str:
    """Issue an independent halfword store before masking the adjacent field."""
    import re

    lines = source.splitlines(keepends=True)
    code = [" ".join(line.partition("#")[0].split()) for line in lines]
    store = re.compile(r"sh \$(\d+),(\d+)\(\$(\d+)\)")
    mask = re.compile(r"ori \$(\d+),\$\1,0x[0-9a-fA-F]{1,4}")
    reorder = True
    sites = []
    for i, line in enumerate(code):
        if line in (".set noreorder", ".set reorder"):
            reorder = line == ".set reorder"
        if not reorder or i + 2 >= len(code):
            continue
        op = mask.fullmatch(line)
        if not op:
            continue
        left, right = (store.fullmatch(x) for x in code[i + 1:i + 3])
        if not left or not right or left[3] != right[3] or right[1] != op[1]:
            continue
        if op[1] in ("0", left[1], left[3]):
            continue
        offset = int(left[2])
        if offset % 2 == 0 and offset + 2 == int(right[2]) <= 32767:
            sites.append(i)
    if len(sites) != 1:
        raise ValueError("expected a single adjacent halfword field pair")
    i = sites[0]
    lines[i], lines[i + 1] = lines[i + 1], lines[i]
    return "".join(lines)


def schedule_ee_spawn_arguments(source: str) -> str:
    """Group normalization arguments and alternate state stores with particle arguments."""
    import re

    lines = source.splitlines(keepends=True)
    code = [" ".join(line.partition("#")[0].split()) for line in lines]
    saved = r"\$(?:1[6-9]|2[0-3])"
    setup = re.compile(
        rf"sh \$4,50\(({saved})\)\nli\.s \$f12,[-+.\deE]+\nmove \$5,({saved})\n"
        rf"sb \$0,32\(\1\)\nmove \$4,({saved})\nsb \$6,48\(\1\)\n"
        rf"addu \2,\1,16\nsb \$3,49\(\1\)"
    )
    outputs = re.compile(
        rf"move \$4,({saved})\nsw ({saved}),52\(({saved})\)\n"
        rf"move \$5,({saved})\nsw \4,24\(\3\)\nsw \$2,56\(\3\)"
    )
    sites = []
    reorder = True
    for i, line in enumerate(code):
        if line in (".set noreorder", ".set reorder"):
            reorder = line == ".set reorder"
        if not reorder:
            continue
        for pattern, count in ((setup, 8), (outputs, 5)):
            match = pattern.fullmatch("\n".join(code[i:i + count]))
            if match:
                if len(set(match.groups())) != len(match.groups()):
                    raise ValueError("overlapping spawn registers")
                sites.append((pattern, i, match[2] if pattern is setup else match[1]))
    if len(sites) != 2 or sites[0][0] is not setup or sites[1][0] is not outputs or sites[0][2] != sites[1][2]:
        raise ValueError("expected normalization followed by particle setup")
    i, j = sites[0][1], sites[1][1]
    # Copy the direction before reusing its register for the position.
    # The store order and the old value of the first argument are preserved.
    lines[i:i + 7] = [lines[i + k] for k in (1, 2, 0, 6, 3, 4, 5)]
    lines[j], lines[j + 1] = lines[j + 1], lines[j]
    lines[j + 2], lines[j + 3] = lines[j + 3], lines[j + 2]
    return "".join(lines)


def schedule_ee_camera_loads(source: str) -> str:
    """Fill the vector load latency with the independent camera pointer read."""
    import re

    lines = source.splitlines(keepends=True)
    code = [" ".join(line.split()) for line in lines]
    reg = r"\$(?:[2-9]|1[0-9]|2[0-5])"
    pair = re.compile(
        rf"lw \$fp,72\(({reg})\)\nlw ({reg}),-16\(({reg})\)\n#APP\n"
        rf"lqc2 (vf[12]),48\(({reg})\)\nvsub\.xyz \4,\4,(vf[12])\n#NO_APP"
    )
    sites = []
    reorder = True
    for i, line in enumerate(code):
        if line in (".set noreorder", ".set reorder"):
            reorder = line == ".set reorder"
        if not reorder or not line.startswith("lw $fp,"):
            continue
        match = pair.fullmatch("\n".join(code[i:i + 6]))
        if match:
            if len(set(match.groups())) != 6:
                raise ValueError("overlapping camera registers")
            sites.append(i)
    if len(sites) != 1:
        raise ValueError("expected one camera pointer and vector load pair")
    i = sites[0]
    # Only reads and a VU subtraction. Neither integer output feeds the vector.
    lines[i:i + 6] = [lines[i + k] for k in (2, 3, 1, 4, 5, 0)]
    return "".join(lines)


def schedule_ee_scalar_stores(source: str, *, outgoing: bool) -> str:
    """Prioritize the outgoing argument or the aligned word in a pair of stores."""
    import re

    lines = source.splitlines(keepends=True)
    code = [" ".join(line.partition("#")[0].split()) for line in lines]
    reg = r"\$(?:[2-9]|1[0-9]|2[0-5])"
    if outgoing:
        # This profile is for a static slot and a disjoint outgoing stack
        # argument. Neither store uses the sign-extended argument register.
        order = re.compile(
            rf"sh ({reg}),72\(({reg})\)\ndsll ({reg}),\3,32\n"
            rf"dsra \3,\3,32\nsw ({reg}),8\(\$sp\)"
        )
        distance = 3
    else:
        # The byte and float offsets are disjoint within one widget.
        order = re.compile(rf"sb ({reg}),74\(({reg})\)\ns\.s \$f\d+,40\(\2\)")
        distance = 1
    sites = []
    reorder = True
    for i, line in enumerate(code):
        if line in (".set noreorder", ".set reorder"):
            reorder = line == ".set reorder"
        if not reorder or not line.startswith(("sb ", "sh ")):
            continue
        match = order.fullmatch("\n".join(code[i:i + distance + 1]))
        if match:
            if len(set(match.groups())) != len(match.groups()):
                raise ValueError("overlapping store setup registers")
            sites.append(i)
    if len(sites) != 1:
        raise ValueError("expected a single scalar store pair")
    i = sites[0]
    lines[i], lines[i + distance] = lines[i + distance], lines[i]
    return "".join(lines)


def schedule_ee_quad_packet_frame(source: str, *, entry: bool) -> str:
    """Schedule independent frame operations around the rotated quad packet."""
    import re

    lines = source.splitlines(keepends=True)
    code = [" ".join(line.partition("#")[0].split()) for line in lines]
    if entry:
        # Center y is a separate stack slot from the saved link and both
        # incoming arguments. The shift and loads use only integer registers.
        sequence = re.compile(
            r"s\.s \$f\d+,36\(\$sp\)\nld \$22,256\(\$sp\)\n"
            r"sll \$18,\$18,4\nld \$21,264\(\$sp\)\nsq \$31,224\(\$sp\)"
        )
        order = (1, 2, 3, 4, 0)
    else:
        # Keep one restore between loading the global packet cursor and
        # advancing it. Neither restore targets the cursor register.
        sequence = re.compile(
            r"ld \$16,112\(\$sp\)\nlw \$2,D_00249150\n"
            r"ld \$17,120\(\$sp\)\naddu \$2,\$2,112"
        )
        order = (1, 0, 3, 2)
    sites = []
    reorder = True
    for i, line in enumerate(code):
        if line in (".set noreorder", ".set reorder"):
            reorder = line == ".set reorder"
        if reorder and sequence.fullmatch("\n".join(code[i:i + len(order)])):
            sites.append(i)
    if len(sites) != 1:
        raise ValueError("expected one independent quad packet frame sequence")
    i = sites[0]
    lines[i:i + len(order)] = [lines[i + j] for j in order]
    return "".join(lines)


def schedule_ee_track_arguments(source: str, *, loop: bool) -> str:
    """Use the retail temporary lifetimes for track loader arguments."""
    import re

    lines = source.splitlines(keepends=True)
    code = [" ".join(line.partition("#")[0].split()) for line in lines]
    reorder = True
    active = []
    for op in code:
        if op in (".set noreorder", ".set reorder"):
            reorder = op == ".set reorder"
        active.append(reorder)
    if loop:
        # All three outgoing temporaries die at their respective spills.
        # Check each definition and use, including the fresh ABI arguments.
        reg = re.compile(r"\$(?:9|10|11)\b")
        uses = [i for i, line in enumerate(code) if reg.search(line)]
        roles = [
            r"addu \$11,\$12,68", r"dsll \$11,\$11,32",
            r"lui \$10,%hi\((\w+)\)", r"dsrl \$11,\$11,32",
            r"addiu \$10,\$10,%lo\(\1\)", r"li \$9,1",
            r"sw \$9,8\(\$sp\)", r"sw \$10,16\(\$sp\)", r"sd \$11,24\(\$sp\)",
            r"move \$9,\$0", r"li \$10,1", r"move \$11,\$0",
        ]
        if not re.fullmatch("\n".join(roles), "\n".join(code[i] for i in uses)):
            raise ValueError("unexpected track temporary lifetime")
        ops = code[uses[0]:uses[-1] + 1]
        if not active[uses[0]] or not all(re.fullmatch(r"(?:addu|addiu|li|lui|lw|sll|sra|dsll|dsrl|dsra|ori|sw|sd|sh|move) [^;:]+", op)
                   for op in ops):
            raise ValueError("track temporaries must form a single basic block")
        rotate = {"$9": "$11", "$10": "$9", "$11": "$10"}
        for i in uses[:-3]:
            lines[i] = reg.sub(lambda m: rotate[m[0]], lines[i])
    else:
        # Delay the upper context shift and lower mask half across three
        # independent register operations each. No memory accesses move.
        forms = [
            r"dsll \$3,\$3,32", r"li \$6,\d+", r"li \$7,\d+", r"li \$10,\d+",
            r"li \$2,-65536", r"addu \$4,\$5,\$4", r"ori \$2,\$2,0xffff",
            r"li \$12,1", r"sll \$8,\$14,16", r"dsrl \$3,\$3,32",
        ]
        pattern = re.compile("\n".join(forms))
        sites = [i for i, op in enumerate(code) if active[i] and op.startswith("dsll ")
                 and pattern.fullmatch("\n".join(code[i:i + len(forms)]))]
        if len(sites) != 1 or any(int(code[sites[0] + j].split(",")[1]) > 65535 for j in (1, 2, 3)):
            raise ValueError("unexpected transition argument setup")
        for i in (sites[0], sites[0] + 6):
            lines[i:i + 4] = lines[i + 1:i + 4] + [lines[i]]
    return "".join(lines)


def schedule_ee_track_start(source: str) -> str:
    """Release the slot pointer at its spill before storing the track number."""
    import re

    lines = source.splitlines(keepends=True)
    code = [" ".join(line.partition("#")[0].split()) for line in lines]
    # The track and slot temporaries share no input or output with the ABI
    # arguments that replace them. Check both live ranges before swapping.
    reg = re.compile(r"\$(?:10|11)\b")
    uses = [i for i, op in enumerate(code) if reg.search(op)]
    roles = [
        r"move \$10,\$4", r"bltz \$10,\$L\d+", r"sll \$2,\$10,3",
        r"addu \$2,\$10,1", r"addu \$11,\$12,68",
        r"dsll \$11,\$11,32", r"dsrl \$11,\$11,32",
        r"sh \$10,72\(\$12\)", r"sd \$11,24\(\$sp\)",
        r"li \$10,1", r"move \$11,\$0",
    ]
    if len(uses) != len(roles) or not all(re.fullmatch(form, code[i]) for form, i in zip(roles, uses)):
        raise ValueError("unexpected track or slot temporary lifetime")
    i = uses[7]
    # All five stores address distinct fields or the outgoing stack. The
    # state store stays ahead of the instruction clearing its source.
    group = [
        code[i], "dsll $4,$4,32", "dsra $4,$4,32", "sh $6,78($12)",
        "dsll $5,$5,32", "dsra $5,$5,32", "sw $7,88($12)", "sra $8,$8,16",
        "sw $9,92($12)", "move $6,$0", "sd $11,24($sp)",
    ]
    if code[i:i + len(group)] != group or uses[8] != i + 10:
        raise ValueError("expected independent static slot and outgoing stores")
    if any(op.startswith(("j", "bal", "bgezal", "bltzal")) for op in code[uses[0]:uses[-1]]):
        raise ValueError("unexpected transfer during track setup")
    if next((op for op in reversed(code[:i]) if op in (".set reorder", ".set noreorder")), "") != ".set reorder":
        raise ValueError("track store in a fixed schedule")
    for j in uses[:-2]:
        lines[j] = reg.sub(lambda m: "$11" if m[0] == "$10" else "$10", lines[j])
    slots = [i + j for j in (0, 3, 6, 8, 10)]
    stores = [lines[j] for j in slots]
    for j, store in zip(slots, stores[1:] + stores[:1]):
        lines[j] = store
    return "".join(lines)


def schedule_ee_history_vectors(source: str) -> str:
    """Overlap scalar timing calculations with the independent history vectors."""
    import re

    lines = source.splitlines(keepends=True)
    code = [" ".join(line.split()) for line in lines]
    args = re.compile(
        r"move \$4,\$16\n#APP\nsqc2 vf2,96\(\$sp\)\n"
        r"sqc2 vf1,64\(\$sp\)\nlqc2 vf2,0\(\$sp\)\nlqc2 vf1,64\(\$sp\)\n"
        r"#NO_APP\nmove \$5,\$4"
    )
    timing = re.compile(
        r"#APP\nlqc2 vf2,80\(\$sp\)\n#NO_APP\nsubu \$2,\$18,\$2\n"
        r"#APP\nvsub\.xyz vf1,vf2,vf1\n#NO_APP\nmul\.s \$f1,\$f1,\$f21"
    )
    sites = []
    reorder = True
    for i, line in enumerate(code):
        if line in (".set noreorder", ".set reorder"):
            reorder = line == ".set reorder"
        if not reorder:
            continue
        if line.startswith("move $4,") and args.fullmatch("\n".join(code[i:i + 8])):
            sites.append(("args", i))
        if line == "#APP" and timing.fullmatch("\n".join(code[i:i + 8])):
            sites.append(("timing", i))
    if [tag for tag, _ in sites] != ["args", "timing"]:
        raise ValueError("unexpected history vector schedule")
    i, j = (offset for _, offset in sites)
    # The argument copy crosses only stack vector accesses. The integer
    # difference and scalar product use distinct register files from VU0.
    lines.insert(i + 3, lines.pop(i + 7))
    lines.insert(j, lines.pop(j + 3))
    lines.insert(j + 4, lines.pop(j + 7))
    return "".join(lines)


def schedule_ee_aim_scan(source: str) -> str:
    """Carry the cosine through the branch and initialize the iterator on fallthrough."""
    import re

    lines = source.splitlines(keepends=True)
    code = [" ".join(line.partition("#")[0].split()) for line in lines]
    setup = re.compile(
        r"lui \$2,%hi\((\w+)\)\nmov\.s \$f22,\$f0\nlw \$17,%lo\(\1\)\(\$2\)\n\n"
        r"\.set noreorder\n\.set nomacro\nbeq \$17,\$0,(\$L\d+)\n"
        r"addiu \$22,\$2,%lo\(\1\)\n\.set macro\n\.set reorder"
    )
    sites = [(i, match[2]) for i, op in enumerate(code) if op.startswith("lui ")
             and (match := setup.fullmatch("\n".join(code[i:i + 10])))]
    if len(sites) != 1:
        raise ValueError("expected a single aim list scan")
    i, label = sites[0]
    if code.count(label + ":") != 1:
        raise ValueError("missing end of aim scan")
    end = code.index(label + ":")
    # The empty-list path must neither consume the iterator nor reenter
    # the scan. Calls preserve s6. The epilogue restores it from the frame.
    tail = code[end:]
    if end <= i + 10 or [op for op in tail if re.search(r"\$22\b", op)] != ["ld $22,512($sp)"]:
        raise ValueError("iterator live after aim scan")
    for op in tail:
        if op.startswith("b") and op.split()[-1].split(",")[-1] + ":" not in tail:
            raise ValueError("branch leaves the aim scan tail")
        if op.startswith("j") and op not in ("jal vaCollLineFix_Metropolis", "j $31"):
            raise ValueError("unexpected transfer from the aim scan tail")
    original = lines[i:i + 10]
    lines[i:i + 10] = [original[k] for k in (0, 2, 3, 4, 5, 6, 1, 8, 9, 7)]

    # Only the score division consumes a freshly subtracted denominator.
    divs = [j for j, op in enumerate(code) if op.startswith(("div.s ", "sqrt.s "))]
    if [code[j] for j in divs] != ["div.s $f12,$f12,$f1", "div.s $f12,$f21,$f20", "div.s $f21,$f0,$f1"]:
        raise ValueError("expected angle, distance and score divisions")
    angle, distance, score = divs
    if (code[angle - 2:angle] != ["l.s $f12,1060($2)", ""] or code[distance - 1] != "move $4,$16"
            or code[score - 3:score] != ["sub.s $f0,$f0,$f22", "move $4,$17", "sub.s $f1,$f21,$f22"]
            or not angle < i < distance < score < end):
        raise ValueError("unexpected aim division inputs")
    for j in divs:
        if next((op for op in reversed(code[:j]) if op in (".set noreorder", ".set reorder")), "") != ".set reorder":
            raise ValueError("aim division in fixed schedule")
    lines.insert(score, "\tnop\n")
    return "".join(lines)


def forward_ee_shot_owner(source: str) -> str:
    """Forward the player index from the null check through the shot filters."""
    import re

    lines = source.splitlines(keepends=True)
    code = [" ".join(line.partition("#")[0].split()) for line in lines]
    first = [i for i, op in enumerate(code) if op == "lw $4,9540($8)"]
    if len(first) != 1:
        raise ValueError("expected one shot owner lookup")
    start = first[0]
    # A normal BEQ executes the load on both paths. Only forward it through
    # a read-only region, with no alternate entry or writes to a0 or t0.
    if not start or not re.fullmatch(r"beq \$5,\$0,\$L\d+", code[start - 1]):
        raise ValueError("owner load must be unconditional")
    reads = []
    label = re.compile(r"\$L\d+:")
    op_form = re.compile(r"(?:addu|move|slt|lbu|lw|lh) (\$\d+),[\d$(),-]+")
    branch = re.compile(r"(?:beq|beql|bnel) \$\d+,\$\d+,\$L\d+")
    for i in range(start + 1, len(lines)):
        op = code[i]
        if not op or op in (".set reorder", ".set noreorder", ".set macro", ".set nomacro"):
            continue
        if label.fullmatch(op) or branch.fullmatch(op):
            continue
        match = op_form.fullmatch(op)
        if not match or match[1] in ("$4", "$8"):
            break
        if op == "lw $6,9540($8)":
            reads.append(i)
            if len(reads) == 5:
                break
    if len(reads) != 5:
        raise ValueError("expected five redundant owner reads")
    end = reads[-1]
    outside = "\n".join(code[:start - 1] + code[end + 1:])
    for op in code[start:end]:
        if label.fullmatch(op) and re.search(re.escape(op[:-1]) + r"\b", outside):
            raise ValueError("external entry into the shot owner region")
    for i in reads:
        lines[i] = "\tmove\t$6,$4\n"
    return "".join(lines)


def schedule_ee_debris_stores(source: str) -> str:
    """Interleave point components with integer argument setup."""
    import re

    lines = source.splitlines(keepends=True)
    code = [" ".join(line.partition("#")[0].split()) for line in lines]
    saves = [i for i, op in enumerate(code) if op == "sd $16,176($sp)"]
    starts = [i for i, op in enumerate(code) if op == "sw $2,32($sp)"]
    if len(saves) != 1 or len(starts) != 1:
        raise ValueError("unexpected debris frame or argument layout")
    save, start = saves[0], starts[0]
    if save < 2 or code[save - 1] != "move $17,$4" or start <= save:
        raise ValueError("missing independent s1 setup")
    for pos in (save - 1, start):
        modes = [s for s in code[:pos] if s in (".set reorder", ".set noreorder")]
        if modes and modes[-1] != ".set reorder":
            raise ValueError("debris scheduling requires reorder mode")

    # All spills use disjoint slots and none read a3..t3 or f14.
    group = code[start:start + 19]
    if len(group) != 19 or group[11] != "mov.s $f14,$f13":
        raise ValueError("unexpected debris float arguments")
    for reg, index in enumerate((1, 3, 5, 7, 9), 7):
        if not re.fullmatch(r"li \$%d,\d{1,4}" % reg, group[index]):
            raise ValueError("unexpected debris immediate")
    for j, index in enumerate((8, 10, 12)):
        if group[index] != "s.s $f%d,%d($sp)" % (j + 1, 160 + 4 * j):
            raise ValueError("unexpected point slot")
    for i, reg, slot in ((2, 2, 0), (4, 2, 8), (6, 2, 16), (13, 13, 80),
                         (14, 15, 88), (15, 16, 96), (16, 12, 112),
                         (17, 3, 120), (18, 14, 128)):
        if group[i] != "sw $%d,%d($sp)" % (reg, slot):
            raise ValueError("unexpected debris spill")
    lines[save - 1], lines[save] = lines[save], lines[save - 1]
    order = (8, 1, 10, 3, 12, 5, 0, 7, 9, 13, 11, 14, 15, 16, 17, 18, 2, 4, 6)
    lines[start:start + len(order)] = [lines[start + i] for i in order]
    return "".join(lines)


def schedule_ee_caption_window(source: str) -> str:
    """Keep the conditional Y adjustment ahead of the fade branch."""
    import re

    lines = source.splitlines(keepends=True)
    code = [" ".join(line.partition("#")[0].split()) for line in lines]

    def unique(group):
        hits = [i for i, op in enumerate(code) if op == group[0]
                and code[i:i + len(group)] == group]
        if len(hits) != 1:
            raise ValueError("unexpected caption window setup")
        return hits[0]

    # BEQ always runs its delay slot. Neither Y nor the default alpha
    # participates in the branch. Preserve two slots after the height load.
    i = unique(["lw $4,D_00240484", "slt $3,$3,8", "lbu $5,173($9)",
                "li $20,128", "addu $2,$4,-54", "addu $10,$4,-100",
                ".set noreorder", ".set nomacro"])
    if not re.fullmatch(r"beq \$3,\$0,\$L\d+", code[i + 8]) or code[i + 9] != "movn $10,$2,$5":
        raise ValueError("unexpected caption fade branch")
    a = unique(["li $6,420", "li $5,200"])
    b = unique(["addu $6,$6,$7", "move $5,$21"])
    for pos in (i, a, b):
        modes = [s for s in code[:pos] if s in (".set reorder", ".set noreorder")]
        if modes and modes[-1] != ".set reorder":
            raise ValueError("unexpected caption delay slot")
    lines[i + 1:i + 10] = [lines[i + j] for j in (2, 1, 4, 5, 9, 6, 7, 8, 3)]
    for j in (a, b):
        lines[j], lines[j + 1] = lines[j + 1], lines[j]
    return "".join(lines)


def allocate_ee_pad_draw_cursors(source: str) -> str:
    """Use the retail callee-saved cursor and spill allocation for both pads."""
    import re

    lines = source.splitlines(keepends=True)
    code = [" ".join(line.partition("#")[0].split()) for line in lines]

    def unique(op):
        if code.count(op) != 1:
            raise ValueError("unexpected pad cursor instruction: " + op)
        return code.index(op)

    # Only the two matrix pointers and the outer-loop induction variable
    # use these private word slots. They are above the 704-byte local block.
    spills = {716: 724, 720: 716, 724: 720}
    slot = re.compile(r"(?<!\d)(71[6-9]|72[0-7])\(\$sp\)")
    uses = [op for op in code if slot.search(op)]
    if uses != ["sw $2,720($sp)", "sw $3,724($sp)", "sw $3,716($sp)",
                "lw $17,716($sp)", "lw $5,724($sp)", "lw $4,720($sp)", "lw $6,720($sp)"]:
        raise ValueError("unexpected pad draw spills")
    unique("subu $sp,$sp,944")
    for i, op in enumerate(code):
        if slot.search(op):
            lines[i] = slot.sub(lambda m: str(spills[int(m[1])]) + "($sp)", lines[i])

    # All three registers are defined before use on every outer iteration.
    # The inner call preserves them and no later code consumes them.
    start = unique("addu $19,$2,$sp")
    end = unique("ld $19,856($sp)")
    regs = re.compile(r"\$(19|20|21)\b")
    ops = [op for op in code[start:end] if regs.search(op)]
    if len(ops) != 9 or not re.fullmatch(r"la \$20,D_001D(?:BDE0|C470)", ops[1]):
        raise ValueError("unexpected pad draw UV table")
    if ops[2:] != ["addu $21,$2,$3", "l.s $f0,0($20)", "s.s $f1,0($21)",
                   "s.s $f0,0($19)", "addu $19,$19,16", "addu $21,$21,8", "addu $20,$20,8"]:
        raise ValueError("unexpected pad draw cursor lifetime")
    step = unique("addu $19,$19,16")
    if code[step - 2:step] != ["addu $16,$16,16", "addu $7,$7,16"]:
        raise ValueError("expected independent point increments")
    rotation = {"19": "$21", "20": "$19", "21": "$20"}
    for i in range(start, end):
        lines[i] = regs.sub(lambda m: rotation[m[1]], lines[i])
    lines[step - 1], lines[step] = lines[step], lines[step - 1]
    return "".join(lines)


def schedule_ee_volume_blend(source: str) -> str:
    """Interleave independent RGB products and floating-point volume results."""
    import re

    lines = source.splitlines(keepends=True)
    code = [" ".join(line.partition("#")[0].split()) for line in lines]
    starts = [i for i, op in enumerate(code) if op == "sra $3,$4,16"]
    if len(starts) != 1:
        raise ValueError("unexpected volume blend setup")
    start = starts[0]
    end = start + 36
    group = code[start:end]
    if group[2] != "sra $2,$4,8" or group[33:] != [
            "sb $4,D_002480E4", "sb $3,D_002480E6", "sb $2,D_002480E5"]:
        raise ValueError("unexpected volume channels")
    temps = re.compile(r"\$[23]\b")
    if any(temps.search(op) for op in code[end:]) or temps.search(group[1]):
        raise ValueError("volume channel temporary crosses blend")
    # Only ordinary ALU instructions and the three distinct byte stores may
    # move. The final multiply remains last, preserving the HI/LO result.
    accesses = []
    for i, op in enumerate(group):
        if i < 33 and not re.fullmatch(
                r"(?:sra|andi|subu|addu|mult|mul\.s|add\.s|sub\.s|li\.s) \$f?\d+,[\d$fe.x,a-f+-]+", op):
            raise ValueError("unexpected instruction in blend")
        regs = re.findall(r"\$f?\d+", op)
        accesses.append((regs[0], set(regs[1:])) if i < 33 else (None, set(regs)))
    if [i for i, op in enumerate(group) if op.startswith("mult ")] != [13, 14, 17, 18, 20, 21]:
        raise ValueError("unexpected volume products")
    order = list(range(8)) + [9, 8] + list(range(10, 18)) + [
        20, 19, 18, 21, 22, 23, 24, 32, 26, 34, 28, 25, 30, 29, 27, 31, 33, 35]
    for pos, i in enumerate(order):
        dest, reads = accesses[i]
        for j in order[pos + 1:]:
            if j < i:
                other, inputs = accesses[j]
                if dest in inputs or other in reads or (dest and dest == other):
                    raise ValueError("dependent volume operations")
    def swap(m):
        return "$3" if m[0] == "$2" else "$2"
    lines[start:end] = [temps.sub(swap, lines[start + i]) for i in order]
    return "".join(lines)


def schedule_ee_carousel_buffers(source: str) -> str:
    """Overlap frame pointer reads and schedule the two page outputs."""
    lines = source.splitlines(keepends=True)
    code = [" ".join(line.partition("#")[0].split()) for line in lines]

    def reorder(group, order):
        hits = [i for i, op in enumerate(code) if op == group[0]
                and code[i:i + len(group)] == group]
        if len(hits) != 1:
            raise ValueError("unexpected carousel buffer setup")
        i = hits[0]
        modes = [s for s in code[:i] if s in (".set reorder", ".set noreorder")]
        if modes and modes[-1] != ".set reorder":
            raise ValueError("carousel setup in a delay slot")
        lines[i:i + len(group)] = [lines[i + j] for j in order]

    # The earlier load reads a global independent of the two base offsets.
    reorder(["lw $5,12($3)", "addu $8,$8,1", "lw $6,16($3)",
             "li $2,-393216", "lw $7,D_00249158"], (4, 0, 1, 2, 3))
    reorder(["addiu $16,$3,%lo(D_2588C0)", "li $9,393216"], (1, 0))
    # Distinct stores to the second page and its neighbor. Neither uses v0.
    reorder(["addu $4,$5,$4", "addu $6,$6,$9", "sw $4,8($16)",
             "sw $6,4($16)", "li $2,8192"], (1, 0, 3, 4, 2))
    return "".join(lines)


def schedule_ee_widget_frame(source: str) -> str:
    """Put the rectangle pointer in the type-check slot and share the restore."""
    import re

    lines = source.splitlines(keepends=True)
    code = [" ".join(line.partition("#")[0].split()) for line in lines]

    def unique(op):
        if code.count(op) != 1:
            raise ValueError("unexpected widget instruction: " + op)
        return code.index(op)

    move = unique("move $19,$5")
    test = unique("xori $2,$2,0x2")
    if not 0 < move < test or code[move - 2] != "sd $19,40($sp)":
        raise ValueError("unexpected rectangle save")
    for op in code[move + 1:test]:
        if not op or op == "move $20,$4":
            continue
        if re.fullmatch(r"(?:sd|s\.s) \$f?\d+,\d+\(\$sp\)", op):
            continue
        if op not in ("lw $21,80($20)", "lw $2,0($21)"):
            raise ValueError("unexpected widget prologue")
    if code[test + 1:test + 5] != ["", "", ".set noreorder", ".set nomacro"]:
        raise ValueError("missing type comparison barrier")
    branch = test + 5
    jump = re.fullmatch(r"bne \$2,\$0,(\$L\d+)", code[branch])
    if not jump or sum(op.count(jump[1]) for op in code) != 2:
        raise ValueError("expected a single branch to the widget return")
    end = unique(jump[1] + ":")
    if end <= branch + 2 or not code[end - 1] == code[branch + 1] == "ld $16,16($sp)":
        raise ValueError("expected duplicated s0 restore")
    # Both paths can restore s0 at the return. On fallthrough the redundant
    # reload reads the just-saved s0 before any intervening modification.
    if not move < unique("sd $16,16($sp)") < test or code.count("sd $16,16($sp)") != 1:
        raise ValueError("expected saved s0")
    pos = unique("l.s $f23,12($19)") - 1
    if code[pos:pos + 6] != [
            "l.s $f20,8($19)", "l.s $f23,12($19)", "l.s $f24,44($20)",
            "sub.s $f20,$f20,$f21", "lw $16,8($2)", "sub.s $f23,$f23,$f22"]:
        raise ValueError("unexpected widget dimensions")
    lines[pos:pos + 6] = [lines[pos + j] for j in (1, 0, 5, 2, 3, 4)]
    lines[end - 1], lines[end] = lines[end], lines[end - 1]
    lines[branch + 1] = lines[move]
    del lines[move]
    return "".join(lines)


def allocate_ee_spark_loop(source: str) -> str:
    """Rotate four callee-saved locals within the spark loop only."""
    import re

    lines = source.splitlines(keepends=True)
    code = [" ".join(line.partition("#")[0].split()) for line in lines]
    if code.count("move $18,$16") != 1:
        raise ValueError("missing spark count")
    first = code.index("move $18,$16")
    last = next((i for i in range(first, len(code)) if code[i] == "addu $22,$20,16"), -1)
    if last <= first or code[last + 1:last + 4] != [
            "lui $2,%hi(D_00292FD8)", "mtc1 $0,$f21", "addiu $19,$2,%lo(D_00292FD8)"]:
        raise ValueError("unexpected smoke setup")
    # The next loop initializes its own s6 and s3. The only back edge
    # targets the call sequence after the three invariant initializers.
    regs = re.compile(r"\$(?:18|19|22|fp)\b")
    uses = [op for op in code[first:last] if regs.search(op)]
    if uses[:-1] != ["move $18,$16", "addu $fp,$sp,32", "li $19,72",
                     "mfc1 $22,$f1", "move $9,$22", "move $5,$fp",
                     "sb $19,3($4)", "addu $18,$18,-1"]:
        raise ValueError("unexpected spark locals")
    branch = re.fullmatch(r"bne \$18,\$0,(\$L\d+)", uses[-1])
    if not branch or code[first + 5] != branch[1] + ":" or code[last - 2] != uses[-1]:
        raise ValueError("unexpected spark loop branch")
    if not re.fullmatch(r"\$L\d+:", code[last - 1]):
        raise ValueError("missing smoke entry")
    for reg in ("18", "19", "22", "fp"):
        if not any(op.startswith("sd $" + reg + ",") for op in code[:first]):
            raise ValueError("missing spark register save")
        if not any(op.startswith("ld $" + reg + ",") for op in code[last:]):
            raise ValueError("missing spark register restore")
    mapping = {"$18": "$19", "$fp": "$22", "$19": "$fp", "$22": "$18"}
    for i in range(first, last):
        lines[i] = regs.sub(lambda m: mapping[m[0]], lines[i])
    lines[last], lines[last + 1] = lines[last + 1], lines[last]
    return "".join(lines)


def schedule_ee_side_probes(source: str) -> str:
    """Overlap the second endpoint load with the first endpoint store."""
    lines = source.splitlines(keepends=True)
    code = [" ".join(line.partition("#")[0].split()) for line in lines]
    sites = [i for i, op in enumerate(code) if op == "lqc2 vf2,0($16)"]
    if len(sites) != 2:
        raise ValueError("expected two side probes")
    for offset, first in reversed(list(zip((0, 16), sites))):
        # Keep both adds and all vf1 accesses ordered. The external end
        # pointer cannot name the local output vector. vf2 is free once
        # the first add has consumed it.
        load = "lqc2 vf1,%d($sp)" % offset
        add = "vadd.xyz vf1,vf1,vf2"
        f = "addu $4,$sp,%d" % (64 + offset)
        t = "addu $5,$sp,%d" % (32 + offset)
        args = ["move $6,$19", "move $7,$18"]
        pair = [f, t]
        if offset:
            args, pair = pair, args
        indices = [j for j in range(first, min(first + 32, len(lines))) if code[j]][:19]
        if [code[j] for j in indices] != [
                "lqc2 vf2,0($16)", load, add, pair[0], "sqc2 vf1,%d($sp)" % (64 + offset),
                pair[1], "lqc2 vf2,0($17)", load, add, args[0],
                "sqc2 vf1,%d($sp)" % (32 + offset), args[1], ".set noreorder",
                ".set nomacro", "jal vaCollLineFix_Metropolis", "move $8,$0",
                ".set macro", ".set reorder", ".set noreorder"]:
            raise ValueError("unexpected side probe arguments or call")
        # Let the assembler reserve the delay slot after the final store.
        order = (0, 1, 2, 3, 6, 5, 4, 9, 7, 11, 8, 15, 10, 14)
        lines[first:indices[17] + 1] = [lines[indices[j]] for j in order]
    return "".join(lines)


def schedule_ee_binding_formats(source: str) -> str:
    """Overlap pause menu format address setup with the column layout."""
    import re

    lines = source.splitlines(keepends=True)
    code = [" ".join(line.partition("#")[0].split()) for line in lines]

    def unique(op):
        if code.count(op) != 1:
            raise ValueError("unexpected controls format setup: " + op)
        return code.index(op)

    # The second LUI may fill the scratch call slot because s1 is
    # callee-saved and untouched from there until the high-half copy.
    i = unique("lui $18,%hi(D_00243EB0)") - 1
    j = unique("lui $17,%hi(D_00243EB8)")
    if code[i:i + 11] != [
            "sw $2,0($sp)", "lui $18,%hi(D_00243EB0)", "s.s $f0,D_001D8578",
            "move $22,$18", "s.s $f1,D_001D8574", ".set noreorder", ".set nomacro",
            "jal uiGetPlayerPauseMenuScratch_Metropolis", "addiu $18,$18,%lo(D_00243EB0)",
            ".set macro", ".set reorder"]:
        raise ValueError("unexpected scratch buffer call")
    if j <= i + 11 or any(not re.fullmatch(r"(?:li\.s|l\.s|li|sub\.s|move|sw) [^;:]+", op)
                          or re.search(r"\$17\b", op) for op in code[i + 11:j] if op):
        raise ValueError("s1 not free across layout initialization")
    if code[j:j + 11] != [
            "lui $17,%hi(D_00243EB8)", "sub.s $f0,$f0,$f5", "sw $6,16($sp)",
            "sw $3,20($sp)", "move $23,$17", "sw $6,12($sp)",
            "addiu $17,$17,%lo(D_00243EB8)", "sw $2,4($sp)",
            "lui $19,%hi(D_00243EC0)", "s.s $f1,28($sp)", "move $fp,$19"]:
        raise ValueError("unexpected controls column setup")
    # At the second layout both high halves are still live. Only cross
    # the independent width loads/stores, leaving their order intact.
    k = unique("addiu $18,$22,%lo(D_00243EB0)") - 4
    if k <= j + 10 or code[k:k + 7] != [
            "l.s $f0,100($sp)", "", "", "s.s $f1,52($sp)", "addiu $18,$22,%lo(D_00243EB0)",
            "s.s $f0,56($sp)", "addiu $17,$23,%lo(D_00243EB8)"]:
        raise ValueError("unexpected fitted widths")
    lines[k:k + 7] = [lines[k + n] for n in (4, 0, 1, 2, 6, 3, 5)]
    prefix = [lines[i + n] for n in (1, 0, 3, 2, 8, 4, 5, 6, 7)] + [lines[j]]
    suffix = [lines[j + n] for n in (4, 1, 2, 3, 6, 5, 8, 7, 10, 9)]
    lines[i:j + 11] = prefix + lines[i + 9:j] + suffix
    return "".join(lines)


def schedule_ee_vehicle_fields(source: str) -> str:
    """Reuse a1 for the operations pointer after copying the incoming moby."""
    lines = source.splitlines(keepends=True)
    code = [" ".join(line.partition("#")[0].split()) for line in lines]
    anchor = "lui $10,%hi(D_002463A0)"
    if code.count(anchor) != 1:
        raise ValueError("expected one vehicle operations pointer")
    i = code.index(anchor)
    if code[i - 2:i] != ["move $6,$5", "or $3,$3,$9"]:
        raise ValueError("vehicle source argument still live")
    # The old temporary t2 is redefined by the clock address. Between the
    # two halves of the operations address only the independent frame save,
    # callback offset and vehicle base calculations may appear.
    if code[i:i + 16] != [
            anchor, "li $9,40", "sd $31,8($sp)", "mult $9,$4,$9",
            "addu $16,$16,$2", "addiu $5,$10,%lo(D_002463A0)",
            "lui $2,%hi(D_003B9FC0)", "sh $4,764($16)",
            "addiu $2,$2,%lo(D_003B9FC0)", "sw $3,0($16)",
            "lui $10,%hi(D_001A5E50)", "sw $5,20($16)", "addu $9,$9,$2",
            "s.s $f12,788($16)", "addiu $10,$10,%lo(D_001A5E50)", "sw $6,720($16)"]:
        raise ValueError("unexpected vehicle field allocation")
    if code[i + 16:i + 22] != ["addu $5,$6,16", "addu $4,$16,32",
                              "lhu $2,178($6)", "sw $7,756($16)",
                              "sh $2,772($16)", "sw $8,760($16)"]:
        raise ValueError("unexpected vehicle id or flags")
    lines[i] = lines[i].replace("$10,", "$5,")
    lines[i + 5] = lines[i + 5].replace("$10,", "$5,")
    # The six stores name non-overlapping fields. Keep the source id
    # load before both the lifetime and flags stores.
    order = (2, 1, 0, 5, 3, 4, 6, 11, 13, 8, 7, 10, 9, 12, 15, 14)
    lines[i:i + 16] = [lines[i + j] for j in order]
    lines[i + 20], lines[i + 21] = lines[i + 21], lines[i + 20]
    return "".join(lines)


def schedule_ee_view_dividers(source: str) -> str:
    """Schedule the alternative left-edge immediate in the layout branch slot."""
    import re

    lines = source.splitlines(keepends=True)
    code = [" ".join(line.partition("#")[0].split()) for line in lines]
    stores = [i for i, op in enumerate(code) if op == "sw $6,%lo(D_002490D8)($5)"]
    if len(stores) != 1 or code[stores[0] + 1] != "sw $4,D_002490A0":
        raise ValueError("expected independent split-screen buffer stores")
    i = stores[0]
    lines[i], lines[i + 1] = lines[i + 1], lines[i]
    branches = [j for j, op in enumerate(code) if re.fullmatch(r"bne \$2,\$18,\$L\d+", op)]
    if len(branches) != 1:
        raise ValueError("expected one layout branch")
    j = branches[0]
    label = code[j].split(",")[-1]
    if sum(bool(re.search(re.escape(label) + r"\b", op)) for op in code) != 2:
        raise ValueError("multiple entries into divider setup")
    k = code.index(label + ":")
    # The taken arm needs 255 and the fallthrough arm needs 256.
    # Neither display-height load uses a2. The old slot assignment
    # can follow the load on the fallthrough path only.
    if k <= j + 6 or code[j + 1:j + 7] != [
            "li $6,256", ".set macro", ".set reorder", "", "lw $4,D_00240484", "li $7,512"]:
        raise ValueError("unexpected three-view divider setup")
    if code[k + 1:k + 6] != ["", "", "lw $5,D_00240484", "li $6,255", "dli $8,0x80000000"]:
        raise ValueError("unexpected four-view divider setup")
    immediate = lines[j + 1]
    lines[j + 1] = lines.pop(k + 4)
    lines.insert(j + 6, immediate)
    return "".join(lines)


def schedule_ee_id_cache(source: str) -> str:
    """Reuse the live slot base and resolve the adjacent absolute timestamp."""
    import re

    lines = source.splitlines(keepends=True)
    code = [" ".join(line.partition("#")[0].split()) for line in lines]
    if [op for op in code if re.search(r"\$(8|9|10|11)\b", op)] != [
            "addiu $8,$2,%lo(D_001A5E50)", "lw $3,8($8)", "la $11,D_001DBA28",
            "li $10,-1", "la $9,D_001DBA28+4", "lw $2,296($8)", "addu $2,$2,$11",
            "sw $10,0($2)", "addu $2,$4,$9", "lw $3,296($8)"]:
        raise ValueError("unexpected cache scan temporaries")
    if code.count("la $2,D_001DBA28") != 1 or source.count("D_001DBA28+4") != 2:
        raise ValueError("unexpected slot or timestamp references")
    i = code.index("la $2,D_001DBA28")
    if code[i + 1:i + 3] != ["addu $2,$4,$2", "lw $3,0($2)"] or i <= code.index("la $11,D_001DBA28"):
        raise ValueError("unexpected slot address calculation")
    # No calls or writes to t3 intervene between setup and the scan.
    if any(op.startswith(("jal", "bal")) for op in code):
        raise ValueError("expected a leaf routine")
    lines[i + 1] = lines[i + 1].replace("$4,$2", "$4,$11")
    del lines[i]
    rotated = {"8": "9", "9": "10", "10": "11", "11": "8"}
    text = re.sub(r"\$(8|9|10|11)\b", lambda m: "$" + rotated[m[1]], "".join(lines))
    return text.replace("D_001DBA28+4", "D_002472BC")


def schedule_ee_mine_velocity(source: str) -> str:
    """Interleave the height calculation with the horizontal vector setup."""
    lines = source.splitlines(keepends=True)
    code = [" ".join(line.partition("#")[0].split()) for line in lines]
    if code.count("jal vecLength_Metropolis") != 1:
        raise ValueError("expected one horizontal length call")
    call = code.index("jal vecLength_Metropolis")
    slots = [i for i in range(call + 2) if code[i]][-21:]
    if [code[i] for i in slots] != [
            "l.s $f0,8($19)", "lqc2 vf1,0($19)", "l.s $f1,8($sp)", "lqc2 vf2,0($sp)",
            "vsub.xyz vf1,vf1,vf2", "l.s $f2,D_001DB8BC", "sub.s $f0,$f1,$f0",
            "sqc2 vf1,16($sp)", "sw $0,24($sp)", "add.s $f20,$f0,$f0",
            "nop", "nop", "div.s $f20,$f20,$f2", "nop", "nop", "sqrt.s $f20,$f20",
            "addu $4,$sp,16", ".set noreorder", ".set nomacro",
            "jal vecLength_Metropolis", "move $16,$4"]:
        raise ValueError("unexpected mine velocity schedule")
    # The slot saved by counting the doubled numerator is used for
    # the call delay after moving both address operations earlier.
    order = (2, 3, 0, 1, 5, 4, 6, 7, 16, 8, 20, 9, 10, 12, 13, 14, 15, 17, 18, 19, 11)
    original = [lines[i] for i in slots]
    for i, j in zip(slots, order):
        lines[i] = original[j]
    return "".join(lines)


def schedule_ee_pickup_orbit(source: str) -> str:
    """Schedule independent loads, expand the absolute VU store and align case 3."""
    lines = source.splitlines(keepends=True)
    code = [" ".join(line.partition("#")[0].split()) for line in lines]

    def find(op):
        if code.count(op) != 1:
            raise ValueError("expected one pickup instruction: " + op)
        return code.index(op)

    i = find("lqc2 vf1,16($19)")
    if code[i + 1:i + 7] != ["lqc2 vf2,16($18)", "", "li.s $f13,3.14159274101257324219e0",
                             "", "vadd.xyz vf1,vf1,vf2", "sqc2 vf1,16($19)"]:
        raise ValueError("unexpected pickup origin calculation")
    lines[i + 3], lines[i + 5] = lines[i + 5], lines[i + 3]
    j = find("mul.s $f0,$f0,$f21")
    if code[j + 1:j + 4] != ["l.s $f13,0($21)", "l.s $f12,12($16)", "add.s $f0,$f0,$f20"]:
        raise ValueError("unexpected orbit phase loads")
    lines[j + 1], lines[j + 2] = lines[j + 2], lines[j + 1]
    k = find("jal weaponPickup1af3UpdateAttachedToPlayer_Metropolis")
    if code[k - 4] != ".p2align 2" or not code[k - 3].startswith("$L") or code[k - 2:k] != [
            ".set noreorder", ".set nomacro"] or ".word " + code[k - 3][:-1] not in code:
        raise ValueError("unexpected attachment jump table entry")
    lines[k - 4] = "\t.p2align 3\n"
    # GNU ee-as needs the address macro expanded for an absolute SQC2.
    # Preserve the store before the call, leaving its delay slot empty.
    p = find("sqc2 vf1,D_002497C0")
    if code[p - 3:p] != ["lqc2 vf1,192($18)", "lqc2 vf2,224($18)", "vadd.xyz vf1,vf1,vf2"] or (
            code[p + 1:p + 5] != ["", "jal vecNormalizeToLength_Metropolis",
                                  "la $4,D_00249800", "la $5,D_002497C0"]):
        raise ValueError("unexpected pickup diagonal store")
    lines[p] = ("\t.set noat\n\tlui $1,%hi(D_002497C0)\n"
                "\tsqc2 vf1,%lo(D_002497C0)($1)\n\t.set at\n")
    lines[p + 2] = "\t.set noreorder\n" + lines[p + 2] + "\tnop\n\t.set reorder\n"
    return "".join(lines)


def fold_ee_event_mask(source: str) -> str:
    """SLLV uses the low five bits, so its explicit count mask is redundant."""
    import re

    lines = source.splitlines(keepends=True)
    code = [" ".join(line.partition("#")[0].split()) for line in lines]
    masks = [i for i, op in enumerate(code) if op.startswith("andi ")]
    if len(masks) != 1:
        raise ValueError("expected one event bit mask")
    i = masks[0]
    if code[i:i + 5] == ["andi $6,$7,0x1f", "li $4,1", "sll $4,$4,$6",
                          "addu $2,$2,$5", "addu $3,$3,$2"]:
        shift, temp, event = i + 2, "$6", "$7"
    elif code[i:i + 5] == ["andi $2,$8,0x1f", "addu $4,$4,240", "li $5,1",
                            "sll $5,$5,$2", "addu $3,$3,$6"]:
        shift, temp, event = i + 3, "$2", "$8"
    else:
        raise ValueError("unexpected event shift dependencies")

    # The read path never uses the temporary again. The write path
    # replaces it with the current word before merging in the new bit.
    uses = [op for op in code[shift + 1:] if re.search(re.escape(temp) + r"\b", op)]
    if uses != ([] if temp == "$6" else ["lw $2,0($3)", "or $2,$2,$5", "sw $2,0($3)"]):
        raise ValueError("live event mask temporary")
    lines[shift] = lines[shift].replace(temp, event)
    del lines[i]
    return "".join(lines)


def schedule_ee_event_notification(source: str) -> str:
    """Compute both event addresses before the loads and fill the load delays."""
    lines = source.splitlines(keepends=True)
    ops = [" ".join(line.partition("#")[0].split()) for line in lines]
    if ops.count("lw $2,D_001DA9C0") != 1:
        raise ValueError("expected one notification clock load")
    i = ops.index("lw $2,D_001DA9C0")
    if ops[i - 6:i + 4] != [
            "addu $2,$2,$4", "sll $3,$5,3", "lw $7,0($2)", "addu $3,$3,$4", "lw $6,0($3)",
            "move $4,$9", "lw $2,D_001DA9C0", "sw $7,40($8)", "sw $6,36($8)", "sw $2,64($8)"]:
        raise ValueError("unexpected notification field dependencies")
    # v0 can hold the clock after the value load. a0 can hold the
    # player once both table addresses have been formed.
    lines[i - 4:i + 1] = [lines[i + j] for j in (-3, -4, 0, -1, -2)]
    return "".join(lines)


def schedule_ee_burst_cursors(source: str) -> str:
    """Share a float cursor for offset and size. Index colors from the burst base."""
    import re

    lines = source.splitlines(keepends=True)
    code = [" ".join(line.partition("#")[0].split()) for line in lines]
    regs = re.compile(r"\$(19|20|21)\b")
    uses = [j for j, op in enumerate(code) if regs.search(op)]
    if [code[j] for j in uses] != [
            "sd $19,120($sp)", "sd $20,128($sp)", "sd $21,136($sp)",
            "move $21,$16", "addu $20,$16,208", "addu $19,$21,80",
            "addu $2,$21,$16", "l.s $f0,64($19)", "l.s $f1,0($20)",
            "addu $18,$21,16", "lw $4,0($19)", "addu $19,$19,4", "addu $20,$20,4",
            "ld $19,120($sp)", "ld $20,128($sp)", "ld $21,136($sp)"]:
        raise ValueError("unexpected burst induction variables")
    # Base+80+4*i addresses color. Offset is 64 bytes past color
    # and 64 bytes before size. All advance by the same word stride.
    i = uses[10]
    if (code[uses[3] - 1] != "jal vecDistance_Metropolis"
            or code[uses[6] - 1] != code[i + 45].split(",")[-1] + ":"
            or code[i + 37] != "jal renderDrawEffectQuad_Metropolis"
            or code[i + 42] != "slt $2,$17,16"):
        raise ValueError("unexpected burst loop bounds")
    if code[i:i + 10] != [
            "lw $4,0($19)", "lh $3,0($2)", "mul.s $f0,$f0,$f1", "mul.s $f5,$f5,$f2",
            "l.s $f4,80($sp)", "mtc1 $3,$f1", "cvt.s.w $f1,$f1", "l.s $f3,84($sp)",
            "cvt.w.s $f2,$f0", "mfc1 $6,$f2"]:
        raise ValueError("unexpected burst alpha conversion")
    if code[i + 10:i + 30] != [
            "sd $5,8($sp)", "li $2,16711680", "move $8,$0", "mul.s $f1,$f5,$f1",
            "ori $2,$2,0xffff", "sra $3,$6,1", "and $4,$4,$2", "mtc1 $3,$f0",
            "cvt.s.w $f0,$f0", "move $7,$6", "cvt.w.s $f2,$f1", "mfc1 $2,$f2",
            "move $9,$0", "move $11,$10", "addu $17,$17,1", "sub.s $f3,$f3,$f0",
            "addu $19,$19,4", "sll $2,$2,24", "sub.s $f4,$f4,$f0", "or $4,$2,$4"]:
        raise ValueError("unexpected burst packet arguments")
    rename = {"19": "21", "20": "19", "21": "20"}
    for j in uses[3:-3]:
        lines[j] = regs.sub(lambda m: "$" + rename[m[1]], lines[j])
    lines[uses[4]] = lines[uses[4]].replace("$16,", "$20,")
    lines[uses[5]] = "\tmove\t$21,$0\n"
    lines[uses[7]] = lines[uses[7]].replace("64($21)", "-64($19)")
    # Keep the color address in v1 during the alpha conversion. a0 is
    # free until the color load. Advance the color offset in the call slot.
    lines[i] = lines[i].replace("0($21)", "80($3)")
    for j in (i + 1, i + 5):
        lines[j] = lines[j].replace("$3", "$4")
    lines[i + 26], lines[i + 38] = lines[i + 38], lines[i + 26]
    lines[i + 24], lines[i + 25] = lines[i + 25], lines[i + 24]
    lines.insert(i + 29, lines.pop(i + 26))
    lines.insert(i + 21, lines.pop(i + 12))
    lines[i + 10], lines[i + 11] = lines[i + 11], lines[i + 10]
    lines.insert(i + 9, lines.pop(i))
    lines.insert(i, "\taddu\t$3,$20,$21\n")
    return "".join(lines)


def schedule_ee_camera_constants(source: str) -> str:
    """Load the follow and latch constants early in the straight-line reset."""
    import re

    lines = source.splitlines(keepends=True)
    ops = [" ".join(line.split()) for line in lines]
    i = ops.index("addu $20,$4,96") + 1
    block = lines[i:i + 118]
    if (ops[i + 13] != "lw $2,32($sp)" or ops[i + 87] != "lw $3,112($21)"
            or ops[i + 29:i + 38] != [
                "s.s $f0,252($20)", "s.s $f2,256($20)", "s.s $f1,260($20)",
                "s.s $f2,264($20)", "s.s $f4,216($20)", "sh $0,230($20)",
                "sw $0,212($20)", "sh $0,250($20)", "sw $0,220($20)"]
            or ops[i + 49:i + 51] != ["s.s $f3,88($17)", "s.s $f1,84($17)"]
            or ops[i + 74:i + 78] != [
                "s.s $f4,28($19)", "s.s $f1,32($19)", "s.s $f0,52($19)", "s.s $f0,56($19)"]):
        raise ValueError("unexpected camera reset layout")

    def stores(seq):
        live, result = {}, {}
        for line in seq:
            parts = line.split()
            op = parts[0]
            if op in ("li.s", "l.s", "s.s"):
                reg, arg = parts[1].split(",")
                if op == "s.s":
                    if arg in result:
                        raise ValueError("duplicate camera field")
                    result[arg] = live[reg]
                else:
                    live[reg] = (op, arg)
            elif op not in ("addu", "sb", "sh", "sw", "lq", "sq", "lw", "la", "lhu", "#nop"):
                raise ValueError("unexpected camera initialization instruction")
        return result

    original = stores(block)
    for reg, uses in enumerate(((28, 31, 63, 75), (26, 29), (61, 76, 77),
                                (46, 68, 86, 115), (5, 47, 49, 69, 96), (), (3, 33, 74))):
        for j in uses:
            block[j] = re.sub(r"\$f\d+", "$f" + str(reg), block[j])
    slots = (8, 46, 61, 63, 69, 71, 86, 88)
    if any(not block[j].strip().startswith("li.s") for j in slots):
        raise ValueError("expected camera constants")
    # Load damping before the range factor. Delay the latter until
    # after the per-camera angle address calculation.
    block[8], block[46], block[61], block[63], block[69], block[71], block[86], block[88] = (
        block[46], block[61], block[63], block[69], block[86], block[88], block[71], block[8])
    block[74:78] = [block[77], block[76], block[74], block[75]]
    block[49], block[50] = block[50], block[49]
    block.insert(37, block.pop(33))
    block.insert(32, block.pop(30))
    block.insert(13, block.pop(88))
    if stores(block) != original:
        raise ValueError("camera constant lifetime conflict")
    lines[i:i + len(block)] = block
    return "".join(lines)


def schedule_ee_deferred_index(source: str) -> str:
    """Recompute the first map offset in the bounds branch delay slot.
    Preserve the second offset for the key lookup and pass the map in a0.
    """
    lines = source.splitlines(keepends=True)
    ops = [" ".join(line.partition("#")[0].split()) for line in lines]
    start = "jal uiEnsureGroupPoolInitialized_Metropolis"
    if ops.count(start) != 1:
        raise ValueError("expected one pool lookup")
    i = ops.index(start) + 5
    block = lines[i:i + 77]
    real = [op for op in ops[i:i + 77] if op and not op.startswith(".")]
    if real != [
            "move $5,$2", "sll $7,$17,3", "addu $2,$5,$7", "la $3,D_00249A5A",
            "lw $4,464($2)", "move $8,$3", "addu $6,$5,452", "xor $3,$4,$3",
            "bne $4,$0,$L17", "sltu $2,$3,1", "li $2,1", "$L17:", "andi $2,$2,0x00ff",
            "bne $2,$0,$L20", "move $16,$0", "slt $2,$17,1024", "beq $2,$0,$L20",
            "addu $2,$6,$7", "lw $16,12($2)", "$L20:", "beq $16,$0,$L30", "move $2,$0",
            "lw $2,0($16)", "bnel $2,$0,$L21", "move $2,$0", "sll $7,$17,3",
            "addu $4,$5,452", "addu $5,$5,$7", "lw $3,464($5)", "xor $2,$3,$8",
            "bne $3,$0,$L22", "sltu $2,$2,1", "li $2,1", "$L22:", "move $6,$4"]:
        raise ValueError("unexpected deferred map accesses")
    if [ops[i + j] for j in (1, 6, 33, 37, 57, 60, 76)] != [
            real[j] for j in (1, 6, 17, 18, 25, 28, 34)]:
        raise ValueError("unexpected deferred branch slots")
    shift = block[1].replace("$7", "$2")
    block[1:7] = [block[3], shift, block[5], block[2].replace("$7", "$2"), block[6], block[4]]
    block.pop(76)
    block[57:61] = [shift, block[5], "\tmove\t$7,$2\n", "\tmove\t$4,$6\n",
                    block[4], block[60].replace("($5)", "($2)")]
    block.insert(37, block[33].replace("$7", "$2"))
    block[33] = shift
    lines[i:i + 77] = block
    return "".join(lines)


def schedule_ee_family_slot(source: str) -> str:
    """Split the slot address live range across the record initialization."""
    import re

    lines = source.splitlines(keepends=True)
    code = [" ".join(line.partition("#")[0].split()) for line in lines]
    i = code.index("lui $2,%hi(D_00337360)")
    if code[i:i + 37] != [
            "lui $2,%hi(D_00337360)", "mult $17,$17,$3", "addiu $2,$2,%lo(D_00337360)",
            "lui $3,%hi(D_001A5F78)", "la $7,D_002463D0", "lw $11,%lo(D_001A5F78)($3)",
            "li $6,1", "lui $4,%hi(D_003380B0)", "sll $9,$19,4", "addu $3,$17,$2",
            "addu $5,$2,$17", "sw $7,20($3)", "addiu $4,$4,%lo(D_003380B0)",
            "sb $20,48($3)", "move $7,$5", "sw $16,28($5)", "addu $8,$4,$9",
            "sb $6,49($3)", "move $4,$8", "sw $11,32($7)", "move $9,$5", "lw $7,4($8)",
            "move $10,$5", "sw $21,0($3)", "move $8,$5", "move $6,$8", "lw $5,8($4)",
            "move $2,$6", "sw $7,40($9)", "sw $5,44($10)", "sw $22,60($8)", "sw $11,64($6)",
            "sw $0,56($2)", ".set noreorder", ".set nomacro",
            "jal family2ObjectNoopMaintenance_Metropolis", "sw $3,144($16)"]:
        raise ValueError("unexpected family slot initialization")

    def allocate(index, *regs):
        names = iter(regs)
        return re.sub(r"\$\d+", lambda _: "$" + str(next(names)), lines[i + index])

    # v1 retains the scaled index after a0 becomes the ops address.
    # a3 and a2 alias this same record. The timer is a separate global
    # and both timestamp stores use a single read.
    block = [
        lines[i], allocate(1, 4, 17, 3), lines[i + 2], allocate(4, 8), allocate(3, 10),
        allocate(7, 5), lines[i + 8], allocate(12, 5, 5), "\tmove\t$3,$4\n",
        allocate(9, 4, 4, 2), allocate(9, 7, 3, 2), allocate(11, 8, 4),
        allocate(10, 6, 2, 3), allocate(13, 20, 7), allocate(6, 4), allocate(15, 16, 6),
        allocate(14, 8, 6), allocate(16, 6, 5, 9), allocate(5, 12, 10), allocate(18, 5, 6),
        allocate(17, 4, 7), allocate(20, 10, 8), allocate(19, 12, 8), allocate(22, 11, 10),
        allocate(21, 8, 6), allocate(24, 9, 10), allocate(23, 21, 7), allocate(25, 6, 9),
        lines[i + 27], allocate(26, 4, 5), allocate(28, 8, 10), allocate(29, 4, 11),
        allocate(30, 22, 9), allocate(31, 12, 6), *lines[i + 32:i + 36], allocate(36, 7, 16)]
    lines[i:i + 37] = block
    return "".join(lines)


def schedule_ee_gui_arena(source: str) -> str:
    """Keep the widget pointer live until fixup and defer radar setup until HUD binding."""
    import re

    lines = source.splitlines(keepends=True)
    code = [" ".join(line.partition("#")[0].split()) for line in lines]
    ops = [j for j, op in enumerate(code) if op and op[0].islower() and not op.endswith(":")]
    text = [code[j] for j in ops]

    def slots(call, left, expected, order):
        i = text.index("jal " + call + "_Metropolis") - left
        if text[i:i + len(order)] != expected or sorted(order) != list(range(len(expected))):
            raise ValueError("unexpected GUI call layout " + call)
        group = ops[i:i + len(order)]
        lines_in = [lines[j] for j in group]
        for j, k in zip(group, order):
            lines[j] = lines_in[k]

    # Interchange s4/s5, including the stack save order but retaining
    # their ABI spill locations. The restores need no adjustment.
    pair = re.compile(r"\$(20|21)\b")
    uses = [j for j in ops if pair.search(code[j])]
    if [code[j] for j in uses] != [
            "sd $20,48($sp)", "lui $20,%hi(D_001F0B80)", "sd $21,56($sp)",
            "move $21,$18", "addiu $3,$20,%lo(D_001F0B80)", "addiu $17,$20,%lo(D_001F0B80)",
            "move $4,$21", "addiu $16,$20,%lo(D_001F0B80)", "ld $20,48($sp)", "ld $21,56($sp)"]:
        raise ValueError("unexpected GUI directory registers")
    lines[uses[0]], lines[uses[2]] = lines[uses[2]], lines[uses[0]]
    for j in uses[1:2] + uses[3:-2]:
        lines[j] = pair.sub(lambda m: "$" + str(41 - int(m[1])), lines[j])
    pair = re.compile(r"\$(16|17)\b")
    uses = [j for j in ops if uses[4] < j and j < code.index("move $16,$2") and pair.search(code[j])]
    radar = uses[uses.index(code.index("li $16,10")):]
    if [code[j] for j in radar] != [
            "li $16,10", "addiu $17,$20,%lo(D_001F0B80)", "addu $18,$17,27108",
            "div $0,$3,$16", "lw $7,18772($17)", "div $0,$3,$16", "addu $3,$17,$2"]:
        raise ValueError("unexpected radar directory lifetime")
    for j in radar:
        lines[j] = pair.sub(lambda m: "$" + str(33 - int(m[1])), lines[j])
    slots("guiInitLinearFreeListArena", 1, [
        "li $5,16", "jal guiInitLinearFreeListArena_Metropolis", "addu $6,$19,4"], [2, 1, 0])
    slots("assetPumpTransfersUntilIdle", 1, [
        "li $4,1", "jal assetPumpTransfersUntilIdle_Metropolis", "li $16,10",
        "addiu $17,$20,%lo(D_001F0B80)", "move $4,$21", "jal guiFixupWidgetAnimResources_Metropolis",
        "addu $18,$17,27108", "li $4,65536", "li $6,65536", "ori $4,$4,0xfca8",
        "ori $6,$6,0xfc90", "addu $4,$19,$4", "addu $6,$19,$6",
        "jal guiMemoryMapBindHudResources_Metropolis", "move $5,$19", "lw $3,D_0024145C"],
        [1, 0, 5, 4, 2, 7, 8, 9, 10, 11, 12, 14, 13, 3, 6, 15])
    i = text.index("jal uiGetRadarImageProvider_Metropolis", text.index("jal guiMemoryMapBindHudResources_Metropolis"))
    calls = [j for j in range(i, len(text)) if text[j] == "jal uiSetRadarImageProviderSource_Metropolis"]
    if len(calls) != 6 or text[calls[4]-3:calls[4]+2] != [
            "li $4,1", "move $4,$2", "move $5,$0", "jal uiSetRadarImageProviderSource_Metropolis", "move $6,$0"]:
        raise ValueError("unexpected radar provider calls")
    x, y, _, z = ops[calls[4]-2:calls[4]+2]
    lines[x], lines[y], lines[z] = lines[y], lines[z], lines[x]
    # Keep the moved calls and their delay instructions together.
    start, stop = ops[text.index("jal assetPumpTransfersUntilIdle_Metropolis") - 1], ops[text.index("lw $3,D_0024145C")]
    for j in range(start, stop):
        if code[j].startswith(".set "):
            lines[j] = ""
        elif code[j] and j not in ops:
            raise ValueError("unexpected HUD call directive")
    lines[start] = "\t.set\tnoreorder\n" + lines[start]
    lines[stop] = "\t.set\treorder\n" + lines[stop]
    return "".join(lines)


def schedule_ee_path_search(source: str) -> str:
    """Place the indexed child return next to the state test."""
    import re

    lines = source.splitlines(keepends=True)
    ops = [" ".join(line.partition("#")[0].split()) for line in lines]
    swap = re.compile(r"\$(9|10)\b")
    if [op for op in ops if swap.search(op)] != [
            "move $10,$0", "move $9,$2", "movz $10,$6,$10", "addiu $2,$9,%lo(D_0028EAA0)",
            "li $9,-1", "beq $2,$9,$L17", "movz $2,$10,$3"]:
        raise ValueError("unexpected path fallback lifetime")
    for j, op in enumerate(ops):
        if swap.search(op):
            lines[j] = swap.sub(lambda m: "$" + str(19 - int(m[1])), lines[j])

    def check(i, end, expected):
        if [op for op in ops[i:end] if op and not op.startswith(".")] != expected:
            raise ValueError("unexpected child lookup block")

    i = ops.index("lw $8,0($11)")
    check(i, i + 23, [
        "lw $8,0($11)", "beq $8,$2,$L7", "move $10,$0", "lui $2,%hi(D_0028EAA0)",
        "sll $3,$8,2", "move $9,$2", "addiu $2,$2,%lo(D_0028EAA0)", "addu $3,$3,$2",
        "b $L4", "lw $7,0($3)", "$L5:"])
    if ops[i + 21] != ".p2align 2" or ops[i + 17] != "lw $7,0($3)":
        raise ValueError("unexpected path alignment")
    # Copy the group and directory high word after the initial lookup.
    for j in (i, i + 4, i + 10):
        lines[j] = lines[j].replace("$8", "$6")
    lines[i + 12] = lines[i + 12].replace("$2,", "$4,", 1)
    lines[i + 13] = lines[i + 13].replace(",$2", ",$4")
    lines[i + 21] = "\t.p2align 3\n"
    j, k = ops.index("$L25:"), ops.index("$L9:")
    check(j, k, ["$L25:", "j $31", "move $2,$4"])
    b = ops.index("bnel $3,$5,$L28")
    check(b, b + 18, [
        "bnel $3,$5,$L28", "addu $7,$7,1", "lbu $2,32($4)", "addu $2,$2,-37",
        "sltu $2,$2,2", "bne $2,$0,$L25", "$L17:", "addu $7,$7,1", "$L28:",
        "slt $2,$7,8", "bne $2,$0,$L18", "addu $6,$6,4"])
    if (ops[b + 9] != "bne $2,$0,$L25" or ops[b + 13] != "slt $2,$7,8"
            or sum(op.endswith(",$L25") for op in ops) != 1):
        raise ValueError("unexpected path return edges")
    # Count matching types in the same slot as mismatches. An invalid
    # state branches directly to the loop test with the bound evaluated.
    lines[b] = lines[b].replace("bnel", "bne")
    lines[b + 9:b + 10] = [
        "\t.set\tnoreorder\n", "\tbeq\t$2,$0,$LpathTest\n", lines[b + 13],
        "\t.set\treorder\n", *lines[j:k]]
    lines.insert(b + 14 + 3 + (k - j), "$LpathTest:\n")
    del lines[j:k]
    lines[i + 11:i + 18] = [
        lines[i + 12], lines[i + 13], lines[i + 17], "\tmove\t$8,$6\n",
        *lines[i + 14:i + 17], lines[i + 11]]
    return "".join(lines)


def schedule_ee_ring_history(source: str) -> str:
    """Retain the history base in s0 until the timer traversal begins."""
    import re

    lines = source.splitlines(keepends=True)
    code = [" ".join(line.partition("#")[0].split()) for line in lines]
    base = "lui $2,%hi(D_00395F80)"
    if code.count(base) != 2:
        raise ValueError("expected two ring sweeps")
    i = code.index(base) + 1
    end = code.index(base, i)
    if code[i:i + 17] != [
            "sd $18,192($sp)", "move $14,$2", "sd $21,216($sp)", "la $18,D_002499D0",
            "sd $16,176($sp)", "move $21,$4", "sd $17,184($sp)", "addiu $15,$2,%lo(D_00395F80)",
            "sd $19,200($sp)", "move $12,$18", "sd $20,208($sp)", "li $13,160",
            "sd $31,224($sp)", "move $5,$0", "s.s $f20,240($sp)", "la $11,D_002499E0", "li $10,160"]:
        raise ValueError("unexpected ring prologue")
    j = code.index("mult $3,$5,$10")
    if [op for op in code[j:end] if op and not op.startswith(".")][:22] != [
            "mult $3,$5,$10", "li.s $f0,3.99999991059303283691e-2",
            "addiu $4,$14,%lo(D_00395F80)", "addu $5,$sp,32", "li $7,8", "mov.s $f1,$f0",
            "addu $6,$2,$15", "addu $3,$3,$4", "lq $2,0($sp)", "sq $2,0($6)",
            "addu $2,$3,16", "s.s $f0,12($6)", "$L45:", "lqc2 vf1,0($5)",
            "lqc2 vf2,-16($2)", "vadd.xyz vf2,vf2,vf1", "addu $5,$5,16", "sqc2 vf2,0($2)",
            "addu $7,$7,-1", "s.s $f1,12($2)", "bgez $7,$L45", "addu $2,$2,16"]:
        raise ValueError("unexpected ring reconstruction")
    if ("move $16,$18" not in code[end:end + 5]
            or any("$16" in op or op.startswith("jal") for op in code[i + 5:end])
            or code[j + 12] != "addu $2,$3,16" or code[j + 18] != "lqc2 vf2,-16($2)"):
        raise ValueError("unexpected ring base lifetime")
    # Reallocate temporaries through the first sweep only.
    names = {7: 8, 8: 9, 9: 10, 10: 11, 11: 12, 12: 14, 14: 16}
    for k in range(i, end):
        lines[k] = re.sub(r"\$(7|8|9|10|11|12|14)\b", lambda m: "$" + str(names[int(m[1])]), lines[k])
    lines[i:i + 14] = [lines[i + n] for n in (4, 7, 0, 1, 2, 3, 6, 5, 8, 9, 10, 13, 12, 11)]
    # Advance the ring pointer in v1, leaving v0 free for the head
    # quadword. Copy the head pointer for the independent width store.
    for k in range(j + 3, j + 31):
        lines[k] = lines[k].replace("$5", "$7")
        if k >= j + 12:
            lines[k] = lines[k].replace("$2", "$3")
    lines[j + 13] = lines[j + 13].replace("($6)", "($5)")
    lines[j + 17], lines[j + 18] = lines[j + 18], lines[j + 17]
    lines[j + 9:j + 13] = ["\tmove\t$5,$6\n", lines[j + 12], *lines[j + 9:j + 12]]
    # Use v0 for opacity until the conversion, then reuse it for the
    # class comparison while loading both color options.
    c = code.index("lh $3,0($19)")
    if code[c:c + 14] != [
            "lh $3,0($19)", "l.s $f1,D_00249A14", "li $5,23", "mtc1 $3,$f0", "cvt.s.w $f0,$f0",
            "lh $2,170($21)", "lw $3,D_001DC1BC", "li $6,14", "lw $9,D_001DC1B8",
            "xori $2,$2,0x1192", "mul.s $f0,$f0,$f1", "li.s $f13,4.00000000000000000000e0",
            "movz $9,$3,$2", "li $7,10"]:
        raise ValueError("unexpected ring draw arguments")
    c += 1
    for k in (c, c + 3):
        lines[k] = lines[k].replace("$3", "$2")
    lines[c + 5:c + 14] = [lines[c + n] for n in (6, 5, 7, 8, 13, 10, 9, 12, 11)]
    return "".join(lines)


def schedule_ee_scripted_camera(source: str) -> str:
    """Keep the player index in s5 and the path in s4. Split the old
    target address into a field base and a copy of the scaled index.
    """
    import re

    lines = source.splitlines(keepends=True)
    code = [" ".join(line.partition("#")[0].split()) for line in lines]
    i = code.index("sd $20,112($sp)")
    j = code.index("mult $3,$20,$fp")
    k = code.index("sw $0,72($21)")
    if code[i:i + 13] != [
            "sd $20,112($sp)", "move $16,$5", "sd $17,88($sp)", "move $20,$4",
            "sd $18,96($sp)", "move $17,$6", "sd $22,128($sp)", "move $18,$9",
            "move $22,$7", "sd $19,104($sp)", "li $5,5", "sd $21,120($sp)", "sd $23,136($sp)"]:
        raise ValueError("unexpected camera argument saves")
    if code[j:j + 27] != [
            "mult $3,$20,$fp", "move $19,$2", "lui $2,%hi(D_0024A040)", "lh $4,132($19)",
            "addiu $23,$2,%lo(D_0024A040)", "lw $5,D_00247ED0", "sll $4,$4,5",
            "lq $6,0($17)", "addu $9,$23,$3", "lq $8,0($16)", "addu $3,$3,$23",
            "lq $2,16($9)", "lq $7,0($3)", "addu $4,$4,$5", "lw $16,28($4)",
            "xori $5,$22,0x4", "sltu $5,$5,1", "move $4,$19", "sq $6,16($sp)", "", "",
            "sq $2,48($sp)", "sq $8,0($sp)", ".set noreorder", ".set nomacro",
            "jal cameraActivateContext_Metropolis", "sq $7,32($sp)"]:
        raise ValueError("unexpected view snapshot")
    if code[k:k + 13] != [
            "sw $0,72($21)", "mult $7,$20,$fp", "s.s $f0,68($21)", "addu $3,$23,400",
            "addu $4,$17,252", "addu $5,$sp,32", "lq $2,32($sp)", "addu $7,$7,$3",
            "sq $2,48($19)", "move $6,$7", "lq $2,48($sp)", "sq $2,64($19)", "lq $3,0($7)"]:
        raise ValueError("unexpected spherical arguments")
    end = code.index("ld $17,88($sp)")
    names = re.compile(r"\$(20|21)\b")
    if [op for op in code[i:end] if names.search(op)] != [
            "sd $20,112($sp)", "move $20,$4", "sd $21,120($sp)", "mult $3,$20,$fp",
            "mult $2,$20,$fp", "addu $21,$17,224", "sw $18,64($21)", "sw $0,72($21)",
            "mult $7,$20,$fp", "s.s $f0,68($21)", "sw $2,4($21)"]:
        raise ValueError("unexpected saved camera registers")
    for n in range(i, end):
        if not code[n].startswith("sd "):
            lines[n] = names.sub(lambda m: "$" + str(41 - int(m[1])), lines[n])
    lines[i:i + 13] = [lines[i + n] for n in (11, 1, 3, 2, 4, 5, 6, 7, 8, 9, 0, 12, 10)]
    # a1 still holds the selected view. Derive its origin before
    # overwriting a1 with the address of the stack copy.
    if [op for op in code[j + 27:k] if "$5" in op] != ["addu $5,$2,$23", "sq $3,0($5)"]:
        raise ValueError("lost live view pointer")
    lines[k + 9] = lines[k + 9].replace("$7", "$5")
    lines[k:k + 10] = [lines[k + n] for n in (1, 0, 3, 2, 9, 4, 5, 6, 7)] + [
        "\taddu\t$6,$6,400\n", lines[k + 8]]

    def allocate(n, *regs):
        it = iter(regs)
        return re.sub(r"\$\d+", lambda _: "$" + str(next(it)), lines[j + n])

    # All four aligned reads precede activation. The four stack
    # destinations are distinct and private to this frame.
    lines[j:j + 27] = [
        lines[j + 1], allocate(5, 8), allocate(3, 2, 19), allocate(0, 6, 21),
        allocate(9, 5, 16), allocate(2, 3), allocate(6, 2, 2), allocate(7, 4, 17),
        allocate(13, 2, 2, 8), allocate(4, 23, 3), allocate(14, 16, 2),
        "\tmove\t$7,$6\n", allocate(22, 5), allocate(10, 6, 6, 23), allocate(18, 4),
        "\taddu\t$3,$23,16\n", allocate(8, 7, 7, 3), lines[j + 15], allocate(12, 2, 6),
        lines[j + 16], lines[j + 17], allocate(26, 2), allocate(11, 3, 7).replace("16(", "0("),
        *lines[j + 23:j + 26], allocate(21, 3)]
    return "".join(lines)


def schedule_ee_binding_width(source: str) -> str:
    """Keep the shared zero in f20 and the paired label widths in f21/f0."""
    import re

    lines = source.splitlines(keepends=True)
    code = [" ".join(line.partition("#")[0].split()) for line in lines]
    first = code.index("sd $16,32($sp)")
    if code[first:first + 17] != [
            "sd $16,32($sp)", "move $16,$4", "sd $17,40($sp)", "s.s $f25,104($sp)",
            "sll $2,$16,2", "s.s $f24,96($sp)", "addu $2,$2,$3", "s.s $f23,88($sp)",
            "s.s $f22,80($sp)", "s.s $f21,72($sp)", "sd $31,56($sp)", "s.s $f20,64($sp)",
            "mtc1 $0,$f0", "sd $18,48($sp)", "lw $18,0($2)", "mov.s $f21,$f0", "s.s $f0,16($sp)"]:
        raise ValueError("unexpected binding frame")
    def permute(index, order):
        if sorted(order) != list(range(len(order))):
            raise ValueError("invalid instruction permutation")
        lines[index:index + len(order)] = [lines[index + j] for j in order]

    for j in (12, 15, 16, 20):
        lines[first + j] = lines[first + j].replace("$f0", "$f20")
    permute(first, (11, 0, 12, 1, 2, 4, 3, 6, 5, 7, 8, 9, 10, 15, 16, 13, 14))
    # Rotate gap, vertical shift and height only inside the saved range.
    start = code.index("li.s $f22,8.00000037997961044312e-3")
    if code[start + 3:start + 6] != ["li.s $f23,1.56239997595548629761e-2", "addu $2,$16,-2", "sltu $2,$2,2"]:
        raise ValueError("unexpected paired label keys")
    regs = {22: 24, 24: 25, 25: 22}
    for j in range(start, code.index("l.s $f25,104($sp)")):
        lines[j] = re.sub(r"\$f(22|24|25)\b", lambda m: "$f" + str(regs[int(m[1])]), lines[j])
    permute(start + 3, (1, 0, 2))
    init = code.index("s.s $f21,4($sp)")
    if code[init:init + 5] != [
            "s.s $f21,4($sp)", "ori $6,$sp,0x4", "s.s $f21,12($sp)", "ori $4,$4,0x12", "s.s $f21,0($sp)"]:
        raise ValueError("unexpected paired label coordinates")
    permute(init, (2, 1, 4, 3, 0))
    align = code.index("li $2,3")
    if code[align:align + 7] != [
            "li $2,3", "li $4,1", "sw $2,28($sp)", ".set noreorder", ".set nomacro",
            "jal vaFontSet_Metropolis", "sw $2,24($sp)"]:
        raise ValueError("unexpected alignment")
    for j in (align, align + 2, align + 6):
        lines[j] = lines[j].replace("$2", "$3")

    a, b, c = [j for j, op in enumerate(code) if op.startswith("div.s ")]
    if (code[a - 1:a + 1] != ["addu $17,$17,$3", "div.s $f21,$f1,$f0"]
            or code[b - 4:b + 11] != [
                "mtc1 $2,$f1", "cvt.s.w $f1,$f1", "l.s $f0,D_00245DB8", "", "div.s $f20,$f1,$f0",
                "c.lt.s $f20,$f21", "", ".set noreorder", ".set nomacro", "bc1tl $L4",
                "mov.s $f20,$f21", ".set macro", ".set reorder", "", "$L4:"]
            or code[c - 2:c + 1] != ["l.s $f0,D_00245DB8", "", "div.s $f20,$f1,$f0"]):
        raise ValueError("unexpected binding width divisions")
    # Only the first division lacks an immediately preceding divisor load.
    lines[a] = "\tnop\n\tnop\n" + lines[a]
    def swap(j):
        lines[j] = re.sub(r"\$f([01])\b", lambda m: "$f" + str(1 - int(m[1])), lines[j])

    for j in range(b - 4, b + 2):
        swap(j)
        lines[j] = lines[j].replace("$f20", "$f0")
    # Copy b unconditionally, then replace it with a only when b < a.
    lines[b + 5] = lines[b + 5].replace("bc1tl", "bc1f")
    lines[b + 6] = "\tmov.s\t$f20,$f0\n" + lines[b + 6]
    if (code[b + 38] != "l.s $f0,20($sp)" or code[c + 1] != code[b + 38]
            or code[c + 9] != "add.s $f20,$f20,$f2"):
        raise ValueError("unexpected binding size merge")
    swap(b + 38)
    for j in range(c + 1, c + 14):
        swap(j)
    lines[c + 9] = lines[c + 9].replace(",$f20,$f2", ",$f2,$f20")
    last = code.index("l.s $f2,16($sp)", c)
    if code[last:last + 5] != [
            "l.s $f2,16($sp)", "mul.s $f1,$f24,$f0", "l.s $f13,20($sp)",
            "mul.s $f0,$f12,$f0", "add.s $f13,$f13,$f1"]:
        raise ValueError("unexpected binding shadow")
    lines[last + 3] = lines[last + 3].replace("$f0,", "$f12,")
    lines[last + 8] = lines[last + 8].replace(",$f0", ",$f12")
    permute(last, (1, 0, 3, 2))
    return "".join(lines)


def schedule_ee_stream_directory(source: str) -> str:
    """Use v1 for the option byte and stream entry. Recompute the
    first entry offset independently of the second entry's field address.
    """
    import re

    lines = source.splitlines(keepends=True)
    ops = [" ".join(line.partition("#")[0].split()) for line in lines]
    i = ops.index("lbu $5,%lo(D_00241264)($3)")
    if ops[i:i + 10] != [
            "lbu $5,%lo(D_00241264)($3)", "", "", "sb $2,0($sp)", "move $4,$0",
            "sb $5,1($sp)", ".set noreorder", ".set nomacro", "jal func_194B28", "sb $0,2($sp)"]:
        raise ValueError("unexpected stream option byte")
    for j in (i, i + 5):
        lines[j] = lines[j].replace("$5", "$3")

    def swap(j):
        lines[j] = re.sub(r"\$([23])\b", lambda m: "$" + str(5 - int(m[1])), lines[j])

    i = ops.index("jal streamDiscReadStart_Metropolis") - 8
    if ops[i:i + 8] != [
            "lw $2,D_00249138", "li $5,16", "lw $3,4($20)", "move $6,$23",
            "lw $4,0($2)", "move $7,$sp", ".set noreorder", ".set nomacro"] or ops[i + 9] != "addu $4,$4,$3":
        raise ValueError("unexpected stream directory read")
    for j in (i, i + 2, i + 4, i + 9):
        swap(j)
    i = ops.index("jal levelStreamNormalizeLevelIndex_Metropolis") + 1
    if ops[i:i + 13] != [
            "move $5,$2", "lw $6,4($20)", "sll $3,$5,4", "move $5,$3",
            "ori $3,$3,0x8", "addu $5,$5,$19", "addu $4,$3,$19", "lw $2,0($4)",
            "addu $3,$22,$3", "lw $4,0($3)", "addu $2,$2,$6", "sw $5,D_00249138", "sw $2,D_00249130"]:
        raise ValueError("unexpected stream entry selection")
    for j in range(i + 2, i + 13):
        swap(j)
    # The normalized index is still live in a1 before the second shift.
    lines[i + 3] = lines[i + 2].replace("$2,", "$5,")
    for n in (1, 3, 5):
        lines[i + n], lines[i + n + 1] = lines[i + n + 1], lines[i + n]
    return "".join(lines)


def schedule_ee_gameplay_loops(source: str) -> str:
    """Allocate independent counters for roster, profile copy and HUD.
    Rematerialize the scratch address at both joins, freeing s0.
    """
    import re

    lines = source.splitlines(keepends=True)
    ops = [" ".join(line.partition("#")[0].split()) for line in lines]

    def rename(start, end, mapping):
        for j in range(start, end):
            lines[j] = re.sub(r"\$(f?\d+)\b", lambda m: "$" + mapping.get(m[1], m[1]), lines[j])

    i = ops.index("jal vaGetMissionDef_Metropolis")
    j = ops.index("jal frameTickTimedEffectSlots_Metropolis")
    start = ops.index("move $18,$0")
    if not start < i < j or ops[i + 1] != "move $4,$18" or "li $17,2" not in ops[start:i]:
        raise ValueError("unexpected roster counter")
    rename(start, j, {"17": "18", "18": "17"})

    i = ops.index("jal frameClearTransientRenderState_Metropolis")
    j = ops.index("jal func_195AE8")
    if ops[i + 1:j + 6] != [
            "lui $16,%hi(D_002435F0)", ".set macro", ".set reorder", "", ".set noreorder",
            ".set nomacro", "jal func_195AE8", "addiu $19,$16,%lo(D_002435F0)", ".set macro",
            ".set reorder", "", "lui $2,%hi(D_001A5E50)"]:
        raise ValueError("unexpected scratch address")
    high = lines[i + 1].replace("$16", "$19")
    low = lines[j + 1].replace("$16", "$19")
    lines[i + 1] = lines[j + 1] = "\tnop\n"
    lines[j - 3] = high + low
    i = j + 5
    # Inline headers change GCC's local label numbering.
    end_label = ops[i + 9].split()[-1]
    if not re.fullmatch(r"\$L\d+", end_label) or end_label + ":" not in ops:
        raise ValueError("missing gameplay continuation")
    if ops[i + 1:i + 11] != [
            "li.s $f0,1.50000000000000000000e3", "addiu $3,$2,%lo(D_001A5E50)", "l.s $f1,736($3)",
            "cvt.s.w $f1,$f1", "c.lt.s $f0,$f1", "", ".set noreorder", ".set nomacro",
            "bc1f " + end_label, "move $17,$2"]:
        raise ValueError("unexpected session timer")
    rename(i, i + 11, {"2": "3", "f0": "f1", "f1": "f0"})
    lines[i + 2] = lines[i + 10] + lines[i + 2]
    lines[i + 10] = "\tnop\n"

    i = ops.index("lui $3,%hi(D_001A5995)")
    if ops[i + 1:i + 11] != [
            "sw $2,D_00242B84", "addiu $19,$16,%lo(D_002435F0)", "sb $0,%lo(D_001A5995)($3)",
            "lw $2,D_002412A0", "", "lw $3,0($2)", "", ".set noreorder", ".set nomacro", "blez $3," + ops[ops.index("lui $16,%hi(D_00235B60)") - 1].rstrip(":")]:
        raise ValueError("unexpected profile copy setup")
    rename(i, i + 4, {"3": "4"})
    lines[i + 2] = ""
    lines[i + 3] += high + low
    rename(i + 4, i + 11, {"2": "3", "3": "2"})
    j = ops.index("lui $16,%hi(D_00235B60)")
    if ops[i + 11] != "move $18,$0" or "addu $16,$16,144" not in ops[i:j]:
        raise ValueError("unexpected profile counter")
    rename(i + 11, j, {"16": "18", "18": "16"})
    i = ops.index("jal func_197628") + 1
    if ops[i:i + 11] != [
            "li $3,1", "li $2,1", "sb $3,360($17)", "sw $2,368($17)", "lw $2,D_002412A0",
            "", "lw $3,0($2)", "", ".set noreorder", ".set nomacro", "blez $3," + end_label]:
        raise ValueError("unexpected session activation")
    # Share the constant between both stores. The count pointer is independent.
    lines[i + 1] = lines[i]
    lines[i] = lines[i + 4].replace("$2", "$4")
    lines[i + 4] = ""
    rename(i + 3, i + 4, {"2": "3"})
    rename(i + 6, i + 11, {"3": "2", "2": "4"})
    i = ops.index("jal hudNotifyUpdateSlots_Metropolis")
    j = ops.index("jal uiMsgUpdatePopupState_Metropolis")
    if ops[i + 1] != "move $18,$0" or "slt $2,$18,$2" not in ops[i:j]:
        raise ValueError("unexpected HUD counter")
    rename(i, j, {"18": "16"})
    return "".join(lines)


def schedule_ee_child_packets(source: str) -> str:
    """Keep the packet size in v0 across both payload writers.
    The first writer uses separate vector and parameter cursors.
    """
    import re

    lines = source.splitlines(keepends=True)
    ops = [" ".join(line.partition("#")[0].split()) for line in lines]

    def allocate(i, end, mapping):
        for j in range(i, end):
            lines[j] = re.sub(r"\$(f?\d+)\b", lambda m: "$" + mapping.get(m[1], m[1]), lines[j])

    i = ops.index("li $7,4253")
    if ops[i:i + 5] != [
            "li $7,4253", "addiu $2,$2,%lo(D_001A5E50)", "move $4,$0", "lw $6,296($2)", "move $5,$16"]:
        raise ValueError("unexpected first child arguments")
    lines[i:i + 5] = [lines[i + n] for n in (2, 1, 4, 3, 0)]
    i = ops.index("addu $3,$sp,16")
    if ops[i:i + 28] != [
            "addu $3,$sp,16", "move $6,$2", "sw $3,100($sp)", "addu $7,$17,$6", "li $2,1337",
            "addu $3,$6,44", "l.s $f1,0($21)", "", "s.s $f1,0($7)", "l.s $f0,4($21)", "",
            "s.s $f0,4($7)", "l.s $f1,8($21)", "", "s.s $f1,8($7)", "l.s $f0,12($21)",
            "sw $fp,16($7)", "s.s $f0,12($7)", "addu $7,$7,16", "sw $2,8($7)", "sw $20,4($7)",
            "sw $0,12($7)", "sw $23,16($7)", "sw $22,20($7)", "lw $2,48($sp)", "", "sw $2,24($7)",
            "sw $3,0($17)"]:
        raise ValueError("unexpected first payload")
    allocate(i + 3, i + 18, {"7": "3", "6": "2", "2": "5", "3": "2"})
    allocate(i + 6, i + 9, {"f1": "f0"})
    allocate(i + 19, i + 24, {"7": "4", "2": "5"})
    allocate(i + 24, i + 28, {"7": "4", "2": "3", "3": "2"})
    lines[i + 1] = lines[i + 4]
    lines[i + 4] = lines[i + 6]
    lines[i + 6] = lines[i + 5]
    lines[i + 5] = lines[i + 18].replace("$7,$7", "$4,$3")
    lines[i + 18] = ""

    i = ops.index("mov.s $f20,$f0")
    if ops[i + 1:i + 4] != ["lqc2 vf1,0($21)", "", "vadd.xyz vf2,vf2,vf1"]:
        raise ValueError("unexpected child offset")
    lines.insert(i + 5, lines[i])
    del lines[i]

    i = ops.index("l.s $f0,80($sp)")
    loop = ops[ops.index("sw $16,0($2)") + 2].rstrip(":")
    if not re.fullmatch(r"\$L\d+", loop):
        raise ValueError("missing radial loop")
    if ops[i:i + 35] != [
            "l.s $f0,80($sp)", "move $6,$2", "addu $7,$17,$6", "sll $2,$18,2", "s.s $f0,0($7)",
            "addu $3,$sp,$2", "move $5,$3", "addu $6,$6,44", "l.s $f1,84($sp)", "addu $18,$18,1",
            "slt $4,$18,5", "s.s $f1,4($7)", "l.s $f0,88($sp)", "", "s.s $f0,8($7)",
            "l.s $f1,92($sp)", "sw $fp,16($7)", "s.s $f1,12($7)", "sw $20,20($7)", "sw $0,24($7)",
            "sw $0,28($7)", "sw $23,32($7)", "sw $22,36($7)", "lw $2,48($3)", "", "sw $2,40($7)",
            "sw $16,0($19)", "sw $16,16($5)", "addu $19,$19,4", ".set noreorder", ".set nomacro",
            "bne $4,$0," + loop, "sw $6,0($17)", ".set macro", ".set reorder"]:
        raise ValueError("unexpected radial payload")
    allocate(i + 2, i + 33, {"7": "4", "6": "2", "2": "3", "3": "5", "5": "7", "4": "6"})
    lines[i + 1:i + 10] = [lines[i + n] for n in (2, 3, 7, 4, 5, 6, 9, 8)] + [""]
    return "".join(lines)


def schedule_ee_atlas_colors(source: str) -> str:
    """Interleave corner-color copies with the two rectangle transforms.
    Retain every compiler operation, including the unaligned copy pairs.
    """
    import re

    lines = source.splitlines(keepends=True)
    ops = [" ".join(line.partition("#")[0].split()) for line in lines]

    def reschedule(i, expected, order, allocation=()):
        n = len(expected)
        if ops[i:i + n] != expected or sorted(order) != list(range(n)):
            raise ValueError("unexpected atlas color sequence")
        for slots, regs in allocation:
            for j in slots:
                lines[i + j] = re.sub(r"\$(\d+)\b", lambda m: "$" + regs.get(m[1], m[1]), lines[i + j])
        lines[i:i + n] = [lines[i + j] for j in order]

    i = ops.index("lw $2,64($16)")
    reschedule(i, [
        "lw $2,64($16)", "move $4,$16", "lw $3,68($16)", "sw $7,16($sp)",
        "sw $6,20($sp)", "sw $2,24($sp)", "sw $3,28($sp)"], range(7), [(range(7), {"2": "3", "3": "2"})])

    # Rotate the four converted coordinates independently of the two
    # unaligned color transfers. Keep each ldl/ldr and sdl/sdr pair intact.
    i = ops.index("add.s $f1,$f1,$f5")
    reschedule(i, [
        "add.s $f1,$f1,$f5", "lw $2,40($16)", "sub.s $f0,$f0,$f2", "l.s $f12,44($16)",
        "l.s $f4,D_00245DB8", "move $3,$2", "sub.s $f1,$f1,$f3", "sw $2,28($sp)",
        "mul.s $f0,$f0,$f6", "sw $2,24($sp)", "sw $2,20($sp)", "move $4,$2",
        "mul.s $f1,$f1,$f6", "sw $2,16($sp)", "add.s $f2,$f2,$f0", "move $5,$2",
        "", "", "mul.s $f0,$f0,$f4", "add.s $f3,$f3,$f1",
        "l.s $f5,D_00245DBC", "sw $3,52($sp)", "mul.s $f2,$f2,$f4", "sw $4,56($sp)",
        "mul.s $f1,$f1,$f5", "sw $2,48($sp)", "mul.s $f3,$f3,$f5", "sw $5,60($sp)",
        "ldl $2,55($sp)", "ldr $2,48($sp)", "ldl $3,63($sp)", "ldr $3,56($sp)",
        "sdl $2,39($sp)", "sdr $2,32($sp)", "sdl $3,47($sp)", "sdr $3,40($sp)",
        "cvt.w.s $f4,$f0", "mfc1 $5,$f4", "cvt.w.s $f0,$f2", "mfc1 $2,$f0",
        "cvt.w.s $f0,$f3", "mfc1 $3,$f0", "cvt.w.s $f0,$f1", "mfc1 $4,$f0",
        "mtc1 $5,$f22", "cvt.s.w $f22,$f22", "mtc1 $2,$f20", "cvt.s.w $f20,$f20",
        "mtc1 $4,$f23", "cvt.s.w $f23,$f23", "mtc1 $3,$f21", "cvt.s.w $f21,$f21",
        "jal angleWrapPi_Metropolis", "mov.s $f12,$f20", "mov.s $f14,$f22", "mov.s $f13,$f21"],
        [0, 4, 2, 1, 3, 6, 20, 8, 7, 10, 12, 9, 14, 5, 18, 11, 19, 15, 16, 17,
         22, 13, 36, 37, 25, 26, 21, 24, 23, 38, 39, 27, 40, 41, *range(28, 36),
         42, 43, 46, 47, 50, 51, 44, 45, 48, 49, 52, 53, 55, 54],
        [((11, 15, 23, 27), {"4": "5", "5": "6"}), (range(28, 36), {"2": "5", "3": "6"}),
         (range(36, 52), {"5": "7", "2": "4", "3": "2", "4": "3"})])

    i = ops.index("lw $4,8($sp)") - 1
    reschedule(i, [
        "add.s $f2,$f2,$f0", "lw $4,8($sp)", "mul.s $f0,$f0,$f5", "lw $3,4($sp)",
        "add.s $f3,$f3,$f1", "lw $6,12($sp)", "mul.s $f2,$f2,$f5", "sw $2,32($sp)",
        "cvt.w.s $f4,$f0", "mfc1 $5,$f4", "sw $4,40($sp)", "mul.s $f3,$f3,$f6",
        "sw $3,36($sp)", "sw $6,44($sp)", "mul.s $f1,$f1,$f6", "cvt.w.s $f0,$f2",
        "mfc1 $3,$f0", "ldl $2,39($sp)", "ldr $2,32($sp)", "ldl $4,47($sp)",
        "ldr $4,40($sp)", "sdl $2,23($sp)", "sdr $2,16($sp)", "sdl $4,31($sp)",
        "sdr $4,24($sp)", "cvt.w.s $f0,$f3", "mfc1 $2,$f0", "cvt.w.s $f0,$f1",
        "mfc1 $4,$f0", "mtc1 $3,$f20", "cvt.s.w $f20,$f20", "mtc1 $2,$f21",
        "cvt.s.w $f21,$f21", "mtc1 $5,$f22", "cvt.s.w $f22,$f22", "mtc1 $4,$f23",
        "cvt.s.w $f23,$f23", "jal angleWrapPi_Metropolis", "mov.s $f12,$f20", "mov.s $f13,$f21",
        "mov.s $f14,$f22", "mov.s $f15,$f23", "move $4,$18"],
        [0, 3, 2, 1, 4, 5, 6, 7, 14, 12, 11, 10, 8, 9, 13, *range(15, 25),
         27, 28, 25, 26, 29, 30, 33, 34, 31, 32, 35, 36, 37, 42, 38, 39, 40, 41])
    return "".join(lines)


def schedule_ee_stream_slot(source: str) -> str:
    """Place the slot timer in the failure branch delay. Allocate a
    separate register for each live channel pointer and call argument.
    """
    import re

    lines = source.splitlines(keepends=True)
    ops = [" ".join(line.partition("#")[0].split()) for line in lines]

    def reschedule(i, expected, order, allocation=()):
        n = len(expected)
        if ops[i:i + n] != expected or sorted(order) != list(range(n)):
            raise ValueError("unexpected stream slot sequence")
        for slots, regs in allocation:
            for j in slots:
                lines[i + j] = re.sub(r"\$(\d+)\b", lambda m: "$" + regs.get(m[1], m[1]), lines[i + j])
        lines[i:i + n] = [lines[i + j] for j in order]

    i = ops.index("li $12,-1")
    exit_label = ops[i + 4].split(",")[-1]
    empty_label = ops[i + 67].rstrip(":")
    join_label = ops[i + 74].rstrip(":")
    for label in (exit_label, empty_label, join_label):
        if not re.fullmatch(r"\$L\d+", label) or label + ":" not in ops:
            raise ValueError("missing slot branch target")
    # The two uses of the channel base share the original high half.
    reschedule(i, [
        "li $12,-1", "move $10,$2", ".set noreorder", ".set nomacro",
        "beq $10,$12," + exit_label, "lui $2,%hi(D_001FE1A0)", ".set macro", ".set reorder",
        "", "li $3,-65536", "addiu $11,$2,%lo(D_001FE1A0)", "move $13,$2",
        "sll $9,$10,7", "li $2,10", "ori $3,$3,0xffff", "li $5,1",
        "li $4,48000", "li $6,600", "sw $3,0($16)", "addu $8,$9,$11",
        "sh $5,10($16)", "la $7,D_001D7D00", "sw $2,20($16)", "",
        "", "sw $4,24($16)", "addu $3,$11,240", "sw $6,36($16)",
        "addu $3,$9,$3", "sh $17,4($16)", "move $5,$0", "sh $20,8($16)",
        "sh $19,6($16)", "sh $0,16($16)", "sw $18,28($16)", "sw $10,32($16)",
        "sh $12,202($8)", "lhu $2,26($7)", "sh $19,204($8)", "sh $2,200($8)",
        "sw $7,196($8)", "sw $18,220($8)", "sw $0,256($8)", "",
        "sq $0,0($3)", "", ".set noreorder", ".set nomacro",
        "beq $18,$0," + empty_label, "addu $3,$11,$9", ".set macro", ".set reorder",
        "", "lq $2,16($18)", "li.s $f1,1.00000000000000000000e0", "sq $2,224($3)",
        "l.s $f0,232($8)", "", "add.s $f0,$f0,$f1", ".set noreorder",
        ".set nomacro", "b " + join_label, "s.s $f0,232($8)", ".set macro",
        ".set reorder", "", ".p2align 2", empty_label + ":",
        "addu $2,$11,224", "li $5,17", "addu $2,$9,$2", "",
        "sq $0,0($2)", "", join_label + ":"],
        [1, 0, 2, 3, 4, 13, 6, 7, 8, 9, 14, 22, 18, 16, 5, 25, 10, 15, 17,
         12, 20, 19, 27, 21, 23, 24, 29, 11, 31, 26, 32, 28, 33, 30, *range(34, 75)],
        [(range(75), {"10": "9", "12": "10", "13": "11", "11": "8", "9": "4", "8": "5"}),
         ((13, 22), {"2": "4"}), ((9, 14, 18), {"3": "2"}), ((16, 25), {"4": "5"}),
         ((15, 20), {"5": "3"}), ((30, 69), {"5": "6"})])

    # Convert the slot pointer while committing channel state, then
    # marshal the callback and extra arguments in the outgoing frame.
    reschedule(i + 77, [
        "addiu $4,$13,%lo(D_001FE1A0)", "sll $3,$10,7", "li $2,-65536", "addu $8,$3,$4",
        "ori $2,$2,0xffff", "sw $2,192($8)", "li $3,8", "lui $2,%hi(trackTransitionLoadCallback_Metropolis)",
        "sb $3,208($8)", "sw $5,280($8)", "addiu $2,$2,%lo(trackTransitionLoadCallback_Metropolis)", "sw $0,212($8)",
        "dsll $9,$16,32", "sh $0,206($8)", "dsrl $9,$9,32", "sw $2,16($sp)",
        "li $3,1", "lw $4,32($sp)", "move $6,$0", "lh $8,6($16)",
        "move $7,$0", "sd $9,24($sp)", "move $11,$0", "lw $5,36($sp)",
        "move $9,$0", "lw $10,40($sp)", "sw $3,8($sp)"],
        [0, 1, 2, 3, 6, 4, 5, 12, 9, 14, 8, 16, 13, 7, 11, 10, 18, 20, 19,
         26, 21, 22, 17, 24, 23, 25, 15],
        [((0, 1), {"13": "11", "10": "9"}), (range(3, 14), {"5": "6"}),
         ((6, 8), {"3": "5"}), (range(3, 14), {"8": "3"}), ((16, 26), {"3": "11"})])
    return "".join(lines)


def schedule_ee_viewport(source: str) -> str:
    """Keep the absolute height store outside the call delay and use
    the render base there. Rotate the scissor and projection temporaries.
    """
    import re

    lines = source.splitlines(keepends=True)
    ops = [" ".join(line.partition("#")[0].split()) for line in lines]

    def rename(start, end, regs):
        for j in range(start, end):
            lines[j] = re.sub(r"\$(f?\d+)\b", lambda m: "$" + regs.get(m[1], m[1]), lines[j])

    i = ops.index("jal uiPropertySetDefaultScalePair_Metropolis") - 2
    if ops[i:i + 9] != [
            ".set noreorder", ".set nomacro", "jal uiPropertySetDefaultScalePair_Metropolis",
            "sw $3,D_00240484", ".set macro", ".set reorder", "", "lhu $5,336($18)", "lui $16,%hi(D_00259980)"]:
        raise ValueError("unexpected viewport scale arguments")
    lines[i:i + 9] = [lines[i + n] for n in (3, 0, 1, 2, 8, 4, 5, 6, 7)]

    i = ops.index("lw $11,D_00240480")
    j = ops.index("jal vaSetScissor_Metropolis") + 2
    if [op for op in ops[i:j] if re.search(r"\$(9|10|11)\b", op)] != [
            "lw $11,D_00240480", "lw $10,D_00240484", "sra $7,$11,1", "sra $6,$10,1",
            "mfc1 $9,$f0", "sll $11,$11,4", "sll $10,$10,4", "addu $11,$2,$11", "addu $10,$3,$10",
            "sw $11,D_00240498", "sw $10,D_0024049C", "addu $9,$9,-1", "move $7,$9", "sw $9,588($16)"]:
        raise ValueError("unexpected scissor registers")
    rename(i, j, {"9": "11", "10": "9", "11": "10"})
    k = ops.index("addu $2,$15,2048")
    if ops[k:k + 7] != ["addu $2,$15,2048", "mul.s $f3,$f3,$f6", "mul.s $f2,$f2,$f7",
                        "", "", "addu $3,$14,2048", "sra $7,$11,1"]:
        raise ValueError("unexpected viewport center")
    for pos in (k, k + 5):
        lines[pos], lines[pos + 1] = lines[pos + 1], lines[pos]

    i = ops.index("l.s $f5,24($17)")
    j = ops.index("jal renderRefreshProjectionScalars_Metropolis") + 2
    if [op for op in ops[i:j] if re.search(r"\$f[4578]\b", op)] != [
            "l.s $f5,24($17)", "mul.s $f5,$f0,$f5", "l.s $f8,36($17)", "l.s $f4,176($16)",
            "li.s $f7,4.00000000000000000000e0", "mul.s $f4,$f4,$f8", "mul.s $f2,$f6,$f7",
            "s.s $f4,176($16)", "mul.s $f0,$f0,$f7", "add.s $f5,$f5,$f1", "s.s $f5,416($16)"]:
        raise ValueError("unexpected projection registers")
    rename(i, j, {"f4": "f5", "f5": "f4", "f7": "f8", "f8": "f7"})
    i = ops.index("lui $3,%hi(D_00243340)")
    if ops[i + 1:i + 10] != [
            "addiu $3,$3,%lo(D_00243340)", "move $4,$0", "sll $2,$2,2", "addu $2,$2,$3",
            "lw $5,0($2)", ".set noreorder", ".set nomacro", "jal gfxUpdateTerrainLodDistances_Metropolis",
            "sw $5,D_001D7AA8"]:
        raise ValueError("unexpected terrain LOD selection")
    rename(i, i + 10, {"3": "5", "5": "3"})
    return "".join(lines)


def schedule_ee_sprite_fields(source: str) -> str:
    """Allocate the live texture fields across the two GS packet formats.
    Both shifts for a negative index consume alpha before preset selection
    overwrites the register. Only commute additions of base and offset.
    """
    import re

    lines = source.splitlines(keepends=True)
    ops = [" ".join(line.partition("#")[0].split()) for line in lines]

    def reschedule(i, expected, order, allocation=()):
        n = len(expected)
        if ops[i:i + n] != expected or sorted(order) != list(range(n)):
            raise ValueError("unexpected sprite field sequence")
        for slots, regs in allocation:
            for j in slots:
                lines[i + j] = re.sub(r"\$(\d+)\b", lambda m: "$" + str(regs.get(int(m[1]), m[1])), lines[i + j])
        lines[i:i + n] = [lines[i + j] for j in order]

    i = ops.index("subu $sp,$sp,64")
    # Share the clamp constant and keep the two PLZCW inputs independent.
    reschedule(i, [
        "subu $sp,$sp,64", "lui $2,%hi(D_001FC5D0)", "sd $16,0($sp)", "move $24,$5",
        "sd $18,16($sp)", "li $14,30", "sd $19,24($sp)", "move $12,$0",
        "sd $20,32($sp)", "sd $21,40($sp)", "sd $22,48($sp)", "sd $17,8($sp)",
        "addiu $22,$2,%lo(D_001FC5D0)", "lh $17,8($24)", "lhu $3,4($24)", "lw $5,32($22)",
        "lh $11,14($24)", "sll $3,$3,16", "lh $2,6($24)", "sra $5,$5,8",
        "", "plzcw $2,$2", "", "sra $16,$3,23",
        "sra $25,$3,22", "lh $15,10($24)", "lh $13,12($24)", "subu $19,$14,$2",
        "addu $21,$5,$11", "li $2,1", "slt $11,$12,$16", "sra $3,$3,16",
        "", "plzcw $3,$3", "", "addu $20,$5,$15",
        "addu $18,$5,$13", "slt $12,$12,$25", "movz $16,$2,$11", "subu $14,$14,$3",
        "move $11,$4", "move $13,$6", "move $15,$8"],
        [0, 1, 2, 3, 11, 7, 6, 29, 8, 9, 10, 4, 12, 13, 14, 15, 16, 17, 19, 26,
         23, 24, 25, 28, 18, 30, 20, 21, 22, 36, 5, 31, 35, 32, 33, 34, 27, 37, 38, 39, 40, 41, 42],
        [((5,), {14: 2}), ((13,), {17: 18}), ((16,), {11: 2}), ((18, 21), {2: 11}),
         ((23,), {16: 17}), ((25,), {15: 13}), ((26,), {13: 14}), ((27,), {19: 14, 14: 2, 2: 11}),
         ((28,), {21: 20, 11: 2}), ((29,), {2: 16}), ((30,), {11: 15, 16: 17}),
         ((35,), {20: 21, 15: 13}), ((36,), {18: 19, 13: 14}), ((38,), {16: 17, 2: 16, 11: 15}),
         ((39,), {14: 13}), ((41,), {13: 5})])
    for j in (23, 29, 32):
        lines[i + j] = re.sub(r"(\$\d+),(\$\d+),(\$\d+)", r"\1,\3,\2", lines[i + j])
    # The width exponent is 30 minus the leading-bit count in v1.
    lines[i + 39] = lines[i + 39].replace("$13,$13,", "$13,$2,")
    if ops[i + 46] != "movz $25,$2,$12" or not ops[i + 52].startswith("bne $17,$0,$L"):
        raise ValueError("unexpected sprite dispatch")
    lines[i + 46] = lines[i + 46].replace(",$2,", ",$16,")
    lines[i + 52] = lines[i + 52].replace("$17", "$18")

    # Read the image offset before reusing the address register for mode.
    reschedule(i + 57, [
        "lw $2,0($24)", "move $8,$7", "lw $5,52($22)", "dsll $6,$13,32",
        "sll $2,$2,2", "move $3,$25", "addu $5,$5,$2", "move $7,$14",
        "dli $2,0x20", "sra $5,$5,8", "or $6,$6,$2", "dsll $8,$8,6",
        "dli $2,0x1b00000", "dsll $3,$3,14", "dsll $7,$7,26", "or $8,$8,$6",
        "or $7,$7,$2", "or $3,$5,$3", "or $3,$3,$7", "move $6,$19",
        "move $4,$9", "dsll $6,$6,30", "dsll $2,$20,37"],
        [0, 1, 2, 5, 4, 7, 6, 13, 9, 14, 12, 8, 16, 3, 17, 10, 18, 11, 19, 15, 20, 21, 22],
        [((0,), {2: 12}), ((2,), {5: 2}), ((3,), {6: 5, 13: 5}), ((4,), {2: 12}),
         ((6,), {5: 2, 2: 4}), ((7,), {14: 13}), ((8,), {2: 4}), ((9,), {5: 2}),
         ((10,), {6: 5, 2: 4}), ((15,), {6: 5}), ((17,), {5: 12}), ((19,), {19: 14}),
         ((22,), {20: 21})])
    lines[i + 61] = lines[i + 61].replace("$12,", "$4,", 1)
    lines[i + 65] = lines[i + 65].replace("$2,", "$12,", 1)

    reschedule(i + 105, [
        "subu $4,$17,1", "dsll $3,$3,6", "or $3,$3,$2", "dsll $4,$4,2",
        "move $6,$14", "or $4,$4,$3", "dsll $7,$13,32", "dli $2,0x1300000",
        "dsll $6,$6,26", "or $4,$4,$7", "or $6,$6,$2", "move $5,$9",
        "move $3,$25", "sd $4,0($11)", "dsll $5,$5,2", "dsll $3,$3,14",
        "move $2,$16", "move $7,$18", "or $3,$3,$6", "dli $8,0x400000000",
        "move $9,$19", "or $5,$15,$5", "dsll $10,$10,24", "dsll $2,$2,14",
        "dsll $7,$7,20", "dsll $4,$21,40", "or $5,$5,$10", "or $4,$4,$8",
        "addu $11,$11,16", "dsll $9,$9,30", "dsll $6,$20,37"],
        [*range(5), 6, 5, *range(7, 31)],
        [((0,), {17: 18}), ((4,), {14: 13}), ((6,), {13: 5}), ((16,), {16: 17}),
         ((17,), {18: 19}), ((20,), {19: 14}), ((25,), {21: 20}), ((30,), {20: 21})])
    reschedule(i + 177, [
        "move $2,$7", "dsll $3,$13,32"], [1, 0], [((1,), {13: 5})])
    reschedule(i + 201, [
        "dli $4,0x20", "move $3,$7", "dsll $2,$13,32", "dsll $3,$3,6",
        "or $2,$2,$4"], [2, 0, 1, 4, 3], [((2,), {13: 5})])
    return "".join(lines)


def schedule_ee_terrain_packets(source: str) -> str:
    """Use f0 for the final doubled distance. Release the header
    registers before reading the next field and reuse a3 for mip data.
    """
    import re

    lines = source.splitlines(keepends=True)
    ops = [" ".join(line.partition("#")[0].split()) for line in lines]

    def rename(i, end, regs):
        for j in range(i, end):
            lines[j] = re.sub(r"\$(f?\d+)\b", lambda m: "$" + regs.get(m[1], m[1]), lines[j])

    i = ops.index("li.s $f2,6.00000000000000000000e0") - 1
    if (ops[i + 3:i + 10:2] != ["lui $2,%hi(D_00249030)", "move $16,$4",
                                "addiu $3,$2,%lo(D_00249030)", "lui $6,%hi(D_00264E98)"] or
            ops[i + 17:i + 39] != [
                "li.s $f1,4.00000000000000000000e0", "", "lw $4,4($16)", "", "", "l.s $f0,8($16)", "",
                "sw $4,D_00249024", "mul.s $f2,$f0,$f2", "s.s $f0,D_0024902C", "mul.s $f1,$f0,$f1",
                "add.s $f3,$f0,$f0", "s.s $f2,%lo(D_00249030)($2)", "s.s $f1,4($3)", "s.s $f3,8($3)",
                "", "lw $2,12($16)", "", ".set noreorder", ".set nomacro",
                "jal gfxRebuildTerrainLodCurve_Metropolis", "sw $2,%lo(D_00264E98)($6)"]):
        raise ValueError("unexpected terrain header")
    rename(i + 1, i + 32, {"f1": "f2", "f2": "f1", "f3": "f0"})
    for n in (3, 7, 19, 24, 29, 30, 31):
        rename(i + n, i + n + 1, {"2": "3", "3": "4", "4": "2"})
    lines[i + 7], lines[i + 9] = lines[i + 9], lines[i + 7]
    lines[i + 21:i + 39] = [lines[i + j] for j in (
        24, 21, 22, 23, 26, 25, 27, 32, 33, 34, 28, 29, 38, 31, 35, 36, 37, 30)]

    i = ops.index("lh $7,10($9)")
    j = ops.index("dli $2,0x8000000000000000")
    if ([op for op in ops[i:j] if re.search(r"\$[67]\b", op)] != [
            "lh $7,10($9)", "lh $6,6($9)", "plzcw $6,$6", "subu $6,$18,$6",
            "addu $7,$7,$13", "dsll $6,$6,30", "dsll $7,$7,37", "or $3,$3,$6", "or $7,$7,$17"]
            or ops[j + 1:j + 5] != ["or $3,$3,$7", "lh $6,14($9)", "lh $7,12($9)", "or $3,$3,$2"]):
        raise ValueError("unexpected terrain texture packing")
    lines[i], lines[i + 3] = lines[i + 3], lines[i]
    lines[j + 2], lines[j + 3] = lines[j + 3], lines[j + 2]
    rename(i, j + 2, {"6": "7", "7": "6"})
    # EE sign bit: sign-extend -1 and retain only the top bit.
    lines[j] = "\tli\t$2,-1\n\tdsll\t$2,$2,63\n"
    return "".join(lines)


def schedule_ee_display_strips(source: str) -> str:
    """Allocate the GS header and the two independent strip writers.
    Check source registers against reaching definitions after scheduling.
    """
    import re

    lines = source.splitlines(keepends=True)
    ops = [" ".join(line.partition("#")[0].split()) for line in lines]
    start = ops.index("lui $3,%hi(D_002290A0)")
    block = ops[start:start + 152]
    if (block[36] != "bne $4,$0,$L3" or block[48] != "beq $12,$0,$L4" or
            block[86] != "beq $13,$0,$L10" or block[116] != "b $L13" or
            block[150] != "bne $2,$0,$L9" or block[147] != "slt $2,$5,16"):
        raise ValueError("unexpected strip branches")
    if (block[41] != "lui $2,%hi(D_001A5A3D)" or block[65] != "div $0,$2,$3" or
            block[74:76] != ["lw $13,D_00241520", "lw $7,D_00240588"] or
            block[95] != block[127] or block[95] != "addu $5,$6,1" or
            block[111] != block[133] or block[111] != "move $6,$5"):
        raise ValueError("unexpected display dimensions or strip step")

    def allocate(first, order, inputs, destinations):
        if sorted(order) != list(range(first, first + len(order))):
            raise ValueError("incomplete display schedule")
        registers = re.compile(r"\$(\d+)\b")
        definitions = {reg: (reg, physical) for reg, physical in inputs.items()}
        live = {physical: reg for reg, physical in inputs.items()}
        planned = {}
        for j in sorted(order):
            op = block[j]
            fields = [int(x) for x in registers.findall(op)]
            writes = bool(fields) and op.split()[0] not in ("sd", "bne", "beq", "div")
            dst = destinations.get(j, fields[0] if writes else None)
            reads = [definitions.get(r, (r, r)) for r in fields[int(writes):]]
            if writes:
                definitions[fields[0]] = (j + 100, dst)
            planned[j] = dst, reads
        out = []
        for j in order:
            dst, reads = planned[j]
            for value, reg in reads:
                if live.get(reg, reg) != value:
                    raise ValueError("display schedule clobbers a live input")
            if dst is not None:
                live[dst] = j + 100
            regs = iter(([dst] if dst is not None else []) + [reg for _, reg in reads])
            out.append(registers.sub(lambda m: "$" + str(next(regs)), lines[start + j]))
        lines[start + first:start + first + len(out)] = out

    allocate(0, [*range(8), 12, 9, 14, 13, 8, 15, 10, 11, 16, *range(17, 41)], {},
             {0: 2, 1: 3, 3: 13, 4: 6, 5: 7, 6: 9, 7: 10, 11: 9, 13: 12, 15: 11})
    allocate(41, range(41, 50), {12: 9}, {44: 9, 49: 2})
    allocate(56, [56], {4: 2}, {56: 3})
    allocate(62, range(62, 70), {4: 2}, {62: 4, 69: 3})
    allocate(71, [78, 71, 74, 73, 75, 72, 77, 76, *range(79, 88)], {11: 13, 4: 3},
             {74: 15, 75: 8, 76: 10, 77: 12, 78: 6, 79: 7, 80: 14, 81: 13, 87: 2})

    # The wide path multiplies by 640. The narrow path shifts by nine.
    common = {6: 7, 7: 8, 8: 12, 9: 10, 10: 13, 11: 6, 12: 14}
    allocate(91, [91, 92, 93, 95, 96, 110, 111, 94, 97, 98, 112, 99, 113, 100, *range(101, 110),
                  *range(114, 118)], {**common, 3: 2},
             {91: 4, 94: 2, 95: 3, 96: 4, 97: 2, 99: 6, 101: 6, 104: 3, 105: 3, 107: 6,
              110: 5, 111: 7, 112: 5, 113: 5})
    allocate(123, [*range(123, 127), 129, 127, 128, 130, 131, 133, 132, *range(134, 146)], common,
             {123: 5, 127: 3, 128: 5, 131: 4, 132: 4, 133: 7, 134: 4, 136: 6, 138: 6,
              141: 3, 142: 3, 144: 6})
    # Both paths copy next to the loop counter before reaching the test.
    allocate(147, range(147, 152), {5: 7, 11: 6}, {151: 6})
    return "".join(lines)


def schedule_ee_emitter_setup(source: str) -> str:
    """Keep slot stride live in s2 and move its copy to the loop preheader.
    The upper pitch value is also the default when both limits coincide.
    """
    import re

    lines = source.splitlines(keepends=True)
    ops = [" ".join(line.partition("#")[0].split()) for line in lines]

    def rename(first, end, regs):
        for j in range(first, end):
            lines[j] = re.sub(r"\$(\d+)\b", lambda m: "$" + regs.get(m[1], m[1]), lines[j])

    i = ops.index("lw $4,0($sp)") - 2
    if ops[i + 1:i + 26] != [
            "lui $2,%hi(D_001FE1A0)", "lw $4,0($sp)", "addiu $6,$2,%lo(D_001FE1A0)", "addu $2,$6,240",
            "li.s $f0,-1.00000000000000000000e0", "sll $4,$4,7", "li $3,-1", "", "", "addu $7,$4,$6",
            "addu $5,$4,$2", "sw $0,276($7)", "move $18,$4", "sw $23,196($7)", "", "", "lhu $2,26($23)",
            "sh $3,202($7)", "sh $2,200($7)", "s.s $f0,272($7)", "sh $19,204($7)", "sw $0,220($7)",
            "sw $0,256($7)", "", "sq $0,0($5)"]:
        raise ValueError("unexpected emitter setup")
    lines[i + 2] = lines[i + 2].replace("$4", "$3")
    lines[i + 6] = lines[i + 6].replace(",$4,", ",$3,")
    for n in (7, 11, 17, 18, 19, 25):
        rename(i + n, i + n + 1, {"3": "5", "2": "3"} if n not in (11, 25) else {"5": "4"})
    lines[i + 1:i + 17] = [lines[i + n] for n in (2, 1, 3, 5, 6, 7, 8, 9, 10, 13, 15, 16, 12, 4, 14, 11)]

    i = ops.index("move $17,$18")
    j = ops.index("addu $22,$18,$2")
    end = ops.index("jal soundEvaluateAttenuationCurve_Metropolis")
    if (ops[i + 4] != "addu $2,$2,1" or ops[j - 3:j + 2] != [
            "addiu $21,$2,%lo(D_001FE1A0+224)", "addiu $19,$3,%lo(D_0024A040)", "addu $2,$21,-224",
            "addu $22,$18,$2", ".p2align 3"] or
            [op for op in ops[i:end] if re.search(r"\$(17|19|21|22)\b", op)] != [
                "move $17,$18", "addiu $21,$2,%lo(D_001FE1A0+224)", "addiu $19,$3,%lo(D_0024A040)",
                "addu $2,$21,-224", "addu $22,$18,$2", "move $5,$19", "addu $4,$17,$21",
                "lw $4,196($22)", "addu $19,$19,1120"]):
        raise ValueError("unexpected listener traversal")
    rename(i, end, {"17": "22", "22": "21", "21": "19", "19": "17"})
    lines[j] = lines[i] + lines[j]
    lines[i], lines[i + 4] = lines[i + 4], ""

    i = ops.index("slt $20,$20,32")
    if not ops[i + 3].startswith("bne $20,$0,$L"):
        raise ValueError("unexpected attenuation cutoff")
    lines[i] = lines[i].replace("$20", "$2", 1)
    lines[i + 3] = lines[i + 3].replace("$20", "$2")
    i = ops.index("lw $6,20($23)")
    if (ops[i + 1:i + 5] != ["lw $2,16($23)", "", "", ""] or not ops[i + 5].startswith("beq $6,$2,$L")
            or ops[i + 8:i + 10] != ["jal randomIntMod_Metropolis", "subu $4,$6,$2"]):
        raise ValueError("unexpected pitch selection")
    rename(i, i + 10, {"6": "2", "2": "3"})
    lines[i + 5] = "\t.set\tnoreorder\n\t.set\tnomacro\n" + lines[i + 5] + "\tmove\t$6,$2\n\t.set\tmacro\n\t.set\treorder\n"

    i = ops.index("lbu $5,D_001D86F4")
    if ops[i:i + 11] != [
            "lbu $5,D_001D86F4", "lui $3,%hi(D_001FE1A0)", "addiu $2,$3,%lo(D_001FE1A0)",
            "li $3,-65536", "addu $4,$5,1", "addu $2,$18,$2", "sb $4,D_001D86F4",
            "ori $3,$3,0xffff", "sb $5,211($2)", "sw $6,212($2)", "sw $3,192($2)"]:
        raise ValueError("unexpected emitter serial")
    rename(i, i + 11, {"4": "5", "5": "4"})
    lines[i:i + 11] = [lines[i + n] for n in (1, 0, 2, 3, 5, 7, 4, 8, 9, 10, 6)]
    return "".join(lines)


def schedule_ee_beam_quads(source: str) -> str:
    """Schedule the two narrow strips and the wide pass. VU register swaps
    cover complete live ranges between the stack loads and their stores.
    """
    import re

    lines = source.splitlines(keepends=True)
    ops = [" ".join(x.partition("#")[0].split()) for x in lines]
    start = ops.index("lqc2 vf2,16($17)")
    loc = [i for i in range(start, len(lines)) if ops[i] and not ops[i].startswith(".")]
    block = [ops[i] for i in loc]
    if (source.count("jal\tvaFastDrawQuadReal_Metropolis") != 3 or
            [block[i] for i in (16, 24, 27, 48, 72, 76, 100, 131)] != [
                "jal vecScale_Metropolis", "jal vecCross_Metropolis", "jal vecNormalizeToLength_Metropolis",
                "jal vaFastDrawQuadReal_Metropolis", "jal vaFastDrawQuadReal_Metropolis",
                "jal vaSetupEffectTex_Metropolis", "jal vecNormalizeToLength_Metropolis",
                "jal vaFastDrawQuadReal_Metropolis"]):
        raise ValueError("unexpected beam calls")

    def order(first, indices, swap=()):
        if sorted(indices) != list(range(first, first + len(indices))):
            raise ValueError("incomplete beam schedule")
        chunk = []
        for i in indices:
            line = lines[loc[i]]
            if i in swap:
                line = re.sub("vf([12])", lambda m: "vf" + str(3 - int(m[1])), line)
            chunk.append(line)
        for j, line in enumerate(chunk, first):
            lines[loc[j]] = line

    if (block[:4] != ["lqc2 vf2,16($17)", "lw $2,24($16)", "lqc2 vf1,9120($2)", "sqc2 vf1,240($sp)"]
            or block[5:12] != ["lqc2 vf1,16($17)", "move $4,$18", "sqc2 vf1,208($sp)", "move $5,$18",
                               "lqc2 vf1,240($sp)", "vsub.xyz vf2,vf2,vf1", "sqc2 vf2,144($sp)"]
            or block[17:24] != ["lqc2 vf2,160($sp)", "move $5,$20", "lqc2 vf1,16($17)", "move $6,$18",
                                "vadd.xyz vf1,vf1,vf2", "move $4,$19", "sqc2 vf1,176($sp)"]):
        raise ValueError("unexpected beam camera or midpoint")
    order(0, [1, 0, 2, 4, 3, 6, 5, 8, 7, 9, 10, 11], range(12))
    order(17, [17, 19, 21, 20, 23, 18, 24, 22])
    lines[loc[23]] = "\t.set\tnoreorder\n\t.set\tnomacro\n" + lines[loc[23]]
    lines[loc[24]] += "\t.set\tmacro\n\t.set\treorder\n"

    edge = ["lqc2 vf1,16($17)", "lqc2 vf2,192($sp)", "vadd.xyz vf1,vf1,vf2", "lqc2 vf2,16($17)",
            "sqc2 vf1,0($sp)", "lqc2 vf1,192($sp)", "vsub.xyz vf2,vf2,vf1", "sqc2 vf2,16($sp)"]
    if ([block[i] for i in (29, 30, 31, 32, 33, 35, 37, 39)] != edge or block[102:110] != edge or
            [block[i] for i in (34, 36, 38)] != ["move $4,$sp", "move $6,$0", "move $5,$0"]):
        raise ValueError("unexpected beam edges")
    order(29, [30, 29, 31, 34, 32, 36, 33, 38, 35, 37, 39])

    if (block[73:76] != ["move $4,$sp", "li $6,1", "li $7,128"] or block[77] != "li $5,14" or
            block[79] != "li $3,16639" or block[81] != "move $4,$19" or
            block[84:87] != ["sw $3,72($sp)", "move $5,$4", "s.s $f1,108($sp)"] or
            block[89] != "sw $3,76($sp)" or block[101] != "s.s $f1,104($sp)"):
        raise ValueError("unexpected beam texture or colors")
    order(73, [74, 73, 77, 76, 75, 78, 81, 80, 79, 82, 83, 85, 86, 84, 87, 88, 90, 91, 93,
               92, 95, 94, 98, 96, 97, 99, 101, 100, 89])
    if block[110:119] != [
            "lqc2 vf1,16($17)", "sqc2 vf1,224($sp)", "move $4,$sp", "lqc2 vf1,224($sp)",
            "move $5,$0", "lqc2 vf2,160($sp)", "move $6,$0", "vadd.xyz vf2,vf1,vf2", "sqc2 vf2,176($sp)"]:
        raise ValueError("unexpected beam endpoint")
    order(102, [103, 102, 104, 112, 105, 114, 106, 116, 110, 111, 107, 108, 109, 113, 115, 117, 118],
          (113, 115, 117, 118))
    return "".join(lines)


def schedule_ee_mine_sparks(source: str) -> str:
    """Separate the two particle loops' counter and color live ranges.
    Recompute the stack position address at the call to avoid a spill.
    """
    import re

    lines = source.splitlines(keepends=True)
    ops = [" ".join(x.partition("#")[0].split()) for x in lines]
    first = ops.index("subu $sp,$sp,240")
    loc = [i for i in range(first, len(lines)) if ops[i] and not ops[i].startswith(".")]
    block = [ops[i] for i in loc]
    if (block[92] != "jal vaFastSinf_Metropolis" or block[121] != "jal vaPartType40SpawnMoveFrameCull_Metropolis"
            or block[216] != "jal vaPartType0fSpawnColorLerpMoveSpin_Metropolis"
            or block[123] != "bne $16,$0," + block[65][:-1] or block[218] != "bne $22,$0," + block[146][:-1]):
        raise ValueError("unexpected particle loop boundaries")

    def rename(i, regs):
        lines[loc[i]] = re.sub(r"\$(f?\d+)\b", lambda m: "$" + regs.get(m[1], m[1]), lines[loc[i]])

    def order(start, indices):
        if sorted(indices) != list(range(start, start + len(indices))):
            raise ValueError("incomplete particle schedule")
        temp = [lines[loc[i]] for i in indices]
        for i, line in enumerate(temp, start):
            lines[loc[i]] = line

    # Keep the mine pointer in s5 across both loops.
    uses = [i for i in range(219) if re.search(r"\$(21|23)\b", block[i])]
    if (uses != [2, 5, 14, 25, 32, 101, 139, 160, 187] or block[2] != "sd $23,152($sp)"
            or block[14] != "sd $21,136($sp)" or block[5] != "move $23,$4" or
            any(block[i] != "lq $2,16($23)" for i in (25, 32, 187))):
        raise ValueError("unexpected particle owner")
    order(2, [14, *range(3, 14), 15, 2])
    for i in (5, 25, 32, 101, 187):
        rename(i, {"23": "21"})
    if block[54:60] != ["move $16,$2", "ori $18,$18,0x6000", "ori $17,$17,0x6000",
                        "addu $19,$sp,48", "addu $20,$sp,64", "mov.s $f27,$f20"]:
        raise ValueError("unexpected particle constants")
    order(54, [60, 54, 61, 59, 62, 58, 63, 57, 55, 56])

    # Compute the height in f1 after the timestep multiply consumes f1.
    if (block[99:111] != [
            "s.s $f0,68($sp)", "mov.s $f12,$f22", "lqc2 vf2,16($23)", "l.s $f1,56($sp)",
            "mul.s $f21,$f21,$f2", "s.s $f23,72($sp)", "lqc2 vf1,64($sp)", "add.s $f0,$f24,$f27",
            "vadd.xyz vf1,vf1,vf2", "sub.s $f1,$f1,$f21", "sqc2 vf1,64($sp)", "s.s $f0,72($sp)"]
            or block[112] != "s.s $f1,56($sp)" or block[120] != "li $9,1" or block[122] != "mov.s $f13,$f24"):
        raise ValueError("unexpected particle position")
    for i in (102, 106, 108, 110, 112):
        rename(i, {"f0": "f1", "f1": "f0"})
    order(94, [95, 104, 94, 101, 96, 100, 99, 97, 105, 106, 107, 98, 109, 103, 102, 110, 108])
    order(118, [122, 118, 119, 121, 120])

    if (block[127:141] != [
            "li $3,96", "li $2,127", "li $4,2130706432", "sll $2,$2,16", "sll $3,$3,8",
            "or $2,$2,$4", "li $19,4128768", "or $20,$2,$3", "lui $4,%hi(D_00292FD8)",
            "addu $2,$sp,48", "addiu $fp,$4,%lo(D_00292FD8)", "ori $19,$19,0x3000", "li $21,48",
            "addu $18,$sp,64"] or block[144] != "sw $2,84($sp)" or block[208] != "lw $4,84($sp)"
            or source.count("84($sp)") - source.count("184($sp)") != 2
            or block[150] != "addu $22,$22,-1" or block[154] != "ori $5,$20,0x60"
            or block[160] != "or $5,$19,$21" or block[212] != "mov.s $f12,$f20"):
        raise ValueError("unexpected spark spill or colors")
    # Fold the alpha byte into green before combining with blue.
    rename(132, {"2": "3"})
    for i in (133, 134, 138, 139, 150, 154, 160, 218):
        rename(i, {"19": "20", "20": "23", "21": "22", "22": "19"})
    for i in (135, 137):
        rename(i, {"4": "2"})
    lines[loc[208]] = lines[loc[136]].replace("$2,", "$4,")
    lines[loc[136]] = "\tmove\t$19,$22\n"
    lines[loc[144]] = ""
    order(128, [129, 131, 128, 130, 132, 134, 133, 135, 136, 141, 137, 143, 142, 138, 145, 140, 139, 144])
    order(208, [209, 212, 210, 211, 213, 208])
    return "".join(lines)


def schedule_ee_anim_texture(source: str) -> str:
    """Keep the page cursor in a3 and use a1 for width and the next cursor."""
    import re

    lines = source.splitlines(keepends=True)
    ops = [" ".join(x.partition("#")[0].split()) for x in lines]
    first = ops.index("lui $2,%hi(D_00259C80)")
    if ops[first + 1:first + 4] != ["li $21,-1", "addiu $14,$2,%lo(D_00259C80)", "li $13,1"]:
        raise ValueError("unexpected transfer table setup")
    lines[first + 1], lines[first + 3] = lines[first + 3], lines[first + 1]

    first = ops.index("lw $5,D_00240470")
    last = ops.index("sw $5,D_00240470")
    if [op for op in ops[first:last] if re.search(r"\$[57]\b", op)] != [
            "lw $5,D_00240470", "lh $7,12($8)", "sra $11,$5,8", "addu $5,$5,1024",
            "addu $2,$7,-6", "sra $12,$5,8", "addu $7,$7,$4", "sll $7,$13,$7", "addu $5,$5,$7"]:
        raise ValueError("unexpected texture stride")
    for i in range(first, last):
        lines[i] = re.sub(r"\$([57])\b", lambda m: "$7" if m[1] == "5" else "$5", lines[i])
    lines[last - 2] = lines[last - 2].replace("addu\t$7,", "addu\t$5,")
    if " ".join(lines[last - 2].split()) != "addu $5,$7,$5":
        raise ValueError("unexpected texture allocation")
    i = ops.index("dsra $3,$3,22")
    if ops[i:i + 8] != ["dsra $3,$3,22", "", "", "sra $12,$5,8", "sll $2,$13,$2",
                        "or $3,$3,$25", "lh $4,14($8)", "dsll $2,$2,14"]:
        raise ValueError("unexpected texture packing")
    lines[i:i + 8] = [lines[i + j] for j in (3, 1, 2, 4, 0, 6, 7, 5)]
    return "".join(lines)


def schedule_ee_record_points(source: str) -> str:
    """Load the first vector early and finish the second stack copy after
    the divide. The jitter addition is independent of the loop comparison.
    """
    lines = source.splitlines(keepends=True)
    ops = [" ".join(x.partition("#")[0].split()) for x in lines]
    loc = [i for i, op in enumerate(ops) if op]
    def shuffle(first, expected, indices):
        i = loc.index(ops.index(first))
        region = loc[i:i + len(expected)]
        if [ops[j] for j in region] != expected or sorted(indices) != list(range(len(region))):
            raise ValueError("unexpected visual record loop")
        temp = [lines[region[j]] for j in indices]
        for j, line in zip(region, temp):
            lines[j] = line

    shuffle("lq $2,0($16)", [
        "lq $2,0($16)", "lqc2 vf1,48($16)", "lq $3,16($16)", "mtc1 $18,$f12", "cvt.s.w $f12,$f12",
        "sq $2,400($sp)", "move $4,$17", "sq $3,416($sp)", "addu $5,$16,32", "sqc2 vf1,448($sp)",
        "nop", "nop", "div.s $f12,$f12,$f22", "lqc2 vf1,400($sp)", "addu $6,$16,48", "lqc2 vf2,32($16)"],
        [0, 15, 2, 3, 4, 5, 6, 1, 8, 9, 10, 11, 12, 7, 14, 13])
    shuffle("lqc2 vf2,0($17)", ["lqc2 vf2,0($17)", "slt $2,$18,24", "lqc2 vf1,432($sp)",
                                "vadd.xyz vf2,vf2,vf1", "sqc2 vf2,0($17)"], [0, 2, 3, 1, 4])
    return "".join(lines)


def schedule_ee_reverse_pair(source: str) -> str:
    """Reuse the loaded pointer register for the reverse scan after testing
    the last entry. Keep the indexed load outside the first branch slot.
    """
    lines = source.splitlines(keepends=True)
    ops = [" ".join(x.partition("#")[0].split()) for x in lines]
    i = ops.index("la $6,D_00248780+4")
    j = ops.index("addu $5,$5,-1")
    if (ops[i + 1:i + 7] != ["addu $2,$2,1", "sb $2,127($4)", "lw $3,D_00248780+4",
                              "", ".set noreorder", ".set nomacro"] or
            not ops[i + 7].startswith("beq $4,$3,$L") or ops[i + 8:j] != [
                "li $5,1", ".set macro", ".set reorder", ""] or
            [op for op in ops[j:] if "$6" in op or "$3," in op and not op.startswith("j ")] != [
                "addu $6,$6,-4", "lw $2,0($6)"]):
        raise ValueError("unexpected reverse pair loop")
    lines[j] = lines[i].replace("$6,", "$3,") + lines[j]
    lines[i] = ""
    for k in range(j + 1, len(lines)):
        lines[k] = lines[k].replace("$6", "$3")
    return "".join(lines)


def schedule_ee_impact_burst(source: str) -> str:
    """Interleave the burst argument stores with the immediate loads.
    Validate the reaching definition of each outgoing stack argument.
    """
    import re

    lines = source.splitlines(keepends=True)
    ops = [" ".join(x.partition("#")[0].split()) for x in lines]
    first = ops.index("subu $sp,$sp,288")
    loc = [i for i in range(first, len(lines)) if ops[i] and not ops[i].startswith(".")]
    block = [ops[i] for i in loc]
    if block[25:27] != ["addu $17,$16,16", "lqc2 vf1,0($19)"] or block[56:65] != [
            "li $2,2", "lui $20,%hi(D_0025BA20)", "sb $2,32($16)", "addiu $20,$20,%lo(D_0025BA20)",
            "li.s $f12,5.00000000000000000000e-1", "lq $3,0($20)", "move $4,$17", "move $5,$17", "sq $3,16($16)"]:
        raise ValueError("unexpected impact setup")
    lines[loc[25]], lines[loc[26]] = lines[loc[26]], lines[loc[25]]
    for i in (56, 58):
        lines[loc[i]] = lines[loc[i]].replace("$2,", "$5,")
    lines[loc[57]] = lines[loc[57]].replace("$20,", "$2,")
    lines[loc[59]] = lines[loc[59]].replace(",$20,", ",$2,")
    for start, order in [
            (56, [57, 56, 59, 60, 61, 62, 58, 64, 63]),
            (108, [109, 110, 108, 111, 112, 113, 116, 115, 117, 119, 114, 121, 134, 123, 136,
                   125, 118, 127, 120, 129, 122, 131, 124, 133, 126, 128, 130, 132, 135])]:
        if sorted(order) != list(range(start, start + len(order))):
            raise ValueError("incomplete impact schedule")
        if start == 108:
            def arguments(indices):
                values = {}
                stores = {}
                for i in indices:
                    op, args = block[i].split()
                    reg, *rest = args.split(",")
                    if op == "sw":
                        if rest[0] in stores or not rest[0].endswith("($sp)"):
                            raise ValueError("unexpected burst store")
                        stores[rest[0]] = values.get(reg, reg)
                    elif op in ("li", "li.s", "ori", "addu", "move", "mov.s"):
                        values[reg] = (i, tuple(values.get(r, r) for r in rest))
                    else:
                        raise ValueError("unexpected burst argument")
                return values, stores
            if block[145] != "jal sharedEffectBurstCreate_Metropolis" or arguments(order) != arguments(sorted(order)):
                raise ValueError("burst arguments changed")
        tmp = [lines[loc[j]] for j in order]
        for j, line in enumerate(tmp, start):
            lines[loc[j]] = line
    return "".join(lines)


def schedule_ee_team_beam(source: str) -> str:
    """Schedule the three tint channels, UV loop and two billboard passes."""
    import re

    lines = source.splitlines(keepends=True)
    ops = [" ".join(line.partition("#")[0].split()) for line in lines]
    loc = [i for i, op in enumerate(ops) if op and not op.startswith(".") and not op.endswith(":")]
    block = [ops[i] for i in loc]
    if len(block) != 247:
        raise ValueError("unexpected team beam length")

    def check(first, expected):
        if block[first:first + len(expected)] != expected:
            raise ValueError("unexpected beam operations at %d" % first)

    def shuffle(first, order):
        if sorted(order) != list(range(first, first + len(order))):
            raise ValueError("incomplete team beam permutation")
        block[first:first + len(order)] = [block[i] for i in order]

    def rename(indices, regs):
        for i in indices:
            block[i] = re.sub(r"\$f?\d+\b", lambda m: regs.get(m[0], m[0]), block[i])

    check(1, ["lw $3,D_0034F4EC"])
    check(6, ["li $4,-1"])
    check(16, ["addu $3,$3,$2", "move $2,$3", "lw $6,136($3)"])
    check(20, ["lw $7,232($2)", "li $17,255", "li $21,255"])
    check(24, ["li $20,255"])
    if not block[19].startswith("bne $6,$4,"):
        raise ValueError("unexpected team test")
    # Split the absolute slot load around the callee saves.
    symbol = block[1].split(",")[1]
    block[1] = block[6].replace("$4", "$5")
    block[6] = "lui $4,%%hi(%s)" % symbol
    block[13] += "\n\tlw $3,%%lo(%s)($4)" % symbol
    block[16] = block[16].replace("$3,", "$4,", 1)
    rename([17, 18, 20], {"$2": "$3", "$3": "$4"})
    rename([19], {"$4": "$5"})

    check(31, ["lui $4,%hi(D_00246448)", "addu $2,$2,$6", "lui $3,%hi(D_0024644A)"])
    check(40, ["lbu $6,0($4)", "lui $5,%hi(D_00246449)"])
    check(47, ["lbu $5,0($2)", "mtc1 $4,$f1"])
    check(80, ["andi $20,$2,0x00ff", "andi $17,$3,0x00ff", "andi $21,$4,0x00ff"])
    rename(range(40, 55), {"$5": "$6", "$6": "$5"})
    shuffle(31, [31, 34, 32, 33, 35, 36, 38, 39, 37, 40, 42, 41, 44, 43, 45, 47, 46,
                 48, 49, 52, 50, 51, 53, 54])
    rename([22, 24, 80, 82, 89, 91], {"$20": "$21", "$21": "$19"})
    check(89, ["sll $4,$21,16", "li $2,1073741824", "sll $3,$19,8"])
    check(94, ["move $20,$3"])
    check(104, ["addu $5,$sp,160", "s.s $f0,104($sp)", "addu $6,$sp,176", "s.s $f1,108($sp)",
                "move $22,$4"])
    # Issue green first. Keep blue in s3, green in s6 and the side vector in s4.
    rename([89, 91], {"$4": "$3", "$3": "$4"})
    rename([94, 196, 197], {"$20": "$19"})
    rename([102, 151, 162, 164, 200], {"$19": "$20"})
    rename(range(95, 119), {"$f0": "$f1", "$f1": "$f0"})
    rename(range(104, 130), {"$5": "$7", "$7": "$5", "$8": "$4"})
    shuffle(89, [91, 90, 89, 92, 93, 94, 95, 96, 97, 98, 99, 108, 100, 102, 101, 104, 103,
                 106, 107, 110, 117, 112, 109, 111, 113, 114, 115, 116, 118, 105])

    check(139, ["lq $2,16($18)", "li.s $f0,5.00000000000000000000e2", "sq $2,144($sp)"])
    check(145, ["li $4,1120", "lw $2,D_00241298", "lui $3,%hi(D_0024A040)",
                "addiu $3,$3,%lo(D_0024A040)", "lqc2 vf2,16($18)", "mult $2,$2,$4"])
    rename([139, 141], {"$2": "$3"})
    rename([145, 147, 148, 150, 152], {"$4": "$5", "$3": "$4"})
    block[149] += "\n\tmove $5,$7"
    shuffle(139, [139, 145, 146, 147, 141, 148, 140, 150, 149, 142, 143, 144, 152, 153, 151])
    check(194, ["li.s $f0,1.00000000000000000000e0", "movn $3,$23,$4", "or $2,$19,$2", "or $6,$19,$22"])
    shuffle(194, [195, 194, 197, 196])
    shuffle(202, [203, 204, 207, 202, 205, 206])
    for i in (165, 216):
        check(i, ["lqc2 vf1,16($18)", "lqc2 vf2,192($sp)", "vadd.xyz vf1,vf1,vf2",
                  "lqc2 vf2,16($18)", "sqc2 vf1,0($sp)", "move $4,$sp", "lqc2 vf1,192($sp)",
                  "move $5,$0", "vsub.xyz vf2,vf2,vf1", "move $6,$0"])
        shuffle(i, [i + j for j in (1, 0, 2, 5, 3, 7, 4, 9, 6, 8)])
    for i, op in zip(loc, block):
        lines[i] = "\t" + op + "\n"
    return "".join(lines)


def schedule_ee_sphere_result(source: str) -> str:
    """Use signed immediates for the Boolean pair. Neither can overflow."""
    lines = source.splitlines(keepends=True)
    ops = [" ".join(line.partition("#")[0].split()) for line in lines]
    loc = [i for i, op in enumerate(ops) if op and not op.startswith(".set")]
    code = [ops[i] for i in loc]
    j = code.index("qmfc2 $4,vf1")
    if (code[j + 1:j + 3] != ["dsll $4,$4,32", ".p2align 3"] or
            not code[j + 3].startswith("bgtz $4,$L") or
            code[j + 4:j + 7] != ["move $2,$0", "li $2,1", ".p2align 3"] or
            code[j + 7] != code[j + 3].split(",")[1] + ":" or code[j + 8] != "j $31" or
            code.count("qmfc2 $4,vf1") != 1):
        raise ValueError("unexpected sphere comparison or delay slot")
    for offset, value in ((4, "0"), (5, "1")):
        lines[loc[j + offset]] = "\taddi\t$2,$0," + value + "\n"
    return "".join(lines)


def schedule_ee_wrap_pi(source: str) -> str:
    """Overlap the two constant loads and test the original angle in the
    first branch delay slot. Both paths use that second comparison.
    """
    import struct

    lines = source.splitlines(keepends=True)
    ops = [" ".join(line.partition("#")[0].split()) for line in lines]
    loc = [i for i, op in enumerate(ops) if op and not op.startswith(".") and not op.endswith(":")]
    code = [ops[i] for i in loc]
    if (len(code) != 13 or code[0] not in ("add.s $f0,$f12,$f13", "sub.s $f0,$f12,$f13") or
            not code[1].startswith("li.s $f14,") or not code[2].startswith("li.s $f15,") or
            code[3] != "c.lt.s $f0,$f14" or not code[4].startswith("bc1t $L") or
            code[5:9] != ["mov.s $f1,$f0", "sub.s $f0,$f0,$f14", "sub.s $f0,$f0,$f14", "c.lt.s $f1,$f15"] or
            not code[9].startswith("bc1f $L") or code[10:] != ["add.s $f0,$f0,$f14"] * 2 + ["j $31"] or
            ops[loc[8] - 1] != code[4].split()[1] + ":" or ops[loc[12] - 1] != code[9].split()[1] + ":"):
        raise ValueError("unexpected angle comparison sequence")
    bits = [struct.unpack("<I", struct.pack("<f", float(op.split(",")[1])))[0] for op in code[1:3]]
    if bits != [0x40490FDB, 0xC0490FDB]:
        raise ValueError("unexpected angle bounds")
    high, low, transfer = [], [], []
    for op, value, reg in zip(code[1:3], bits, ("$1", "$2")):
        high.append("lui %s,%d" % (reg, value >> 16))
        low.append("ori %s,%s,%d" % (reg, reg, value & 65535))
        transfer.append("mtc1 %s,%s" % (reg, op.split()[1].split(",")[0]))
    lines[loc[1]] = "\t.set noreorder\n\t.set noat\n\t" + "\n\t".join(high + low + transfer[:1]) + "\n"
    lines[loc[2]] = lines[loc[3]]
    lines[loc[3]] = "\t" + transfer[1] + "\n\t.set at\n"
    lines[loc[5]] = lines[loc[8]].replace("$f1,", "$f0,")
    lines[loc[8]] = ""
    return "".join(lines)


def schedule_ee_phase_particle(source: str) -> str:
    """Prepare the force pointer before position, then overlap the two
    scale conversions with the direction and packed-color loads.
    """
    lines = source.splitlines(keepends=True)
    ops = [" ".join(line.partition("#")[0].split()) for line in lines]
    def permute(first, expected, order):
        start = ops.index(first)
        if ops.count(first) != 1 or ops[start:start + len(expected)] != expected or sorted(order) != list(range(len(expected))):
            raise ValueError("unexpected phase particle setup")
        lines[start:start + len(order)] = [lines[start + i] for i in order]

    permute("addu $4,$17,16", ["addu $4,$17,16", "sd $19,88($sp)", "addu $18,$17,32",
                              "sd $20,96($sp)", "addu $8,$17,48"], [4, 1, 2, 3, 0])
    permute("l.s $f6,8($8)", ["l.s $f6,8($8)", "mul.s $f24,$f1,$f0", "mul.s $f23,$f2,$f0",
                             "lbu $6,13($18)", "mul.s $f5,$f5,$f0", "sll $2,$16,16",
                             "mul.s $f4,$f4,$f0"], [4, 0, 6, 3, 1, 5, 2])
    return "".join(lines)


def schedule_ee_gif_pages(source: str) -> str:
    """Hold the current page in a0 on both exits from the age loop."""
    import re

    lines = source.splitlines(keepends=True)
    ops = [" ".join(line.partition("#")[0].split()) for line in lines]
    loc = [i for i, op in enumerate(ops) if op and not op.startswith(".") and not op.endswith(":")]
    code = [ops[i] for i in loc]
    if (len(code) != 58 or code[4:9] != ["lw $5,D_00248080", "addu $2,$2,16", "sd $31,0($sp)",
                                       "sw $3,D_00240470", "sw $2,D_00249150"] or
            code[22:24] != ["lw $3,D_00248378", "lw $2,68($3)"] or not code[24].startswith("blez $2,") or
            code[25:35] != ["move $4,$0", "lui $2,%hi(D_001FC5D0)", "lw $6,D_00248384",
                            "addiu $7,$2,%lo(D_001FC5D0)", "lw $3,4($7)", "sll $2,$4,3",
                            "addu $5,$2,$6", "sra $3,$3,8", "lhu $2,4($5)", "slt $2,$2,$3"] or
            code[36:41] != ["sh $0,4($5)", "addu $4,$4,1", "lw $3,D_00248378", "lw $2,68($3)",
                            "slt $2,$4,$2"] or not code[41].startswith("bne $2,$0,") or
            code[42] != "lw $2,36($3)" or code[45:49] != ["lw $5,D_00248388", "sll $2,$4,3",
                                                          "addu $2,$2,$5", "addu $4,$4,1"]):
        raise ValueError("unexpected GIF page loops")
    def rename(indices, regs):
        for i in indices:
            code[i] = re.sub(r"\$\d+\b", lambda m: regs.get(m[0], m[0]), code[i])

    rename([22, 23, 24], {"$3": "$2", "$2": "$3"})
    rename([25, 27, 30, 31, 33, 36, 37, 40], {"$4": "$6", "$6": "$5", "$5": "$4", "$2": "$2"})
    code[30] = code[30].replace("$2,", "$4,")
    code[31] = code[31].replace("$2,", "$4,")
    rename([42], {"$3": "$4"})
    rename([45, 47], {"$5": "$3"})
    for a, b in [(4, 5), (7, 8), (27, 28), (29, 30), (32, 33), (37, 38), (47, 48)]:
        code[a], code[b] = code[b], code[a]
    code[22] += "\n\t" + code[25]
    code[25] = "move $4,$2"
    code[41] = ".set noreorder\n\t" + code[41] + "\n\tmove $4,$3\n\t.set reorder"
    for i, op in zip(loc, code):
        lines[i] = "\t" + op.replace(" ", "\t", 1) + "\n"
    # Reload the entry arrays on each iteration, including the first.
    for branch, load in [(41, 28), (53, 45)]:
        label = ops[loc[branch]].split(",")[-1] + ":"
        pos = ops.index(label)
        if ops[pos - 1] != ".p2align 3" or loc[load] + 2 != pos:
            raise ValueError("unexpected GIF page loop header")
        lines[pos - 2:pos + 1] = [lines[pos - 1], lines[pos], lines[pos - 2]]
    return "".join(line for line in lines if line.strip() not in ("#APP", "#NO_APP"))


def schedule_ee_chain_projection(source: str) -> str:
    """Reuse the camera high half across both VU loads. The last divide
    feeds integer conversion directly and needs no argument setup gap.
    """
    lines = source.splitlines(keepends=True)
    ops = [" ".join(x.partition("#")[0].split()) for x in lines]
    loc = [i for i, op in enumerate(ops) if op]
    code = [ops[i] for i in loc]
    i = code.index("addiu $16,$16,%lo(D_00249FC0)")
    j = code.index("div.s $f0,$f0,$f2")
    if (code.count("lui $16,%hi(D_00249FC0)") != 1 or code[i:].count("lqc2 vf2,0($16)") != 2 or
            code[i - 1:i + 7] != ["lqc2 vf1,16($4)", "addiu $16,$16,%lo(D_00249FC0)", "move $4,$sp",
                                   "lqc2 vf2,0($16)", "addu $17,$16,-128", "vsub.xyz vf1,vf1,vf2",
                                   "move $5,$sp", "sqc2 vf1,0($sp)"] or
            code[j - 2:j + 2] != ["mul.s $f0,$f0,$f1", "nop", "div.s $f0,$f0,$f2", "cvt.w.s $f1,$f0"]):
        raise ValueError("unexpected particle chain projection")
    k = code.index("lqc2 vf2,0($16)", i + 3)
    if code[k + 1:k + 3] != ["lqc2 vf1,16($18)", "addu $16,$sp,16"]:
        raise ValueError("unexpected camera base lifetime")
    for n in (i + 2, k):
        lines[loc[n]] = lines[loc[n]].replace(",0($16)", ",%lo(D_00249FC0)($16)")
    lines[loc[i]] = lines[loc[i]].replace("$16,$16,", "$17,$16,")
    lines[loc[i + 3]] = lines[loc[i + 3]].replace("$17,$16,", "$17,$17,")
    order = (2, 0, 4, 3, 6, 1, 5)
    temp = [lines[loc[i + n]] for n in order]
    for n, line in enumerate(temp):
        lines[loc[i + n]] = line
    lines[loc[j - 1]] = ""
    return "".join(lines)


def schedule_ee_particle_tint(source: str) -> str:
    """Issue green before blue, then allocate the packed and fractional
    components independently while the float conversions complete.
    """
    lines = source.splitlines(keepends=True)
    ops = [" ".join(x.partition("#")[0].split()) for x in lines]
    def reorder(first, expected, order, allocations):
        start = ops.index(first)
        if ops[start:start + len(expected)] != expected or sorted(order) != list(range(len(expected))):
            raise ValueError("unexpected particle tint operations")
        region = lines[start:start + len(expected)]
        for indices, old, new in allocations:
            for index in indices:
                if old not in region[index]:
                    raise ValueError("unexpected color register")
                region[index] = region[index].replace(old, new)
        lines[start:start + len(order)] = [region[i] for i in order]

    reorder("li.s $f0,6.55350000000000000000e4", [
        "li.s $f0,6.55350000000000000000e4", "mtc1 $2,$f1", "cvt.s.w $f1,$f1", "move $4,$3",
        "nop", "nop", "div.s $f7,$f3,$f0", "andi $3,$3,0x10", "nop", "nop", "div.s $f6,$f2,$f0",
        "nop", "nop", "div.s $f8,$f1,$f0"], [1, 2, 0, 3, 4, 5, 6, 7, 8, 9, 13, 11, 12, 10], [])
    reorder("mfc1 $4,$f0", [
        "mfc1 $4,$f0", "mul.s $f0,$f7,$f1", "mul.s $f6,$f6,$f1", "cvt.w.s $f3,$f4", "mfc1 $2,$f3",
        "andi $4,$4,0x00ff", "cvt.w.s $f3,$f5", "mfc1 $3,$f3", "sll $4,$4,8", "mul.s $f1,$f8,$f1",
        "cvt.w.s $f3,$f2", "mfc1 $5,$f3", "andi $2,$2,0x00ff", "cvt.w.s $f2,$f0", "mfc1 $6,$f2",
        "andi $3,$3,0x00ff", "cvt.w.s $f0,$f1", "mfc1 $7,$f0", "or $2,$2,$4", "cvt.w.s $f0,$f6",
        "mfc1 $8,$f0", "sll $3,$3,16", "sll $5,$5,24", "or $2,$2,$3", "sb $6,24($17)", "or $2,$2,$5",
        "sb $7,25($17)", "sb $8,26($17)"],
        [0, 2, 3, 4, 5, 1, 6, 7, 9, 8, *range(10, 24), 25, 24, 26, 27],
        [([0, 5, 8, 18], "$4", "$5"), ([11, 22, 25], "$5", "$4"), ([2], "$f6,", "$f3,"),
         ([2], "$f3,$f3", "$f3,$f6"), ([19], "$f6", "$f3"), ([3, 4], "$f3", "$f6"),
         ([6, 7, 10, 11], "$f3", "$f4")])
    return "".join(lines)


def schedule_ee_axis_fade(source: str) -> str:
    """Swap the preserved particle-data and axis pointers, retaining the
    original stack slots. Commit the position on both sides of the axis test.
    """
    import re

    lines = source.splitlines(keepends=True)
    ops = [" ".join(line.partition("#")[0].split()) for line in lines]
    loc = [i for i, op in enumerate(ops) if op]
    code = [ops[i] for i in loc]
    i = code.index("lqc2 vf1,16($18)")
    j = code.index("lw $3,D_00242B3C")
    if (code.count("lw $3,D_00242B3C") != 1 or
            code[i:i + 6] != ["lqc2 vf1,16($18)", "l.s $f0,12($18)", "add.s $f0,$f0,$f2",
                              "s.s $f0,12($18)", "lqc2 vf2,0($17)", "l.s $f0,0($17)"] or
            code[j - 2:j] != ["lq $2,0($sp)", "sq $2,16($18)"] or
            not code[j + 3].startswith("beq $3,$0,") or
            code[j + 4:j + 7] != ["addu $16,$sp,16", ".set macro", ".set reorder"] or
            code.count("addu $17,$18,32") != 1 or code.count("ld $16,32($sp)") != 2):
        raise ValueError("unexpected particle axis setup")
    for index, op in enumerate(ops):
        if not op.startswith(("sd ", "ld ")):
            lines[index] = re.sub(r"\$(16|17)\b", lambda m: "$17" if m[1] == "16" else "$16", lines[index])
    pending = lines[loc[i]]
    for n in range(3):
        lines[loc[i + n]] = lines[loc[i + n + 1]].replace("$f0", "$f1")
    lines[loc[i + 3]] = pending
    lines[loc[j + 6]] += lines[loc[j + 4]]
    lines[loc[j + 4]] = lines[loc[j - 1]]
    lines[loc[j - 1]] = ""
    return "".join(lines)


def schedule_ee_sphere_fade(source: str) -> str:
    """Keep yaw and pitch in separate saved registers. The alpha mask
    consumes the conversion result immediately on the EE.
    """
    import re

    lines = source.splitlines(keepends=True)
    ops = [" ".join(x.partition("#")[0].split()) for x in lines]
    loc = [i for i, op in enumerate(ops) if op]
    code = [ops[i] for i in loc]
    a = code.index("andi $19,$2,0x00ff")
    b = code.index("li.s $f22,1.74532923847436904907e-2")
    c = code.index("jal vecLength3_Metropolis")
    d = code.index("l.s $f14,D_001D7E68")
    if (code.count("andi $19,$2,0x00ff") != 1 or code[a - 1] != "mfc1 $2,$f1" or
            code[c + 1] != "mov.s $f24,$f0" or code[d + 1:d + 4] !=
            ["move $8,$2", "lw $4,16($18)", "mov.s $f12,$f23"]):
        raise ValueError("unexpected sphere fade setup")
    k = code.index("l.s $f21,D_001D7E6C")
    v = code.index("addu $16,$sp,16", k)
    if (not b < k < c < v < d or code[k - 1] != "mtc1 $0,$f23" or
            code[v + 1:v + 4] != ["mov.s $f14,$f0", "mov.s $f12,$f21", "mov.s $f13,$f24"] or
            any(re.search(r"\$16\b", op) for op in code[k:v])):
        raise ValueError("unexpected sphere velocity lifetime")
    lines[loc[a - 1]] = "\t.set noreorder\n" + lines[loc[a - 1]]
    lines[loc[a]] += "\t.set reorder\n"
    for index in range(b, d + 4):
        regs = {"22": "23", "23": "24", "24": "20" if index < c else "22"}
        n = loc[index]
        lines[n] = re.sub(r"\$f(22|23|24)\b", lambda m: "$f" + regs[m[1]], lines[n])
    lines[loc[k]] += lines[loc[v]]
    lines[loc[v]] = ""
    lines[loc[d + 1]:loc[d + 4]] = [lines[loc[d + j]] for j in (3, 2, 1)]
    return "".join(lines)


def schedule_ee_axis_opacity(source: str) -> str:
    """Fold camera relocations into the two vector reads. Reuse v0
    for the mask on the absolute opacity branch after its mode test.
    """
    import re

    lines = source.splitlines(keepends=True)
    ops = [" ".join(line.partition("#")[0].split()) for line in lines]
    loc = [i for i, op in enumerate(ops) if op]
    code = [ops[i] for i in loc]
    i = code.index("addiu $5,$5,%lo(D_00249FC0)")
    j = code.index("addiu $2,$2,%lo(D_00249FC0)")
    k = code.index("li $3,16711680")
    m = code.index("li.s $f0,2.55000000000000000000e2")
    if (code.count("li $3,16711680") != 1 or
            code[i:i + 4] != ["addiu $5,$5,%lo(D_00249FC0)", "addu $4,$sp,16", "lqc2 vf2,0($5)",
                              "vsub.xyz vf1,vf1,vf2"] or
            code[j:j + 7] != ["addiu $2,$2,%lo(D_00249FC0)", "li.s $f20,1.00000000000000000000e0",
                              "lqc2 vf2,0($2)", "addu $16,$sp,16", "vsub.xyz vf1,vf1,vf2", "move $4,$16",
                              "sqc2 vf1,16($sp)"] or
            code[k - 1] != "beq $2,$0," + code[m - 1].rstrip(":") or
            code[m + 1:m + 9] != ["lw $4,4($17)", "ori $3,$3,0xffff", "mul.s $f0,$f3,$f0", "and $4,$4,$3",
                                   "cvt.w.s $f1,$f0", "mfc1 $2,$f1", "sll $2,$2,24", "or $4,$4,$2"]):
        raise ValueError("unexpected particle view or opacity calculation")
    lines[loc[i + 2]] = lines[loc[i + 2]].replace(",0($5)", ",%lo(D_00249FC0)($5)")
    lines[loc[i]], lines[loc[i + 2]] = lines[loc[i + 2]], lines[loc[i]]
    lines[loc[j]] = lines[loc[j + 2]].replace(",0($2)", ",%lo(D_00249FC0)($2)")
    lines[loc[j + 2]] = ""
    lines[loc[j + 5]], lines[loc[j + 6]] = lines[loc[j + 6]], lines[loc[j + 5]]
    for n in (k, m + 2, m + 4, m + 6, m + 7, m + 8):
        lines[loc[n]] = re.sub(r"\$([23])\b", lambda x: "$2" if x[1] == "3" else "$3", lines[loc[n]])
    return "".join(lines)


def schedule_ee_texture_fade(source: str) -> str:
    """Issue the texture byte before the fade counter. The dependent
    opacity divisions use no extra idle slots in either update.
    """
    lines = source.splitlines(keepends=True)
    ops = [" ".join(x.partition("#")[0].split()) for x in lines]
    divs = [i for i, op in enumerate(ops) if op.startswith("div.s ")]
    loads = [i for i, op in enumerate(ops) if op in
             ("lw $4,%lo(D_00293120)($2)", "lw $4,%lo(D_00293008)($2)")]
    if len(loads) != 1 or len(divs) != 5:
        raise ValueError("unexpected frame or division count")
    i = loads[0]
    j = divs[2]
    if (ops[i - 1] != "lh $6,22($16)" or ops[i + 1:i + 4] !=
            ["move $19,$0", "lbu $3,2($17)", "lbu $5,0($4)"] or
            ops[j - 3:j + 5] != ["li.s $f1,1.00000000000000000000e0",
                                  "nop", "nop", "div.s $f0,$f0,$f2",
                                  "add.s $f0,$f0,$f1", "nop", "nop",
                                  "div.s $f3,$f3,$f0"]):
        raise ValueError("unexpected texture or fade sequence")
    lines[i - 1], lines[i + 2] = lines[i + 2], lines[i - 1]
    del lines[j + 2:j + 4]
    del lines[j - 2:j]
    return "".join(lines)


def schedule_ee_texture_reflect(source: str) -> str:
    """Issue the VU contact offset before the size check. Keep the
    dependent size and fade divides next to their input arithmetic.
    """
    lines = source.splitlines(keepends=True)
    ops = [" ".join(x.partition("#")[0].split()) for x in lines]
    loc = [i for i, op in enumerate(ops) if op]
    code = [ops[i] for i in loc]
    divs = [i for i, op in enumerate(code) if op.startswith("div.s ")]
    i = code.index("lw $4,%lo(D_00293008)($2)")
    k = code.index("lqc2 vf1,-32($16)") - 2
    if (len(divs) != 7 or code[i - 1:i + 4] !=
            ["lh $6,22($18)", "lw $4,%lo(D_00293008)($2)", "move $17,$0",
             "lbu $3,2($19)", "lbu $5,0($4)"] or code[k:k + 7] !=
            ["l.s $f1,12($19)", "li.s $f0,2.00000000000000000000e5",
             "lqc2 vf1,-32($16)", "lqc2 vf2,80($sp)", "c.lt.s $f1,$f0",
             "vadd.xyz vf1,vf1,vf2", "sqc2 vf1,16($19)"]):
        raise ValueError("unexpected contact offset or frame selection")
    for j, sub, div in [(divs[1], "sub.s $f0,$f0,$f2", "div.s $f0,$f0,$f6"),
                        (divs[2], "sub.s $f0,$f0,$f1", "div.s $f0,$f0,$f5"),
                        (divs[4], "li.s $f1,1.00000000000000000000e0", "div.s $f0,$f0,$f2"),
                        (divs[5], "add.s $f0,$f0,$f1", "div.s $f3,$f3,$f0")]:
        if code[j - 3:j + 1] != [sub, "nop", "nop", div]:
            raise ValueError("unexpected size or fade division")
        lines[loc[j - 2]] = lines[loc[j - 1]] = ""
    lines[loc[i - 1]], lines[loc[i + 2]] = lines[loc[i + 2]], lines[loc[i - 1]]
    block = [lines[loc[k + n]] for n in (2, 3, 5, 1, 6, 0, 4)]
    for n, line in enumerate(block):
        lines[loc[k + n]] = line
    return "".join(lines)


def schedule_ee_drift_children(source: str) -> str:
    """Match the loop setup and issue the scale load ahead of the
    child flags. The curve and late fade each omit two idle cycles.
    """
    lines = source.splitlines(keepends=True)
    ops = [" ".join(x.partition("#")[0].split()) for x in lines]
    loc = [i for i, op in enumerate(ops) if op]
    code = [ops[i] for i in loc]
    a = code.index("addu $21,$19,16")
    b = code.index("jal vaPartType0bSpawn_Metropolis")
    if (code[a - 1] != "li $20,4" or code[a + 1] != ".p2align 3" or
            code[b - 6:b] != ["addu $10,$10,1", "lbu $11,25($18)", "move $4,$21",
                              "l.s $f12,28($18)", ".set noreorder", ".set nomacro"] or
            code.count("jal vaPartType0bSpawn_Metropolis") != 1):
        raise ValueError("unexpected child loop")
    for i, j in [(a - 1, a), (b - 5, b - 3)]:
        lines[loc[i]], lines[loc[j]] = lines[loc[j]], lines[loc[i]]
    for div, before, after in [
            ("div.s $f1,$f1,$f9", "add.s $f1,$f1,$f3", "mul.s $f5,$f1,$f5"),
            ("div.s $f12,$f12,$f0", "lw $5,16($18)", ".set noreorder")]:
        k = code.index(div)
        if code.count(div) != 1 or code[k - 3:k + 2] != [before, "nop", "nop", div, after]:
            raise ValueError("unexpected drift division")
        lines[loc[k - 1]] = lines[loc[k - 2]] = ""
    return "".join(lines)


def schedule_ee_busy_wait(source: str) -> str:
    """Select the EE trapping immediate in the existing delay slot.
    Even the final untaken branch performs this subtraction.
    """
    lines = source.splitlines(keepends=True)
    ops = [" ".join(line.partition("#")[0].split()) for line in lines]
    loc = [i for i, op in enumerate(ops) if op]
    code = [ops[i] for i in loc]
    k = code.index("addu $4,$4,-2")
    if (code.count("addu $4,$4,-2") != 1 or not code[k - 1].startswith("bgtz $4,$L") or
            code[k - 11:k - 9] != [".p2align 3", code[k - 1].split(",")[1] + ":"] or
            code[k - 9:k - 1] != ["nop"] * 6 + [".set noreorder", ".set nomacro"] or
            code[k + 1:k + 4] != [".set macro", ".set reorder", "j $31"]):
        raise ValueError("unexpected delay loop")
    lines[loc[k]] = "\taddi\t$4,$4,-2\n"
    return "".join(lines)


def schedule_ee_contact_bits(source: str) -> str:
    """Keep both address halves in AT and issue the mask after the load.
    Retail uses signed immediates for both small constants.
    """
    lines = source.splitlines(keepends=True)
    ops = [" ".join(line.partition("#")[0].split()) for line in lines]
    loc = [i for i, op in enumerate(ops) if op and not op.startswith(".set")]
    code = [ops[i] for i in loc]
    i = code.index("lui $2,%hi(D_0025BA00)")
    j = code.index("li $2,-1")
    if (code.count("li $2,-1") != 1 or code[i + 1] not in ("li $3,31", "li $3,96") or
            code[i + 2:i + 4] != ["addiu $1,$2,%lo(D_0025BA00)", "lw $2,28($1)"] or
            not code[i + 4].startswith("bltz $2,$L") or code[i + 5] != "and $2,$2,$3"):
        raise ValueError("unexpected packed contact load")
    mask = code[i + 1].split(",")[1]
    label = code[i + 4].split(",")[1]
    use = "beq $2,$3," + label if mask == "31" else "srl $2,$2,5"
    if code[i + 6:j] != [use, "j $31", ".p2align 2", label + ":", "j $31"]:
        raise ValueError("unexpected contact field or invalid result")
    lines[loc[i]] = lines[loc[i]].replace("$2", "$1", 1)
    lines[loc[i + 1]] = lines[loc[i + 2]].replace("$2", "$1", 1)
    lines[loc[i + 2]] = lines[loc[i + 3]]
    lines[loc[i + 3]] = "\taddi\t$3,$0," + mask + "\n"
    lines[loc[j]] = "\taddi\t$2,$0,-1\n"
    return "".join(lines)


def schedule_ee_viewport_quad(source: str) -> str:
    """Overlap the four independent VU vertex offsets with scalar UV
    generation. Track each floating register's definition across the
    permutation, including the two reused temporaries.
    """
    import re

    lines = source.splitlines(keepends=True)
    ops = [" ".join(line.partition("#")[0].split()) for line in lines]
    loc = [i for i, op in enumerate(ops) if op and not op.startswith((".set", ".p2align"))]
    code = [ops[i] for i in loc]
    a = code.index("move $4,$sp")
    b = code.index("lqc2 vf1,16($18)")
    c = code.index("jal vecNormalizeToLength_Metropolis")
    if (code.count("jal func_00477BE8") != 4 or code.count("jal vecCross_Metropolis") != 1 or
            code[a:a + 10] != ["move $4,$sp", "sd $3,112($sp)", "move $5,$17", "sw $2,64($sp)",
                                "move $6,$16", "sw $2,76($sp)", "sw $2,72($sp)", "sw $2,68($sp)",
                                "sd $20,120($sp)", "sq $7,144($sp)"] or
            code[b + 19:b + 31] != ["jal vecCross_Metropolis", "move $4,$20",
                                     "lui $2,%hi(D_0024A040)", "addiu $2,$2,%lo(D_0024A040)",
                                     "lqc2 vf1,0($2)", "lqc2 vf2,0($18)", "vsub.xyz vf1,vf1,vf2",
                                     "mtc1 $0,$f21", "sqc2 vf1,192($sp)", "move $4,$20",
                                     "jal vecDot3_Metropolis", "addu $5,$sp,192"] or
            code[c + 26] != "li.s $f20,5.00000000000000000000e-1" or
            code[c + 45] != "jal lerpFloat_Metropolis"):
        raise ValueError("unexpected viewport calls or camera base")
    if (code[b + 14:b + 19] != ["lqc2 vf2,240($sp)", "addu $20,$sp,176", "sqc2 vf2,160($sp)",
                                "move $5,$17", "move $6,$16"] or
            any("$f21" in op for op in code[a:b]) or c != b + 37):
        raise ValueError("unexpected cross-product inputs")
    raw = [lines[i] for i in loc]
    for i, j in enumerate((0, 8, 2, 1, 4, 3, 5, 6, 7)):
        lines[loc[a + i]] = raw[a + j]
    lines[loc[a + 11]] += raw[b + 26]

    def swap_vu(line):
        return re.sub(r"vf([12])", lambda m: "vf" + str(3 - int(m[1])), line)

    # Forward the second edge directly from its VU register to the cross call.
    edge = raw[b:b + 31]
    if (code[b:b + 6] != ["lqc2 vf1,16($18)", "sqc2 vf1,208($sp)", "lqc2 vf2,32($18)",
                          "sqc2 vf2,240($sp)", "lqc2 vf1,208($sp)", "lqc2 vf2,0($18)"] or
            code[b + 6:b + 12] != ["vsub.xyz vf1,vf1,vf2", "sqc2 vf1,224($sp)", "lqc2 vf2,240($sp)",
                               "lqc2 vf1,0($18)", "vsub.xyz vf2,vf2,vf1", "sqc2 vf2,240($sp)"] or
            code[b + 12:b + 14] != ["lqc2 vf1,224($sp)", "sqc2 vf1,144($sp)"]):
        raise ValueError("unexpected edge stores")
    for n in (4, 5, 6, 7):
        edge[n] = swap_vu(edge[n])
    edge[23] = edge[23].replace(",0($2)", ",%lo(D_0024A040)($2)")
    edge[14] = edge[22] = "\tnop\n"
    order = (0, 15, 1, 17, 5, 2, 3, 18, 4, 20, 6, 7, 9, 8, 10, 11, 12, 13, 16,
             19, 14, 21, 24, 23, 28, 25, 30, 27)
    for i, n in enumerate(order):
        lines[loc[b + i]] = edge[n]
    # Keep the dot product call and its idle slot inside noreorder.
    lines[loc[b + 28]] = ""
    lines[loc[b + 29]] = edge[29]
    lines[loc[b + 30]] = edge[22]
    lines[loc[c - 1]] += raw[c + 26]

    order = (3, 2, 16, 4, 18, 5, 20, 7, 21, 6, 23, 22, 24, 8, 25, 9, 27,
             11, 10, 29, 12, 31, 33, 13, 35, 28, 30, 14, 32, 15, 37, 17, 38,
             19, 39, 34, 40, 36, 42, 41, 44, 46, 45, 43)
    if sorted(order) != [n for n in range(2, 47) if n != 26]:
        raise ValueError("incomplete UV schedule")
    block = raw[c:c + 47]
    for n in (2, 3, 4, 5, 14, 15, 17, 19):
        block[n] = swap_vu(block[n])
    for i, (src, offset) in enumerate(((2, 0), (6, 16), (10, 32), (14, 48))):
        x, y = (1, 2) if i % 2 == 0 else (2, 1)
        k = src + 2 if i < 3 else 17
        j = k + 1 if i < 3 else 19
        if (code[c + src:c + src + 2] != [f"lqc2 vf{x},{offset}($sp)", f"lqc2 vf{y},176($sp)"] or
                code[c + k] != f"vadd.xyz vf{x},vf{x},vf{y}" or code[c + j] != f"sqc2 vf{x},{offset}($sp)"):
            raise ValueError("unexpected vertex translation")
    fp = re.compile(r"\$f(\d+)")
    before = {}
    uses = {}
    out = {16: 1, 18: 4, 20: 3, 21: 2, 23: 0, 22: 4, 24: 3, 25: 2, 27: 1,
           28: 0, 29: 4, 31: 3, 33: 2, 35: 1, 37: 4, 38: 3, 39: 1, 40: 2}
    for n, line in enumerate(block):
        regs = [int(x) for x in fp.findall(line)]
        if not regs:
            continue
        write = not code[c + n].startswith("s.s ")
        if any(x not in before for x in regs[int(write):]):
            raise ValueError("unexpected UV input")
        uses[n] = [before[x] for x in regs[int(write):]]
        if write:
            before[regs[0]] = n
            out.setdefault(n, regs[0])
        dest = [out[n]] if write else []
        chosen = iter(dest + [out[x] for x in uses[n]])
        block[n] = fp.sub(lambda _: "$f" + str(next(chosen)), line)
    live = {20: 26}
    for n in order:
        if any(live.get(out[x]) != x for x in uses.get(n, [])):
            raise ValueError("overwritten viewport parameter")
        if n in out:
            live[out[n]] = n
    for i, n in zip([i for i in range(2, 47) if i != 26], order):
        lines[loc[c + i]] = block[n]
    lines[loc[c + 26]] = ""
    return "".join(lines)


def schedule_ee_burst_fields(source: str) -> str:
    """Use v1 for the eight-entry limit while v0 copies the short
    arguments. Interleave the independent lifetime and radius stores.
    """
    lines = source.splitlines(keepends=True)
    ops = [" ".join(line.partition("#")[0].split()) for line in lines]
    loc = [i for i, op in enumerate(ops) if op]
    code = [ops[i] for i in loc]
    k = code.index("li $2,8")
    block = code[k:k + 64]
    if (code.count("li $2,8") != 1 or block[4] != "li $4,60" or
            block[30:37] != ["sh $2,62($19)", "sh $3,22($19)", "lw $2,132($sp)", "s.s $f2,0($19)",
                             "s.s $f1,4($19)", "sh $4,16($19)", "sh $2,60($19)"] or
            block[51:60] != ["lw $3,472($sp)", "s.s $f22,108($19)", "sw $3,92($19)",
                             "s.s $f23,104($19)", "lw $2,480($sp)", "sh $4,18($19)",
                             "s.s $f21,12($19)", "sw $fp,56($19)", "sw $2,96($19)"]):
        raise ValueError("unexpected burst field layout")
    for i, (src, dest) in enumerate(zip((88, 92, 96, 100, 104, 116, 108, 120, 124, 112, 128),
                                        (32, 36, 40, 44, 50, 28, 48, 26, 30, 24, 22))):
        store = "sw" if i < 4 else "sh"
        if (block[9 + i * 2] != f"lw $3,{src}($sp)" or
                block[10 + i * 2 + int(i == 10)] != f"{store} $3,{dest}($19)"):
            raise ValueError("unexpected burst argument copy")
    order = list(range(60))
    order[0], order[4] = 4, 0
    order[22:37] = [56, 33, 34, *range(22, 30), 31, 32, 30, 36]
    order[51:60] = [51, 53, 55, 52, 54, 57, 35, 58, 59]
    if sorted(order) != list(range(60)):
        raise ValueError("incomplete field schedule")
    data = [lines[loc[k + n]] for n in order]
    for i, n in enumerate(order):
        if n in (0, 30):
            data[i] = data[i].replace("$2,", "$3,")
        elif 9 <= n <= 31:
            data[i] = data[i].replace("$3,", "$2,")
        lines[loc[k + i]] = data[i]
    return "".join(lines)


def schedule_ee_lock_on_rings(source: str) -> str:
    """Move independent ring setup into the first transform slot,
    then overlap VU loads with the scalar spawn arguments.
    """
    import re

    lines = source.splitlines(keepends=True)
    ops = [" ".join(line.partition("#")[0].split()) for line in lines]
    loc = [i for i, op in enumerate(ops) if op and not op.startswith(".set")]
    code = [ops[i] for i in loc]
    i = code.index("jal vecTransformByMatrix3_Metropolis") + 1
    j = code.index("ori $18,$18,0x7f7f")
    if (code.count("jal vecTransformByMatrix3_Metropolis") != 1 or code[i:i + 5] != ["li $20,19", "mtc1 $0,$f20", "lqc2 vf2,16($17)",
                          "addu $6,$22,912", "lqc2 vf1,32($sp)"] or
            code[i - 3] != "li $18,813629440" or not i < j or
            any(re.search(r"\$(18|20)\b", op) for op in code[i + 1:j])):
        raise ValueError("unexpected ring count or tint")
    def permute(start, expected, order):
        if code[start:start + len(expected)] != expected or sorted(order) != list(range(len(expected))):
            raise ValueError("unexpected ring vector or spawn arguments")
        block = [lines[loc[start + k]] for k in order]
        for k, line in enumerate(block):
            lines[loc[start + k]] = line

    lines[loc[i]], lines[loc[j]] = lines[loc[j]], lines[loc[i]]
    lines[loc[i + 3]], lines[loc[i + 4]] = lines[loc[i + 4]], lines[loc[i + 3]]
    permute(code.index("sw $18,4($17)"),
            ["sw $18,4($17)", "s.s $f23,28($17)", "s.s $f22,44($17)", "sw $18,12($17)"], (3, 1, 2, 0))
    permute(code.index("mov.s $f21,$f20") - 1, ["li $20,19", "mov.s $f21,$f20"], (1, 0))
    permute(code.index("lqc2 vf1,96($sp)") - 1, ["lqc2 vf2,64($sp)", "lqc2 vf1,96($sp)"], (1, 0))
    permute(code.index("lqc2 vf1,80($sp)") - 1,
            ["li.s $f12,2.10000000000000000000e5", "lqc2 vf1,80($sp)", "lqc2 vf2,64($sp)",
             "lw $7,D_001DB9D8", "mul.s $f12,$f0,$f12", "vsub.xyz vf1,vf1,vf2",
             "lw $8,D_001DB9DC", "sqc2 vf1,80($sp)"], (1, 2, 0, 5, 7, 3, 4, 6))
    return "".join(lines)


def schedule_ee_state_burst(source: str) -> str:
    """Fold both camera relocations into VU loads. Hide the two vector
    subtractions behind scalar setup, keeping each spawn delay slot full.
    """
    lines = source.splitlines(keepends=True)
    ops = [" ".join(line.partition("#")[0].split()) for line in lines]
    loc = [i for i, op in enumerate(ops) if op and not op.startswith((".set", ".p2align"))]
    code = [ops[i] for i in loc]
    raw = [lines[i] for i in loc]
    a = code.index("jal vaFastArcTan_Metropolis")
    b = code.index("mul.s $f21,$f21,$f27", a + 35)
    c = code.index("lui $3,%hi(D_00249FC0)")
    d = code.index("mov.s $f13,$f30")
    if (code.count("jal vaFastArcTan_Metropolis") != 1 or
            code[a - 37:a - 34] != ["lui $2,%hi(D_00249FC0)", "sd $17,72($sp)", "addiu $2,$2,%lo(D_00249FC0)"] or
            code[a - 8:a - 1] != ["lqc2 vf1,0($2)", "lqc2 vf2,0($17)", "vsub.xyz vf1,vf1,vf2",
                                  "sw $8,48($sp)", "sqc2 vf1,16($sp)", "sw $9,52($sp)", "l.s $f12,16($sp)"] or
            code[a + 1] != "l.s $f13,20($sp)" or code[a + 5] != "mtc1 $0,$f23" or
            code[a + 6] != "mov.s $f29,$f0" or code[a + 10] != "addiu $22,$2,%lo(D_00292FD8)" or
            [code[a + i].split(",")[0] for i in (-1, 2, 7, 9, 11)] !=
            ["li.s $f24", "li.s $f28", "li.s $f27", "li.s $f26", "li.s $f25"]):
        raise ValueError("unexpected camera projection or scalar setup")
    lines[loc[a - 35]] = raw[a - 8].replace(",0($2)", ",%lo(D_00249FC0)($2)")
    for i, n in enumerate((-7, -1, -6, 2, -4, 5, -2, 1, 0, -3, 7, 3, 4, 9, 6, 11, 8, 10)):
        lines[loc[a - 8 + i]] = raw[a + n]
    lines[loc[a - 1]] += raw[a - 5]
    lines[loc[a + 10]] = lines[loc[a + 11]] = ""

    if (code[b + 1:b + 3] != ["jal randomIntRangeInclusive_Metropolis", "s.s $f21,40($sp)"] or
            code[b + 10:b + 12] != ["li $11,1", "mov.s $f14,$f25"] or
            code[b + 31:b + 34] != ["move $11,$0", "jal vaPartType61SpawnAlphaMoveWorldOffset_Metropolis",
                                     "mov.s $f14,$f25"]):
        raise ValueError("unexpected world-offset spawn")
    for n in (b, b + 2):
        lines[loc[n]] = raw[n].replace("$f21,", "$f0,", 1)
    for j in (b + 10, b + 31):
        k = j + (1 if j == b + 10 else 2)
        lines[loc[j]], lines[loc[k]] = raw[k], raw[j]
    if (code[c + 1:c + 3] != ["lqc2 vf2,0($17)", "addiu $2,$3,%lo(D_00249FC0)"] or
            code[c + 4] != "lqc2 vf1,0($2)" or code[c + 6] != "vsub.xyz vf1,vf1,vf2" or
            code[c + 8] != "sqc2 vf1,32($sp)" or code[c + 10:c + 13] !=
            ["jal randomFloatRange_Metropolis", "li $16,5", "mov.s $f12,$f0"]):
        raise ValueError("unexpected second camera subtraction")
    lines[loc[c]] = raw[c].replace("$3,", "$2,")
    for i, n in enumerate((1, 4, 3, 6, 5, 8, 7), 1):
        line = raw[c + n].replace(",0($2)", ",%lo(D_00249FC0)($2)")
        lines[loc[c + i]] = line.replace("vf1", "TEMP").replace("vf2", "vf1").replace("TEMP", "vf2")
    lines[loc[c + 8]] = lines[loc[c + 9]] = ""
    lines[loc[c + 12]] = raw[c + 9] + raw[c + 12]
    if (code[d - 8:d - 5] != ["move $6,$fp", "li $7,2", "move $8,$0"] or
            code[d - 3:d] != ["move $11,$0", "mov.s $f12,$f20", "jal vaPartType5cSpawnTwoPhaseScaleFade_Metropolis"]):
        raise ValueError("unexpected scale-fade arguments")
    for i, n in enumerate((-2, 0, -8, -7, -6, -5, -4, -1, -3)):
        lines[loc[d - 8 + i]] = raw[d + n]
    return "".join(lines)


def schedule_ee_blitz_impact(source: str) -> str:
    """Interleave VU sums with ring setup and keep the half scale
    live across both trail sparks. Reuse saved registers once the
    twenty-particle loop has exited.
    """
    import re

    lines = source.splitlines(keepends=True)
    ops = [" ".join(line.partition("#")[0].split()) for line in lines]
    loc = [i for i, op in enumerate(ops) if op and not op.startswith((".set", ".p2align"))]
    code = [ops[i] for i in loc]
    a = code.index("lqc2 vf1,64($sp)")
    b = code.index("jal vaPartType17SpawnStagedAlphaVelocity_Metropolis")
    c = code.index("lqc2 vf1,96($sp)")
    d = code.index("li $23,1")
    e = code.index("jal vaPartType0fSpawnColorLerpMoveSpin_Metropolis") + 2
    if (code.count("li $23,1") != 1 or code[a + 1:a + 3] != ["addu $2,$sp,144", "lqc2 vf2,128($sp)"] or
            code[a + 4:a + 13] != ["vadd.xyz vf1,vf1,vf2", "sw $2,160($sp)", "addu $19,$sp,80",
                                   "addu $18,$sp,32", "addu $17,$sp,96", "sqc2 vf1,64($sp)",
                                   "li $23,68", "li $21,19", "mov.s $f20,$f21"] or
            code[b - 6:b] != ["move $5,$16", "move $4,$17", "move $6,$22", "ori $7,$7,0x2020",
                              "move $8,$0", "mov.s $f12,$f20"] or code[b + 1] != "mov.s $f13,$f24" or
            code[c + 1:c + 5] != ["mul.s $f12,$f0,$f25", "lqc2 vf2,80($sp)", "li $8,4194304",
                                   "vsub.xyz vf1,vf1,vf2"]):
        raise ValueError("unexpected impact ring")
    def reorder(start, order):
        if sorted(order) != list(range(len(order))):
            raise ValueError("incomplete impact schedule")
        temp = [lines[loc[start + i]] for i in order]
        for i, line in enumerate(temp):
            lines[loc[start + i]] = line

    reorder(a, (1, 3, 5, 6, 0, 2, 4, 7, 8, 9, 12, 10, 11))
    reorder(b - 8, (1, 0, 2, 3, 7, 9, 4, 5, 8, 6))
    reorder(c, (0, 2, 1, 4, 3))
    if (code[d + 4] != "lw $21,160($sp)" or code[d + 7] != "mov.s $f24,$f20" or
            code[d + 15] != "li.s $f22,5.00000000000000000000e-1" or
            not code[e].startswith("bgez $23,") or code[d + 12] != code[e].split(",")[1] + ":"):
        raise ValueError("unexpected trail loop")
    saved = re.compile(r"\$(?:19|18|21|23|f24|f25)\b")
    mapping = {"$23": "$19", "$21": "$18", "$f24": "$f25", "$f25": "$f24"}
    if any(x not in mapping for op in code[d:e + 1] for x in saved.findall(op)):
        raise ValueError("trail register still live")
    for i in loc[d:e + 1]:
        lines[i] = saved.sub(lambda m: mapping[m[0]], lines[i])
    lines[loc[d + 8]] += lines[loc[d + 5]]
    lines[loc[d + 5]] = lines[loc[d + 15]]
    lines[loc[d + 15]] = ""
    return "".join(lines)


def schedule_ee_scatter_probes(source: str) -> str:
    """Give the two mutually exclusive loops their retail counter and
    pointer registers. The sample pointer starts in s1 on the fallback
    edge and moves to s2 before s1 takes the count.
    """
    import re

    lines = source.splitlines(keepends=True)
    ops = [" ".join(line.partition("#")[0].split()) for line in lines]
    loc = [i for i, op in enumerate(ops) if op and not op.startswith((".set", ".p2align"))]
    code = [ops[i] for i in loc]
    a, b = [i for i, op in enumerate(code) if op == "move $18,$3"]
    x, y = [i for i, op in enumerate(code) if op.startswith("bne $18,$0,")]
    k = code.index("jal mobySampleWeightedCollisionPrimitivePoints_Metropolis")
    v = code.index("lqc2 vf1,0($sp)", b)
    if (not a < x < k < b < v < y or code[a + 2] != "addu $19,$sp,32" or
            code[x + 1] != "addu $17,$17,32" or code[y + 1] != "addu $17,$17,16" or
            code[k + 1:k + 3] != ["move $6,$17", "move $3,$2"] or
            code[b - 1] != "addiu $20,$2,%lo(D_00292FD8)" or not code[b - 2].startswith("li.s $f21,") or
            code[v:v + 5] != ["lqc2 vf1,0($sp)", "lqc2 vf2,0($fp)", "vadd.xyz vf1,vf1,vf2",
                              "move $5,$21", "sqc2 vf1,0($sp)"]):
        raise ValueError("unexpected scatter loops")
    for first, last, pair in [(a, x, ("$18", "$19")), (b, y + 1, ("$17", "$18"))]:
        if code[first:last].count("addu $18,$18,-1") != (1 if first == a else 2):
            raise ValueError("unexpected probe count updates")
        pattern = re.compile(r"\$(" + "|".join(x[1:] for x in pair) + r")\b")
        for j in loc[first:last + 1]:
            lines[j] = pattern.sub(lambda m: pair[1] if m[0] == pair[0] else pair[0], lines[j])
    lines[loc[b - 2]] = "\tmove\t$18,$17\n" + lines[loc[b - 2]]
    for j in loc[v:v + 5]:
        lines[j] = re.sub(r"vf([12])", lambda m: "vf" + str(3 - int(m[1])), lines[j])
    return "".join(lines)


def schedule_ee_path_ribbon(source: str) -> str:
    """Reuse the green endpoint color across both layers and interleave
    texture coordinates with construction of the camera-facing basis."""
    import hashlib

    lines = source.splitlines(keepends=True)
    ops = [" ".join(line.partition("#")[0].split()) for line in lines]
    loc = [i for i, op in enumerate(ops) if op and not op.startswith(".")]
    loc = loc[next(i for i, k in enumerate(loc) if ops[k].startswith("li.s ")):][:208]
    code = [ops[k] for k in loc]
    if hashlib.sha256(str(code).encode()).hexdigest() != "dd9f623992a131a1f077d04f45594b2b51a27bc25d2609b736db7e2b91eb2e1c":
        raise ValueError("unexpected ribbon register lifetimes")
    body = [lines[k] for k in loc]
    for i in [25, 27, 33, 34]:
        body[i] = body[i].replace("$6", "$fp")
    for i in [131, 142, 201, 202, 204, 207]:
        body[i] = body[i].replace("$fp", "$tmp").replace("$23", "$fp").replace("$tmp", "$23")
    for i in [21, 23, 35, 36]:
        body[i] = body[i].replace("$f0", "$tmp").replace("$f1", "$f0").replace("$tmp", "$f1")
    for i in [50, 52, 54, 56, 157, 159, 161, 164, 167, 169, 170, 173]:
        body[i] = body[i].replace("vf1", "tmp").replace("vf2", "vf1").replace("tmp", "vf2")

    def arrange(start, order):
        for k, j in zip(loc[start:], order):
            lines[k] = body[j] if j is not None else "\tnop\n"

    # Move the first texture argument outside the branch delay pair.
    lines[loc[2]] = body[25] + body[4]
    arrange(3, [3, 27, 2, *range(6, 17), 19, 18, 17, 5, *range(20, 25), 30, 28, 29,
                26, 32, 31, 35, 36, 37, 33, 34, 39, 38])
    lines[loc[39]] = ""
    # Move the last UV store out of the normalization delay slot.
    arrange(50, [50, 52, 51, 55, 58, 54, 60, 53, 61, 57, 62, 59, *range(63, 73)])
    lines[loc[72]] = body[74] + body[56]
    lines[loc[74]] = "\tnop\n"
    arrange(75, [75, 77, 79, 76, 78, 81, 83, 80, 82])
    lines[loc[131]] = body[131]
    lines[loc[132]] = lines[loc[143]] = ""
    lines[loc[142]] = body[142]
    arrange(157, [157, 159, 161, 158, 164, 160, 163, 162])
    arrange(165, [165, 167, 169, 166, 170, 168, 173, 172, 171])
    arrange(201, range(201, 208))
    return "".join(lines)


def schedule_ee_surface_probes(source: str) -> str:
    """Separate the scratchpad and fallback counters and put the upper
    lifetime bound load between the dependent velocity load and add."""
    import re

    lines = source.splitlines(keepends=True)
    ops = [" ".join(line.partition("#")[0].split()) for line in lines]
    loc = [i for i, op in enumerate(ops) if op and not op.startswith(".")]
    code = [ops[i] for i in loc]
    a, b = [i for i, op in enumerate(code) if op == "move $18,$4"]
    x, y = [i for i, op in enumerate(code) if op.startswith("bne $18,$0,")]
    k = code.index("jal mobySampleWeightedCollisionPrimitivePoints_Metropolis")
    v = code.index("lqc2 vf1,0($sp)", b)
    u = code.index("lqc2 vf1,0($sp)")
    if (not a < u < x < k < b < v < y or code[a + 2] != "addu $19,$sp,32" or
            code[x + 1] != "addu $17,$17,32" or code[y + 1] != "addu $17,$17,16" or
            code[b - 1] != "move $17,$16" or code[u + 1] != "lqc2 vf2,16($sp)" or
            code[v:v + 6] != ["lqc2 vf1,0($sp)", "lqc2 vf2,0($2)", "li $4,12",
                              "vadd.xyz vf1,vf1,vf2", "li $5,18", "sqc2 vf1,0($sp)"]):
        raise ValueError("unexpected surface probe loops")
    for first, last, pair in [(a, x, ("$18", "$19")), (b - 1, y + 1, ("$17", "$18"))]:
        if code[first:last].count("addu $18,$18,-1") != (3 if first == a else 2):
            raise ValueError("unexpected surface probe count updates")
        pattern = re.compile(r"\$(" + "|".join(x[1:] for x in pair) + r")\b")
        for j in loc[first:last + 1]:
            lines[j] = pattern.sub(lambda m: pair[1] if m[0] == pair[0] else pair[0], lines[j])
    lines[loc[u]], lines[loc[u+1]] = lines[loc[u+1]], lines[loc[u]]
    for j in loc[v:v + 6]:
        lines[j] = re.sub(r"vf([12])", lambda m: "vf" + str(3 - int(m[1])), lines[j])
    for offset in (32, 48):
        i = code.index(f"sqc2 vf2,{offset}($sp)")
        if code[i-1] != "lw $5,200($sp)" or code[i+1] != f"l.s $f0,{offset+8}($sp)":
            raise ValueError("unexpected lifetime load")
        p, q, r = loc[i-1:i+2]
        lines[p], lines[q], lines[r] = lines[q], lines[r], lines[p]
    return "".join(lines)


def schedule_ee_effect_corners(source: str) -> str:
    """Keep the vertical scale and pivot in f24 and f23 respectively.
    Schedule the horizontal complement before the cosine calls."""
    import re

    lines = source.splitlines(keepends=True)
    ops = [" ".join(line.partition("#")[0].split()) for line in lines]
    loc = [i for i, op in enumerate(ops) if op and not op.startswith(".")]
    code = [ops[i] for i in loc]
    a = code.index("mov.s $f24,$f18")
    b = code.index("jal vaFastSinf_Metropolis")
    block = code[b:b+88]
    if (code[a+2] != "mov.s $f23,$f15" or block[26] != "sub.s $f20,$f20,$f25" or
            block[28] != "addu $17,$sp,16" or block[18:20] != ["move $4,$16","move $5,$sp"] or
            block[5] != "sub.s $f21,$f20,$f24" or block[82:86] != [
                "lqc2 vf2,48($sp)", "lqc2 vf1,112($sp)", "lw $3,D_00249150", "vadd.xyz vf1,vf1,vf2"]
            or block[87] != "sqc2 vf1,112($sp)" or block[22] != "jal vecScale_Metropolis" or block[32:82:8] != ["jal vecScale_Metropolis"] * 7):
        raise ValueError("unexpected effect corners")
    for j in loc[a:b+82]:
        lines[j] = re.sub(r"\$f2([34])\b", lambda m: "$f2" + str(7-int(m[1])), lines[j])
    lines[loc[a]], lines[loc[a+2]] = lines[loc[a+2]], lines[loc[a]]
    loc = loc[b:]
    def swap(i, j):
        lines[loc[i]], lines[loc[j]] = lines[loc[j]], lines[loc[i]]
    swap(18,19)
    swap(82,83)
    lines[loc[5]] += lines[loc[26]]
    lines[loc[26]] = lines[loc[28]]
    lines[loc[28]] = ""
    for i in (37,53,69):
        end = i+2 if i==53 else i+4
        if block[end] != "move $5,$sp" or block[i+1] != f"sqc2 vf1,{i+27}($sp)":
            raise ValueError("unexpected effect store")
        swap(i,end)
        if i!=53:
            swap(i+2,end)
    for j in loc[82:88]:
        lines[j] = re.sub(r"vf([12])", lambda m: "vf" + str(3-int(m[1])), lines[j])
    return "".join(lines)


def schedule_ee_four_quads(source: str) -> str:
    """Fold the camera load and interleave draw arguments with VU0
    operations on the four strips. Require the exact input live ranges."""
    import hashlib
    import re

    lines = source.splitlines(keepends=True)
    ops = [" ".join(line.partition("#")[0].split()) for line in lines]
    loc = [i for i, op in enumerate(ops) if op and not op.startswith(".")]
    code = [ops[i] for i in loc]
    start = code.index("lqc2 vf2,16($18)") - 75
    loc = loc[start:]
    labels = {}
    block = re.sub(r"\$L\d+", lambda m: labels.setdefault(m[0], str(len(labels))), str(code[start+75:start+256]))
    if hashlib.sha256(block.encode()).hexdigest() != "297ca097a5f305a4f306db54ffa83cb7ace1b97a6256d31d3e9a63ad10164453":
        raise ValueError("unexpected strip operands")
    body = [lines[i] for i in loc]
    for i in (75,103,196,200,204,116,120,124,128,148,152,182,186,224,228,232,236,240,244):
        body[i], body[i+1] = body[i+1], body[i]
    for i in [81,82,192,193,196,197,198,199,200,201,202,203,204,205,206,208]:
        body[i] = re.sub(r"vf([12])", lambda m: "vf" + str(3-int(m[1])), body[i])
    body[81] = body[81].replace("0($2)", "%lo(D_00249FC0)($2)")
    body[194] = body[194].replace("vf1,vf1,vf2","vf1,vf2,vf1")
    for i, old, new in [(138,5,8),(143,5,8),(140,3,7),(145,3,7),(141,4,3),(146,4,3)]:
        body[i] = body[i].replace("$"+str(old), "$"+str(new))

    def order(i, seq):
        for j, k in enumerate(seq, i):
            lines[loc[j]] = body[k] if k is not None else ""

    order(75, [75,76,77,78,81,82,83,80,None])
    order(103, [103,104,105,106,108,107])
    order(116, [116,117,118,131,121,133,119,132,120,122,123,*range(124,131),134])
    order(136, [136,137,138,139,140,155,141,157,142,145,159,143,144,146,147,*range(148,155),156])
    lines[loc[157]] += body[156]
    order(158, [158,None,160,162,161])
    lines[loc[158]] += "\tnop\n"
    order(169, [170,171,172,173,169])
    order(182, [182,183,184,207,187,209,185,211,190,191,186,188,189,192,193,*range(194,207),208,210])
    lines[loc[209]] = body[206] + body[208]
    lines[loc[210]] = body[210]
    lines[loc[211]] = "\tnop\n"
    order(224, [224,225,226,251,227,253,228,229,230,255,231,*range(232,248),248,249,250,252,254])
    lines[loc[253]] = body[250] + body[252]
    lines[loc[254]] = body[254]
    lines[loc[255]] = "\tnop\n"
    return "".join(lines)


def schedule_ee_stack_argument(source: str) -> str:
    """Interleave outgoing argument setup for a call with two stack words."""
    import re

    lines = source.splitlines(keepends=True)
    code = [" ".join(line.partition("#")[0].split()) for line in lines]
    # Both instructions are single issue. The immediate goes to the fifth
    # argument register, independent of the stack pointer and the store data.
    window = re.compile(
        r"mov\.s \$f19,\$f18\nsw \$2,8\(\$sp\)\nli \$8,([0-9]+)\n"
        r"move \$9,\$0\nsw \$0,0\(\$sp\)\nmove \$10,\$0\n"
        r"li \$11,[0-9]+\nmove \$4,\$1[6-9]\nla \$6,\w+\n"
        r"\.set noreorder\n\.set nomacro\njal \w+"
    )
    sites = []
    reorder = True
    for i, line in enumerate(code):
        if line in (".set noreorder", ".set reorder"):
            reorder = line == ".set reorder"
        if reorder and line.startswith("mov.s "):
            match = window.fullmatch("\n".join(code[i:i + 12]))
            if match and int(match[1]) <= 32767:
                sites.append(i + 1)
    if len(sites) != 1:
        raise ValueError("expected one independent stack argument pair")
    i = sites[0]
    lines[i], lines[i + 1] = lines[i + 1], lines[i]
    return "".join(lines)


def schedule_ee_strip_setup(source: str) -> str:
    """Finish coordinate arithmetic before setting up the aligned loop's store pointer."""
    lines = source.splitlines(keepends=True)
    code = [" ".join(line.partition("#")[0].split()) for line in lines]
    reg = r"\$(?:[2-9]|1[0-9]|2[0-5])"
    setup = re.compile(
        rf"addu ({reg}),({reg}),([1-9]\d*)\n"
        rf"addu ({reg}),({reg}),({reg})\n"
        rf"\.p2align 3\n\$L\d+:\n"
        rf"or ({reg}),{reg},{reg}\n"
        rf"or {reg},\4,{reg}\n"
        rf"sd \7,0\(\1\)"
    )
    sites = []
    reorder = True
    for i, line in enumerate(code):
        if line in (".set noreorder", ".set reorder"):
            reorder = line == ".set reorder"
        if not reorder or not line.startswith("addu "):
            continue
        match = setup.fullmatch("\n".join(code[i:i + 7]))
        if match:
            ptr, base, offset, coord, left, right, _ = match.groups()
            # The pointer update must assemble as one nontrapping ADDIU.
            if int(offset) > 32767 or ptr in (coord, left, right) or coord == base:
                raise ValueError("dependent or wide strip setup")
            sites.append(i)
    if len(sites) != 1:
        raise ValueError("expected one independent strip pointer and coordinate pair")
    i = sites[0]
    lines[i], lines[i + 1] = lines[i + 1], lines[i]
    return "".join(lines)


def schedule_ee_index_float(source: str) -> str:
    """Issue a float immediate before the index multiply and address low half.

    Only accept the unsigned byte index sequence in reorder mode. LI.S
    may use AT, so all integer operands must be ordinary registers.
    """
    lines = source.splitlines(keepends=True)
    gpr = r"\$(?:[2-9]|1[0-9]|2[0-5])"
    pattern = re.compile(
        rf"lbu ({gpr}),[0-9]+\({gpr}\)\n"
        rf"li ({gpr}),[0-9]+\n"
        rf"lui ({gpr}),%hi\((\w+)\)\n"
        rf"mult \1,\1,\2\n"
        rf"addiu {gpr},\3,%lo\(\4\)\n"
        r"li\.s \$f\d+,[-+0-9.]+e[-+]\d+"
    )
    code = [" ".join(line.partition("#")[0].split()) for line in lines]
    sites = []
    reorder = True
    for i, line in enumerate(code):
        if line in (".set noreorder", ".set reorder"):
            reorder = line == ".set reorder"
        if reorder and line.startswith("lbu ") and pattern.fullmatch("\n".join(code[i:i + 6])):
            sites.append(i)
    if len(sites) != 1:
        raise ValueError("expected one indexed floating-point constant")
    i = sites[0]
    lines.insert(i + 3, lines.pop(i + 5))
    return "".join(lines)


def schedule_ee_store_loop(source: str) -> str:
    """Move independent pointer updates into ordinary counted-loop branch slots.

    Only for -fno-delayed-branch leaves. Both edges execute the original
    trapping ADDI. As in retail, an address overflow reports a delay fault.
    """
    lines = source.splitlines(keepends=True)
    code = [line.split("#", 1)[0].strip() for line in lines]
    entries = [i for i, s in enumerate(code) if s.startswith(".ent")]
    ends = [i for i, s in enumerate(code) if s.startswith(".end")]
    if len(entries) != 1 or len(ends) != 1 or any(s.startswith(".set") for s in code):
        raise ValueError("expected one reorder-mode leaf")
    start, end = entries[0], ends[0]
    name = code[start].split()[-1]
    if end <= start + 1 or code[start + 1] != name + ":" or code[end].split()[-1] != name:
        raise ValueError("invalid loop boundaries")
    body = [i for i in range(start + 2, end) if code[i]]
    while body and re.fullmatch(r"\.(frame|mask|fmask|p2align)\s+[^;:]+", code[body[0]]):
        body.pop(0)
    if len(body) < 7 or len(body) % 4 != 3 or not re.fullmatch(r"jr?\s+\$31", code[body[-1]]):
        raise ValueError("invalid unrolled store loop")
    top, exit_label = code[body[0]][:-1], code[body[-2]][:-1]
    if top == exit_label or not all(re.fullmatch(r"\$L\d+:", code[i]) for i in (body[0], body[-2])):
        raise ValueError("expected distinct local loop labels")
    for pos in range(1, len(body) - 2, 4):
        store, count, advance, branch = body[pos:pos+4]
        mem = re.fullmatch(r"(sb|sh|sw|sd|sq)\s+\$[0-9],\s*0\((\$[4-9])\)", code[store])
        test = re.fullmatch(r"(blez|bgtz)\s+(\$[4-9]),\s*(\$L\d+)", code[branch])
        if not mem or not test or mem[2] == test[2]:
            raise ValueError("expected independent store and count registers")
        width = {"sb": 1, "sh": 2, "sw": 4, "sd": 8, "sq": 16}[mem[1]]
        for i, reg, step in ((count, test[2], -width), (advance, mem[2], width)):
            if code[i].split() != ["addi", f"{reg},{reg},{step}"]:
                raise ValueError("expected matching store stride and byte count")
        edge = ("bgtz", top) if pos + 4 == len(body) - 2 else ("blez", exit_label)
        if (test[1], test[3]) != edge:
            raise ValueError("unexpected loop edge")
        lines[branch] = ("\t.set\tnoreorder\n" + lines[branch] + lines[advance]
                         + "\t.set\treorder\n")
        lines[advance] = ""
    return "".join(lines)


def schedule_ee_scalar_return(source: str) -> str:
    """Fill the return delay slot with the final scalar result operation.

    Restrict this to straight-line scalar leaves in assembler reorder
    mode. The return reads only $31 and the result goes to $f0 or $2.
    Keep the VU read before the jump, including any interlock.
    """
    lines = source.splitlines(keepends=True)
    code = [line.split("#", 1)[0].strip() for line in lines]
    entries = [i for i, line in enumerate(code) if line.startswith(".ent")]
    ends = [i for i, line in enumerate(code) if line.startswith(".end")]
    if len(entries) != 1 or len(ends) != 1 or any(s.startswith(".set") for s in code):
        raise ValueError("expected one default-reorder scalar leaf")
    start, end = entries[0], ends[0]
    if end <= start + 1:
        raise ValueError("invalid scalar leaf range")
    name = code[start].split()[-1]
    if code[end].split()[-1] != name or code[start + 1] != name + ":":
        raise ValueError("unexpected scalar leaf boundaries")
    body = [i for i in range(start + 2, end) if code[i]]
    if len(body) < 3:
        raise ValueError("missing scalar return")
    # The alignment directive emits no transfer and stays before the return.
    if len(body) >= 4 and re.fullmatch(r"\.p2align\s+3", code[body[-3]]):
        del body[-3]
    read, result, jump = body[-3:]
    if not re.fullmatch(r"jr?\s+\$31", code[jump]):
        raise ValueError("expected an unscheduled return")
    # A VU read feeding mtc1 must use the same GPR for both operations.
    # An integer result uses mfc1 after a conversion into that FPU register.
    transfer = re.fullmatch(r"qmfc2(?:\.i)?\s+(\$[1-9]\d?),\s*vf\d+", code[read])
    if transfer:
        if (int(transfer[1][1:]) > 30
                or not re.fullmatch(r"mtc1\s+" + re.escape(transfer[1]) + r",\s*\$f0", code[result])):
            raise ValueError("invalid VU scalar transfer")
        allowed = (r"lqc2|mfc1|qmtc2|v(?:callms|sqrt|waitq|addq|addw|adday|"
                   r"addy|sub|mul|maddz)(?:\.[xyzw]+)?")
        prefix = body[:-3]
    else:
        allowed = r"li|l\.s|mtc1|cvt\.s\.w|adda\.s|mula\.s|madda\.s"
        prefix = body[:-2]
        converted = re.fullmatch(r"cvt\.w\.s\s+(\$f\d+),\s*\$f\d+", code[read])
        if converted:
            if not re.fullmatch(r"mfc1\s+\$2,\s*" + re.escape(converted[1]), code[result]):
                raise ValueError("invalid word result transfer")
            prefix = body[:-3]
            allowed += r"|madd\.s"
        elif not re.fullmatch(r"madd\.s\s+\$f0,\s*\$f\d+,\s*\$f\d+", code[result]):
            raise ValueError("expected a scalar accumulator result")
        if not any(code[i].split()[0] in ("mula.s", "adda.s") for i in prefix):
            raise ValueError("missing accumulator initialization")
    for i in prefix:
        op = code[i].split()[0]
        if ":" in code[i] or not re.fullmatch(r"\.(?:frame|mask|fmask)|" + allowed, op):
            raise ValueError(f"unexpected scalar leaf instruction: {code[i]}")
    operation = lines[result]
    lines[result] = ""
    lines[jump] = ("\t.set\tnoreorder\n" + lines[jump] + operation
                   + "\t.set\treorder\n")
    return "".join(lines)


def pad_ee_fpu_ops(
    asm_text: str, *, keep_div_pairs: bool = False, idle_slots: int = 2,
    keep_cvt_div: int = 0, count_div_add: bool = False, keep_return_div: bool = False,
    sqrt_only: bool = False,
    keep_constant_numerator: bool = False,
    keep_loaded_divisor: bool = False, keep_loaded_numerator: bool = False,
    reuse_scale_divisor: bool = False,
    count_doubled_divisor: bool = False,
    count_div_load: bool = False,
    count_div_address: bool = False,
    count_ratio_slots: bool = False,
    count_div_move: bool = False,
    count_div_steps: bool = False,
    keep_added_numerator: bool = False,
    count_bar_ratios: bool = False,
    count_text_extents: bool = False,
    keep_subtracted_numerator: bool = False,
    keep_constant_div: bool = False,
    keep_length_reciprocal: bool = False,
    count_sqrt_zero: bool = False,
    count_div_zero: bool = False, count_div_sub: bool = False, count_div_mul: bool = False, keep_converted_sources: bool = False,
) -> str:
    """Model one or two idle slots before single-precision divide and square root
    in selected EE translation units. Never separate a branch and its slot.
    """
    result = []
    noreorder = False
    lines = asm_text.splitlines()
    if idle_slots not in (1, 2):
        raise ValueError("expected one or two FPU idle slots")
    # The widget layout profile leaves consecutive DIV.S instructions
    # together. Only isolated divisions receive the usual idle slots.
    divs = {i for i, line in enumerate(lines) if line.split()[:1] == ["div.s"]}
    paired = set()
    # Some EE units leave the model scale division unscheduled and
    # insert the two idle cycles only before the later square root.
    if sqrt_only:
        ops = [line.split()[0] for line in lines if line.split()[:1] in (["div.s"], ["sqrt.s"])]
        if ops != ["div.s", "sqrt.s"] or idle_slots != 2 or keep_div_pairs or keep_cvt_div:
            raise ValueError("expected one scale division followed by one square root")
        paired.update(divs)
    # The sum supplying the next numerator already occupies one cycle
    # between divisions by the same scale factor.
    adjusted_div = None
    if count_doubled_divisor:
        if len(divs) != 3 or idle_slots != 2 or paired or adjusted_div is not None:
            raise ValueError("expected an isolated division followed by a pair")
        first, second, third = sorted(divs)
        ops = [lines[i].replace(",", " ").split()
               for i in (first - 1, first, second, third)]
        if (first == 0 or first + 1 >= second or third != second + 1
                or any(len(op) != 4 for op in ops) or ops[0][0] != "add.s"
                or ops[0][2] != ops[0][3] or ops[0][1] != ops[1][3]
                or ops[2][3] != ops[3][3] or ops[2][1] == ops[3][3]):
            raise ValueError("expected a doubled divisor and a shared divisor")
        adjusted_div = first
    if count_div_add:
        if len(divs) != 2 or idle_slots != 2 or keep_cvt_div or keep_div_pairs:
            raise ValueError("expected two divisions with standard spacing")
        first, second = sorted(divs)
        if second != first + 2 or lines[first + 1].split()[:1] != ["add.s"]:
            raise ValueError("expected one addition between divisions")
        ops = [line.replace(",", " ").split() for line in lines[first:second + 1]]
        if (any(len(op) != 4 for op in ops) or ops[0][3] != ops[2][3]
                or ops[1][1] != ops[2][2] or ops[2][3] in (ops[0][1], ops[1][1])):
            raise ValueError("expected a shared divisor and an added numerator")
        adjusted_div = second
    if keep_div_pairs:
        for i in divs:
            if i + 1 in divs:
                if i + 2 in divs:
                    raise ValueError("unexpected run of three consecutive divisions")
                paired.update((i, i + 1))
        if not paired:
            raise ValueError("expected adjacent divisions for this profile")
    if count_div_steps:
        # A distance calculation divides by the particle spacing, then
        # normalizes the direction and applies the reciprocal count.
        # The output address move occupies one slot before normalization.
        # The reciprocal follows a constant load and an argument move.
        if (len(divs) != 3 or idle_slots != 2 or paired or adjusted_div is not None
                or keep_div_pairs or keep_cvt_div or count_div_move or count_div_add
                or count_div_zero or count_div_mul or count_div_sub or count_div_load
                or keep_return_div or keep_constant_div or keep_constant_numerator
                or keep_loaded_divisor or keep_loaded_numerator or keep_converted_sources or count_div_address
                or keep_added_numerator or keep_length_reciprocal or count_doubled_divisor):
            raise ValueError("expected three particle spacing divisions")
        first, second, third = sorted(divs)
        ops = [line.replace(",", " ").split() for line in lines]
        if (first < 1 or second < 2 or third < 2 or
                any(len(ops[i]) != 4 for i in (first - 1, first, second, third))
                or ops[first - 1][:2] != ["mul.s", ops[first][2]]
                or ops[second - 2][:1] != ["sq"]
                or len(ops[second - 1]) != 3 or ops[second - 1][:2] != ["move", "$4"]
                or ops[second][1:3] != ["$f12", ops[first][2]]
                or len(ops[third - 2]) != 3 or ops[third - 2][:2] != ["li.s", "$f12"]
                or ops[third - 1] != ["move", "$5", ops[second - 1][2]]
                or ops[third][1:] != ["$f12", "$f12", ops[second][3]]):
            raise ValueError("unexpected particle spacing operands")
        adjusted_div = second
        paired.add(third)
    if count_div_move:
        # In the linear fallback of a history fit, moving the output
        # pointer into a0 supplies one cycle before the scale reciprocal.
        if (idle_slots != 2 or paired or adjusted_div is not None or len(divs) != 10
                or keep_cvt_div or count_div_sub or count_div_mul or count_div_load
                or count_div_address or keep_return_div or keep_converted_sources):
            raise ValueError("expected the history fit division sequence")
        candidates = []
        for i in sorted(divs):
            if i < 4:
                continue
            ops = [line.replace(",", " ").split() for line in lines[i - 4:i + 1]]
            if (ops[0][:1] == ops[1][:1] == ["lqc2"] and ops[2] == ["#NO_APP"]
                    and len(ops[3]) == 3 and ops[3][:2] == ["move", "$4"]
                    and len(ops[4]) == 4 and ops[4][1:3] == ["$f12", "$f12"]):
                candidates.append(i)
        if candidates != [sorted(divs)[2]]:
            raise ValueError("expected one vector load pair and scale argument move")
        adjusted_div = candidates[0]
    if keep_length_reciprocal:
        # Polygon clipping consumes the returned vector length as a divisor.
        # Its second division uses the subtracted numerator rule below.
        if not count_div_sub or len(divs) != 2 or paired or adjusted_div is not None:
            raise ValueError("expected a length reciprocal followed by a slope")
        first = min(divs)
        call = [line.split() for line in lines[:first] if line.strip()][-6:]
        if (call != [[".set", "noreorder"], [".set", "nomacro"],
                     ["jal", "vecLength_Metropolis"], ["sw", "$0,8($sp)"],
                     [".set", "macro"], [".set", "reorder"]]
                or lines[first].split() != ["div.s", "$f20,$f21,$f0"]):
            raise ValueError("unexpected length reciprocal or delay slot")
        paired.add(first)
    if count_div_sub or keep_subtracted_numerator:
        # In the two-axis animation layout the vertical subtraction
        # supplies the numerator and occupies one of the idle slots.
        if (len(divs) != 2 or idle_slots != 2 or keep_div_pairs or keep_cvt_div
                or count_div_mul or count_div_add or keep_return_div or count_div_load
                or count_div_address or keep_constant_div or keep_constant_numerator
                or keep_converted_sources):
            raise ValueError("expected two independent layout divisions")
        first, second = sorted(divs)
        ops = [lines[i].replace(",", " ").split() for i in (first, second - 1, second)]
        if (second <= first + 1 or any(len(op) != 4 for op in ops)
                or ops[1][0] != "sub.s" or ops[1][1] != ops[2][2]
                or ops[2][3] in (ops[1][1], ops[0][3])):
            raise ValueError("expected subtracted numerator and distinct divisors")
        if keep_subtracted_numerator:
            # The map projection reloads Y, subtracts its origin in place
            # and divides in that same register without an extra slot.
            if (count_div_sub or paired or adjusted_div is not None
                    or not (ops[1][2] == ops[1][1] == ops[2][1])):
                raise ValueError("expected in-place vertical projection")
            paired.add(second)
        else:
            adjusted_div = second
    if count_sqrt_zero:
        # The independent zero transfer between a square root and a
        # reciprocal fills one issue slot. Their product consumes both.
        if len(divs) != 1 or idle_slots != 2 or paired or adjusted_div is not None:
            raise ValueError("expected an isolated reciprocal")
        index = next(iter(divs))
        ops = [line.replace(",", " ").split() for line in lines if line.split()
               and not line.lstrip().startswith("#")]
        roots = [i for i, op in enumerate(ops) if op[0] == "sqrt.s"]
        if len(roots) != 1 or roots[0] + 3 >= len(ops):
            raise ValueError("expected a single square root before the reciprocal")
        root, zero, div, product = ops[roots[0]:roots[0] + 4]
        if (len(root) != 3 or root[1] != root[2] or len(zero) != 3
                or zero[:2] != ["mtc1", "$0"] or len(div) != 4 or div[0] != "div.s"
                or len(set(div[1:] + [root[1], zero[2]])) != 5
                or product != ["mul.s", div[1], root[1], div[1]]):
            raise ValueError("expected independent zero transfer and scaled square root")
        adjusted_div = index
    if count_div_zero:
        # A zero argument transfer after loading the divisor occupies one
        # of the two issue slots before the in-place projection division.
        if (len(divs) != 2 or idle_slots != 2 or keep_div_pairs or keep_cvt_div
                or count_div_add or keep_return_div or sqrt_only or keep_constant_numerator
                or count_doubled_divisor or count_div_load or count_div_address
                or keep_constant_div or count_div_sub or count_div_mul or keep_converted_sources):
            raise ValueError("expected two projection divisions with standard spacing")
        first, second = sorted(divs)
        load, zero, div = [lines[i].replace(",", " ").split()
                           for i in (second - 2, second - 1, second)]
        if (second <= first + 2 or len(load) != 3 or load[0] != "li.s"
                or len(zero) != 3 or zero[:2] != ["mtc1", "$0"]
                or len(div) != 4 or load[1] != div[1] or div[1] != div[3]
                or zero[2] in div[1:] or div[2] == div[3]):
            raise ValueError("expected divisor load and independent zero transfer")
        adjusted_div = second
    if count_div_mul:
        # For two rescalings by a common divisor, the second product
        # immediately supplies the numerator and occupies one slot.
        if (idle_slots != 2 or len(divs) != 2 or keep_div_pairs or keep_return_div
                or count_div_add or keep_cvt_div):
            raise ValueError("expected two divisions with standard spacing")
        first, second = sorted(divs)
        ops = [lines[i].replace(",", " ").split() for i in (first, second - 1, second)]
        if (not first or lines[first - 1].split()[:1] != ["c.eq.s"]
                or any(len(op) != 4 for op in ops) or ops[1][0] != "mul.s"
                or ops[1][1] != ops[2][2] or ops[0][3] != ops[2][3]
                or ops[2][3] in (ops[0][1], ops[1][1])):
            raise ValueError("expected comparison and product before divisions by the same scale")
        adjusted_div = second
    if keep_return_div:
        # Retail consumes an FP result directly on return from a call.
        # Accept only a direct call with a GPR move in its delay slot.
        if keep_div_pairs or count_div_add or keep_cvt_div:
            raise ValueError("incompatible division profiles")
        for i in divs:
            ops = lines[i].replace(",", " ").split()
            if len(ops) != 4 or ops[2] != "$f0":
                continue
            prev = [line.split() for line in lines[:i] if line.strip()][-6:]
            if (len(prev) == 6 and prev[:2] == [[".set", "noreorder"], [".set", "nomacro"]]
                    and len(prev[2]) == 2 and prev[2][0] == "jal"
                    and len(prev[3]) == 2 and prev[3][0] == "move"
                    and prev[4:] == [[".set", "macro"], [".set", "reorder"]]):
                paired.add(i)
        if not paired:
            raise ValueError("expected division using a direct call result")
    # Only the selected division (1 or 2) consumes the preceding
    # conversion immediately. The other division has normal spacing.
    if keep_constant_numerator:
        # For a direct LI.S numerator with GCC's latency annotation,
        # Ps2EeAs supplies the transfer delay without extra padding.
        if (idle_slots != 2 or keep_div_pairs or keep_cvt_div or count_div_add
                or keep_return_div or keep_constant_div or count_div_address
                or count_div_mul or keep_converted_sources):
            raise ValueError("incompatible numerator-load division profile")
        for i in divs:
            if i < 2 or lines[i - 1].strip() != "#nop":
                continue
            load = lines[i - 2].replace(",", " ").split()
            op = lines[i].replace(",", " ").split()
            if len(load) == 3 and load[0] == "li.s" and len(op) == 4 and load[1] == op[2]:
                paired.add(i)
        if not paired:
            raise ValueError("expected an annotated immediate numerator")
    if count_div_load:
        # Keep a directly annotated divisor load together with DIV.S.
        # For a loop reading adjacent floats, the second load fills
        # one slot when the first load supplied the divisor.
        if (idle_slots != 2 or keep_div_pairs or keep_cvt_div or count_div_add
                or keep_return_div or keep_constant_div or count_div_address
                or count_div_mul or keep_converted_sources or keep_constant_numerator):
            raise ValueError("incompatible load division profile")
        for i in sorted(divs):
            if i < 2:
                continue
            divisor = lines[i].replace(",", " ").split()[-1]
            load = lines[i - 2].replace(",", " ").split()
            if lines[i - 1].strip() == "#nop" and load[:2] == ["l.s", divisor]:
                paired.add(i)
            elif i >= 3 and lines[i - 3].replace(",", " ").split()[:2] == ["l.s", divisor]:
                other = lines[i - 1].replace(",", " ").split()
                if len(other) == 3 and other[0] == "l.s" and other[1] != divisor and load[:1] == ["addu"]:
                    if adjusted_div is not None:
                        raise ValueError("ambiguous independent load")
                    adjusted_div = i
        if not paired or adjusted_div is None:
            raise ValueError("expected both direct and delayed divisor loads")
    if count_div_address:
        # The absolute address load between two divisions already occupies
        # the idle slot for the second division.
        if (idle_slots != 1 or len(divs) != 2 or keep_div_pairs or keep_cvt_div
                or count_div_add or keep_return_div or keep_constant_div
                or count_div_mul or keep_converted_sources):
            raise ValueError("incompatible address-load division profile")
        first, second = sorted(divs)
        if second != first + 2 or lines[first + 1].split()[:1] != ["la"]:
            raise ValueError("expected a single address load between divisions")
        paired.add(second)
    if keep_constant_div:
        # A constant divisor loaded before independent integer operations
        # already has the full two cycles of separation.
        if (keep_cvt_div or keep_div_pairs or count_div_add or count_div_mul
                or keep_return_div or keep_converted_sources or idle_slots != 2):
            raise ValueError("incompatible constant division spacing options")
        for i in divs:
            j = i
            while j and lines[j - 1].split()[:1] in (["li"], ["ori"], ["move"]):
                j -= 1
            if j and i - j >= idle_slots:
                load = lines[j - 1].replace(",", " ").split()
                op = lines[i].replace(",", " ").split()
                if len(load) == 3 and load[0] == "li.s" and len(op) == 4 and load[1] == op[3]:
                    paired.add(i)
        if not paired:
            raise ValueError("expected an independent constant divisor load")
    if count_bar_ratios:
        # The score bars load both divisors up front. The second
        # numerator load occupies one slot before its in-place DIV.S.
        if len(divs) != 2 or idle_slots != 2 or paired or adjusted_div is not None:
            raise ValueError("expected two score bar ratios")
        first, second = sorted(divs)
        ops = [line.replace(",", " ").split() for line in lines]
        if (first < 3 or second != first + 3 or ops[second - 1] != ["#nop"]
                or any(len(ops[k]) != 4 or ops[k][1] != ops[k][2] for k in divs)
                or any(len(ops[k]) != 3 or ops[k][:2] != ["l.s", reg] for k, reg in (
                    (first - 3, ops[first][3]), (first - 2, ops[first][2]),
                    (first - 1, ops[second][3]), (second - 2, ops[second][2])))
                or len(set(ops[first][2:] + ops[second][2:])) != 4):
            raise ValueError("unexpected score bar division inputs")
        adjusted_div = second
    if count_text_extents:
        # Width measurement consumes a freshly loaded divisor. Of the
        # two subsequent extent divisions, the last follows its product.
        if len(divs) != 3 or idle_slots != 2 or paired or adjusted_div is not None:
            raise ValueError("expected three independent text divisions")
        first, second, third = sorted(divs)
        ops = [line.replace(",", " ").split() for line in lines]
        if (first < 2 or lines[first - 1].strip() != "#nop"
                or len(ops[first - 2]) != 3 or ops[first - 2][0] != "l.s"
                or any(len(ops[i]) != 4 for i in (first, second, third - 1, third))
                or ops[first - 2][1] != ops[first][3] or third != second + 2
                or ops[third - 1][0] != "mul.s" or ops[third - 1][1] != ops[third][2]
                or ops[third][2] != ops[third][1] or ops[second][3] == ops[third][3]):
            raise ValueError("expected a loaded text divisor and a scaled vertical extent")
        paired.add(first)
        adjusted_div = third
    if keep_added_numerator:
        # The carousel entry blend uses (delta + fade) / fade. The
        # numerator is consumed immediately and the quotient replaces fade.
        if idle_slots != 2 or paired or adjusted_div is not None or not divs:
            raise ValueError("incompatible added numerator profile")
        for i in divs:
            if not i:
                continue
            prior = lines[i - 1].replace(",", " ").split()
            op = lines[i].replace(",", " ").split()
            if (len(prior) == len(op) == 4 and prior[0] == "add.s"
                    and prior[1] == prior[2] == op[2]
                    and prior[3] == op[1] == op[3] and op[2] != op[3]):
                paired.add(i)
        if len(paired) != 1:
            raise ValueError("expected one in-place add and divide pair")
    if keep_converted_sources:
        # A conversion immediately feeding either input can stay adjacent
        # to its division. An intervening integer instruction breaks the pair.
        if (keep_cvt_div or keep_div_pairs or count_div_add or count_div_mul
                or keep_return_div or idle_slots != 2):
            raise ValueError("incompatible conversion spacing options")
        for i in divs:
            prior = lines[i - 1].replace(",", " ").split() if i else []
            op = lines[i].replace(",", " ").split()
            if len(prior) == 3 and prior[0] == "cvt.s.w":
                if len(op) != 4 or prior[1] not in op[2:]:
                    raise ValueError("expected a converted division input")
                paired.add(i)
        if not paired:
            raise ValueError("no converted division inputs")
    if reuse_scale_divisor:
        # A constant scale load followed by a numerator load needs no extra
        # idle slot. Reusing the divisor after reloading the numerator takes one.
        if len(divs) != 2 or idle_slots != 1 or paired or adjusted_div is not None:
            raise ValueError("expected two scale divisions with one idle slot")
        first, second = sorted(divs)
        if first < 3 or second < first + 3:
            raise ValueError("missing scale or numerator load")
        scale = lines[first - 3].replace(",", " ").split()
        for i in (first, second):
            load = lines[i - 2].replace(",", " ").split()
            op = lines[i].replace(",", " ").split()
            if (len(op) != 4 or len(load) != 3 or len(scale) != 3
                    or scale[0] != "li.s" or scale[1] != op[3] or op[1] == op[3]
                    or load[0] != "l.s" or load[1] != op[2] or op[2] == op[3]
                    or lines[i - 1].strip() != "#nop"):
                raise ValueError("expected a common scale and two loaded numerators")
        paired.add(first)
    if keep_loaded_divisor or keep_loaded_numerator:
        # Ps2EeAs supplies the interlock for a freshly loaded division input.
        if keep_loaded_divisor and keep_loaded_numerator:
            raise ValueError("only one input can be the immediate load")
        operand = 2 if keep_loaded_numerator else 3
        # The other division in this pair still needs two idle slots.
        if len(divs) != 2 or idle_slots != 2 or paired or adjusted_div is not None or keep_cvt_div:
            raise ValueError("expected two independent divisions")
        for i in divs:
            if i < 2 or lines[i - 1].strip() != "#nop":
                continue
            load = lines[i - 2].replace(",", " ").split()
            op = lines[i].replace(",", " ").split()
            if len(load) == 3 and load[0] == "li.s" and len(op) == 4 and op[0] == "div.s" and load[1] == op[operand]:
                paired.add(i)
        if len(paired) != 1:
            raise ValueError("expected one immediate division input load")
    if keep_cvt_div:
        if keep_cvt_div not in (1, 2) or len(divs) != 2:
            raise ValueError("expected a selected division in a pair")
        converted = set()
        for i in divs:
            previous = lines[i - 1].split() if i else []
            if len(previous) >= 2 and previous[0] == "cvt.s.w":
                dst = previous[1].split(",")[0]
                operands = lines[i].split(None, 1)[1].replace(" ", "").split(",")
                if len(operands) == 3 and operands[1] == dst:
                    converted.add(i)
        if converted != {sorted(divs)[keep_cvt_div - 1]}:
            raise ValueError("unexpected converted numerator or division order")
        paired.update(converted)
    if count_ratio_slots:
        # Two indexed ratios use the same converted total. The first
        # division follows conversion of the other numerator and an index
        # shift. The second follows the reloaded divisor and an address add.
        if len(divs) != 2 or paired or adjusted_div is not None or idle_slots != 2:
            raise ValueError("expected two independent ratio divisions")
        first, second = sorted(divs)
        ops = [line.replace(",", " ").split() for line in lines]
        if (first < 7 or second - first < 4 or second + 1 >= len(ops)
                or any(len(ops[k]) != 4 for k in (first, second, first - 1, second - 1))
                or ops[first - 1][0] != "sll" or ops[first - 1][3] != "2"
                or ops[second - 1][0] != "addu"
                or ops[first - 7][:1] != ["l.s"]
                or len(ops[first - 7]) != 3 or len(ops[second - 3]) != 3
                or ops[second - 3][0] != "l.s" or ops[first - 7][2] != ops[second - 3][2]
                or ops[first - 6] != ["cvt.s.w", ops[first][3], ops[first - 7][1]]
                or ops[first - 2] != ["cvt.s.w", ops[second][2], ops[second][2]]
                or ops[second - 2] != ["cvt.s.w", ops[second][3], ops[second - 3][1]]
                or ops[second + 1][:2] != ["s.s", ops[second][1]]):
            raise ValueError("unexpected converted ratio inputs or indexing")
        adjusted_div = first
        paired.add(second)
    for i, line in enumerate(lines):
        directive = line.split()
        if directive[:2] == [".set", "noreorder"]:
            noreorder = True
        elif directive[:2] == [".set", "reorder"]:
            noreorder = False
        elif directive and directive[0] in ("div.s", "sqrt.s"):
            if noreorder:
                raise ValueError("cannot pad a floating-point op inside .set noreorder")
            if i not in paired:
                result.extend(["\tnop"] * (idle_slots - int(i == adjusted_div)))
        result.append(line)
    return "\n".join(result) + "\n"


def schedule_absolute_clear(text: str, absolute: set[str]) -> str:
    """Repair a two-word SW macro in a JAL delay slot for Ps2EeAs.

    Move the low half of an argument address across independent stores.
    Keep the original store order. Only accept explicitly absolute targets,
    whose expansion clobbers AT. Reject unrecognized compiler output.
    """
    lines = text.splitlines()
    fixed = set()
    for i in range(3, len(lines) - 2):
        if not re.fullmatch(r"\s*jal\s+\w+", lines[i]):
            continue
        clear = re.fullmatch(r"\s*sw\s+\$0,(\w+)", lines[i + 1])
        if not clear or clear[1] not in absolute:
            continue
        if ([line.split() for line in lines[i-2:i]] != [[".set", "noreorder"], [".set", "nomacro"]]
                or [line.split() for line in lines[i+2:i+4]] != [[".set", "macro"], [".set", "reorder"]]
                or clear[1] in fixed):
            raise ValueError("unexpected absolute clear delay slot")
        j = i - 3
        while j > 0 and re.fullmatch(r"\s*sw\s+\$(?:[02-9]|[12][0-9]|30),\w+", lines[j]):
            j -= 1
        low = re.fullmatch(r"\s*addiu\s+(\$[4-9]|\$1[01]),\1,%lo\((\w+)\)\s*(?:#.*)?", lines[j])
        if (not low or j == 0 or not re.fullmatch(
                rf"\s*lui\s+{re.escape(low[1])},%hi\({low[2]}\)\s*(?:#.*)?", lines[j-1])
                or any(low[1] + "," in line for line in lines[j+1:i-2])):
            raise ValueError("no independent address for JAL delay slot")
        lines[j:i+2] = lines[j+1:i-2] + [lines[i+1]] + lines[i-2:i+1] + [lines[j]]
        fixed.add(clear[1])
    if fixed != absolute:
        raise ValueError("missing absolute clear delay slot")
    return "\n".join(lines) + "\n"


def schedule_ee_pulse_setup(source: str) -> str:
    """Schedule independent call arguments and preserve the shared FP wait slot."""
    import re

    lines = source.splitlines(keepends=True)
    code = [" ".join(line.partition("#")[0].split()) for line in lines]
    saved = r"\$(?:1[6-9]|2[0-3])"
    call = re.compile(
        rf"move \$4,{saved}\nmovn \$5,{saved},{saved}\n"
        r"\.set noreorder\n\.set nomacro\njal \w+\nmove \$6,\$0\n"
        r"\.set macro\n\.set reorder"
    )
    calls = []
    waits = []
    reorder = True
    for i, line in enumerate(code):
        if line in (".set noreorder", ".set reorder"):
            reorder = line == ".set reorder"
        if not reorder:
            continue
        if line.startswith("move $4,") and call.fullmatch("\n".join(code[i:i + 8])):
            calls.append(i)
        transfer = re.fullmatch(r"mtc1 \$0,(\$f\d+)", line)
        if not transfer or i < 6 or i + 2 >= len(lines):
            continue
        label = re.fullmatch(r"(\$L\d+):", code[i + 1])
        if (label and re.fullmatch(r"c\.le\.s \$f\d+," + re.escape(transfer[1]), code[i + 2])
                and code[i - 6] == "bc1fl " + label[1]
                and re.fullmatch(rf"li {saved},1", code[i - 5])
                and code[i - 4:i - 1] == [".set macro", ".set reorder", ""]
                and re.fullmatch(r"\$L\d+:", code[i - 1])):
            waits.append(i + 2)
    if len(calls) != 1 or len(waits) != 1:
        raise ValueError("expected one independent argument pair and one shared FP wait")
    # The conditional move reads only saved registers. Both arguments are
    # established before the callee starts, including the one in the delay slot.
    i = calls[0]
    lines[i], lines[i + 5] = lines[i + 5], lines[i]
    # Let both paths enter the transfer interlock. Without an explicit wait
    # ee-as puts the label on the comparison after its automatically added nop.
    lines.insert(waits[0], "\tnop\n")
    return "".join(lines)


def expand_ee_packed_literal(source: str) -> str:
    """Expand one dli using two left-aligned halfwords and a short tail."""
    import re

    lines = source.splitlines(keepends=True)
    expanded = 0
    ordered = False
    for i, line in enumerate(lines):
        code = line.split("#", 1)[0].strip()
        if code.split() in ([".set", "noreorder"], [".set", "reorder"]):
            ordered = code.split()[1] == "noreorder"
        match = re.fullmatch(r"dli\s+(\$(?:[1-9]|[12]\d|3[01])),\s*(0x[\da-fA-F]+)", code)
        if not match or ordered:
            continue
        reg, raw = match.groups()
        value = int(raw, 16)
        shift = value.bit_length() - 32
        if not 0 < shift < 16:
            continue
        high = value >> (shift + 16)
        middle = (value >> shift) & 0xffff
        low = value & ((1 << shift) - 1)
        if not middle or not low:
            continue
        lines[i] = (f"\tori\t{reg},$0,{high}\n"
                    f"\tdsll\t{reg},{reg},16\n"
                    f"\tori\t{reg},{reg},{middle}\n"
                    f"\tdsll\t{reg},{reg},{shift}\n"
                    f"\tori\t{reg},{reg},{low}\n")
        expanded += 1
    if expanded != 1:
        raise ValueError("expected a single packed doubleword literal")
    return "".join(lines)


def expand_ee_shifted_literal(source: str) -> str:
    """Use the SN left-aligned high halfword form of a sparse 64-bit dli."""
    import re

    lines = source.splitlines(keepends=True)
    expanded = 0
    ordered = False
    for i, line in enumerate(lines):
        fields = line.split("#", 1)[0].split()
        if fields in ([".set", "noreorder"], [".set", "reorder"]):
            ordered = fields[1] == "noreorder"
        match = re.fullmatch(r"dli\s+(\$\d+),\s*(0x[\da-fA-F]+)", line.split("#", 1)[0].strip())
        if not match or ordered:
            continue
        reg, raw = match.groups()
        value = int(raw, 16)
        shift = value.bit_length() - 16
        if not 16 < shift < 32 or value & ((1 << shift) - 1) & ~0xffff:
            continue
        lines[i] = (f"\tori\t{reg},$0,{value >> shift}\n"
                    f"\tdsll\t{reg},{reg},{shift}\n"
                    f"\tori\t{reg},{reg},{value & 0xffff}\n")
        expanded += 1
    if expanded != 1:
        raise ValueError("expected a single shifted doubleword literal")
    return "".join(lines)


def keep_independent_single_ops(source: str) -> str:
    """Avoid ee-as treating adjacent single-precision registers as one double."""
    import re

    lines = source.splitlines(keepends=True)
    ordered = False
    changes = 0
    for i, line in enumerate(lines[:-1]):
        op = line.strip().split()
        if op == [".set", "noreorder"]:
            ordered = True
        elif op == [".set", "reorder"]:
            ordered = False
        if ordered:
            continue
        load = re.fullmatch(r"mtc1\s+\$0,\s*\$f(\d+)", line.strip())
        if load:
            use = re.fullmatch(r"mul\.s\s+\$f(\d+),\s*\$f(\d+),\s*\$f(\d+)", lines[i + 1].strip())
        else:
            load = re.fullmatch(r"li\.s\s+\$f(\d+),\s*[-+.\deE]+", line.strip())
            use = re.fullmatch(r"s\.s\s+\$f(\d+),\s*-?\d+\(\$sp\)", lines[i + 1].strip())
        if not load or not use:
            continue
        written = int(load[1])
        operands = {int(reg) for reg in use.groups()}
        if written in operands or (written ^ 1) not in operands:
            continue
        lines[i] = "\t.set\tnoreorder\n" + line
        lines[i + 1] += "\t.set\treorder\n"
        changes += 1
    if not changes:
        raise ValueError("no independent single-precision register pairs")
    return "".join(lines)


def preserve_ee_conversion_transfer(asm_text: str) -> str:
    """Keep the compiler's direct float-to-int transfer before an integer compare."""
    lines = asm_text.splitlines(keepends=True)
    sites = []
    reorder = True
    for i, line in enumerate(lines):
        op = line.split("#", 1)[0].split()
        if op == [".set", "noreorder"]:
            reorder = False
        elif op == [".set", "reorder"]:
            reorder = True
        if not op or op[0] != "mfc1":
            continue
        if not reorder or i == 0 or i + 2 >= len(lines):
            raise ValueError("unexpected transfer context")
        cvt = re.fullmatch(r"cvt\.w\.s\s+(\$f\d+),\$f\d+", lines[i - 1].strip())
        move = re.fullmatch(r"mfc1\s+(\$[1-9]\d?),(\$f\d+)", line.strip())
        compare = re.fullmatch(r"slt\s+\$\d+,\$\d+,(\$\d+)", lines[i + 2].strip())
        if (not cvt or not move or not compare or lines[i + 1].strip() != "#nop"
                or cvt[1] != move[2] or move[1] != compare[1]):
            raise ValueError("expected conversion, transfer and signed comparison")
        sites.append(i)
    if len(sites) != 1:
        raise ValueError("expected exactly one conversion transfer")
    site = sites[0]
    # Leave the producer and consumer in their original scheduling regions.
    lines[site] = "\t.set\tnoreorder\n" + lines[site] + "\t.set\treorder\n"
    return "".join(lines)


def pad_r5900_short_loops(asm_text: str, min_words_to_branch: int = 4) -> str:
    """Pad backward conditional branches to match retail SN Ps2EeAs 6-word loops.

    Retail UYA's SN assembler inserts NOPs before any backward conditional branch
    whose target label is fewer than 4 instructions earlier (yielding 4 pre-branch
    instructions + 1 branch + 1 delay slot = 6 words total), whereas ProDG 3.01
    Ps2EeAs pads to 7 words. Running this pass and assembling with ProDG GNU
    ee-as reproduces retail 6-word short-loop padding cleanly.
    """
    lines = asm_text.splitlines()
    out: list[str] = []
    label_pos: dict[str, int] = {}
    insn_count = 0
    in_noreorder = False
    for line in lines:
        stripped = line.split("#", 1)[0].strip()
        if not stripped:
            out.append(line)
            continue
        m_lbl = re.match(r"^([.$A-Za-z_][\w.$]*):(.*)$", stripped)
        if m_lbl:
            label_pos[m_lbl.group(1)] = insn_count
            rest = m_lbl.group(2).strip()
            if not rest:
                out.append(line)
                continue
            stripped = rest
        if stripped.startswith("."):
            if re.match(r"^\.set\s+noreorder\b", stripped):
                in_noreorder = True
            elif re.match(r"^\.set\s+reorder\b", stripped):
                in_noreorder = False
            out.append(line)
            continue
        parts = stripped.split(None, 1)
        mnem = parts[0]
        if mnem in _R5900_COND_BRANCHES and len(parts) > 1:
            target = parts[1].split(",")[-1].strip()
            if target in label_pos:
                span = insn_count - label_pos[target]
                if span < min_words_to_branch:
                    n_nops = min_words_to_branch - span
                    for _ in range(n_nops):
                        out.append("\tnop")
                    insn_count += n_nops
        out.append(line)
        insn_count += 2 if (not in_noreorder and mnem in _R5900_DELAY_SLOT_INSNS) else 1
    return "\n".join(out) + "\n"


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
                "ps2eeas": "ps2eeas" in profile_name,
                "eeas_loop6": "eeas_loop6" in profile_name,
                "hoist_externs": profile_name.endswith("_hoist"),
                "as_flags": [f"-G{g}" for g in (0, 1, 8, 16, 32, 64) if profile_name.endswith(f"_g{g}")],
            }
            if "_eeas_loop6_mips4_" in profile_name:
                # Retain the R5900 compiler target. The assembler's MIPS IV
                # scheduling avoids an extra NOP between mtc1 to f21 and
                # an independent single-precision store from f20.
                profile["as_flags"].append("-mips4")
            if "_eeas_loop6_keep_" in profile_name:
                # ProDG ee-as -g disables NOP removal and branch swapping.
                profile["as_flags"].append("-g")
            hoist_m = HOIST_ONLY_MARKER_RE.search(source.read_text(encoding="utf-8")[:1024])
            if hoist_m:
                profile["hoist_only"] = hoist_m.group(1).split()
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
        if profile.get("ps2eeas") or profile.get("eeas_loop6"):
            use_eeas_loop6 = bool(profile.get("eeas_loop6"))
            asm_bin = PRODG_EE_AS if use_eeas_loop6 else PS2EEAS
            if not asm_bin.exists():
                raise FileNotFoundError(f"missing assembler: {asm_bin}")
            stage_root = Path("/tmp/uya_ps2eeas_stage")
            stage_root.mkdir(parents=True, exist_ok=True)
            key = hashlib.md5(relative.encode("utf-8")).hexdigest()[:12]
            tmp_s = stage_root / f"{key}.s"
            tmp_o = stage_root / f"{key}.o"
            env = dict(os.environ)
            env["TMPDIR"] = str(stage_root)
            subprocess.run(
                [
                    str(PRODG_EE_GCC),
                    "-S",
                    *profile["flags"],
                    "-I",
                    str(UYA_ROOT / "code" / "include"),
                    "-I",
                    str(UYA_ROOT / "code" / "overlays" / NAME),
                    str(source),
                    "-o",
                    str(tmp_s),
                ],
                cwd=UYA_ROOT,
                env=env,
                check=True,
            )
            if profile.get("hoist_externs"):
                s_lines = tmp_s.read_text(encoding="utf-8").splitlines()
                ext_lines = [l for l in s_lines if re.match(r"^\s*\.extern\s+", l)]
                other_lines = [l for l in s_lines if not re.match(r"^\s*\.extern\s+", l)]
                tmp_s.write_text("\n".join(ext_lines + other_lines) + "\n", encoding="utf-8")
            elif profile.get("hoist_only"):
                hoist_syms = set(profile["hoist_only"])
                s_lines = tmp_s.read_text(encoding="utf-8").splitlines()
                ext_lines = []
                other_lines = []
                for l in s_lines:
                    m_ext = re.match(r"^\s*\.extern\s+(\w+)\s*,", l)
                    if m_ext:
                        if m_ext.group(1) in hoist_syms:
                            ext_lines.append(l)
                        elif not use_eeas_loop6:
                            other_lines.append(l)
                    else:
                        other_lines.append(l)
                # GNU ee-as needs .file first to retain the function size from
                # .ent/.end. Hoist small-data declarations just after it.
                pos = int(bool(use_eeas_loop6 and other_lines and other_lines[0].lstrip().startswith(".file")))
                if use_eeas_loop6 and profile_name and profile_name.endswith("_g1"):
                    # -G1 keeps LI.S out of .lit4. Mark just the selected
                    # absolute linker symbols as small for ee-as. This is
                    # a placement hint only, with no storage allocated here.
                    if len(ext_lines) != len(hoist_syms):
                        raise ValueError("missing small-data declaration")
                    ext_lines = [re.sub(r",\s*\d+\s*$", ", 1", line) for line in ext_lines]
                other_lines[pos:pos] = ext_lines
                tmp_s.write_text("\n".join(other_lines) + "\n", encoding="utf-8")
            elif use_eeas_loop6:
                s_lines = tmp_s.read_text(encoding="utf-8").splitlines()
                other_lines = [l for l in s_lines if not re.match(r"^\s*\.extern\s+", l)]
                tmp_s.write_text("\n".join(other_lines) + "\n", encoding="utf-8")
            if profile.get("absolute_clears"):
                scheduled = schedule_absolute_clear(
                    tmp_s.read_text(encoding="utf-8"), profile["absolute_clears"])
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile.get("gprel_aliases"):
                aliases = profile["gprel_aliases"]
                in_nomacro = False
                used_aliases = set()
                address_size = profile.get("gp_address_size")
                out_lines = []
                for line in tmp_s.read_text(encoding="utf-8").splitlines():
                    stripped = line.strip()
                    if stripped == ".set\tnomacro" or stripped == ".set nomacro":
                        in_nomacro = True
                    elif stripped == ".set\tmacro" or stripped == ".set macro":
                        in_nomacro = False
                    elif address_size:
                        # Redirect only a bare LA operand. An indexed or
                        # constant-offset reference keeps the absolute symbol.
                        ref = re.fullmatch(r"la\s+\$\d+,\s*(\w+)", stripped)
                        if ref and ref[1] in aliases:
                            alias = aliases[ref[1]]
                            used_aliases.add(alias)
                            line = line.rstrip()[:-len(ref[1])] + alias
                    elif in_nomacro:
                        for sym, alias in aliases.items():
                            new_line = re.sub(rf"\b{re.escape(sym)}\b", alias, line)
                            if new_line != line:
                                used_aliases.add(alias)
                                line = new_line
                    out_lines.append(line)
                # With -G1, mark the overlay GP aliases as small without placing
                # four-byte float constants in .lit4. The load width is unchanged.
                alias_size = 1 if use_eeas_loop6 and "-G1" in profile.get("as_flags", []) else 4
                declarations = [f"\t.extern\t{alias}, {alias_size}" for alias in sorted(used_aliases)]
                # GNU as needs the alias size before first use and .file first.
                if address_size:
                    if used_aliases != set(aliases.values()):
                        raise ValueError(f"missing GP address load in {relative}")
                    # Sony's assembler needs the size before the LA.
                    out_lines[:0] = [f"\t.extern\t{alias}, {address_size}"
                                     for alias in sorted(used_aliases)]
                elif use_eeas_loop6:
                    pos = int(bool(out_lines and out_lines[0].lstrip().startswith(".file")))
                    out_lines[pos:pos] = declarations
                else:
                    out_lines.extend(declarations)
                tmp_s.write_text("\n".join(out_lines) + "\n", encoding="utf-8")
            if profile_name and "_quadframe_" in profile_name:
                frame = layout_ee_quad_frame(tmp_s.read_text(encoding="utf-8"), leaf="_leaf_" in profile_name,
                                             branch_restores="_branch_" in profile_name,
                                         surface_probes="_surfaceprobes_" in profile_name)
                tmp_s.write_text(frame, encoding="utf-8")
            if profile_name and ("_quadentry_" in profile_name or "_quadexit_" in profile_name):
                scheduled = schedule_ee_quad_packet_frame(
                    tmp_s.read_text(encoding="utf-8"), entry="_quadentry_" in profile_name)
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_burstfields_" in profile_name:
                scheduled = schedule_ee_burst_fields(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_billboard_" in profile_name:
                scheduled = schedule_ee_billboard_setup(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_fpu2_orbit_" in profile_name:
                scheduled = schedule_ee_orbit_loads(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_maskslots_" in profile_name:
                scheduled = schedule_ee_color_masks(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_framesaves_" in profile_name:
                scheduled = schedule_ee_frame_setup(tmp_s.read_text(encoding="utf-8"))
                if "_divindex_" in profile_name:
                    scheduled = pad_ee_index_divisions(scheduled)
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile.get("schedule_damage_burst"):
                scheduled = schedule_ee_damage_burst(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile.get("schedule_burst_arguments"):
                scheduled = schedule_ee_burst_arguments(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_vectorpair_" in profile_name:
                scheduled = schedule_ee_vector_pair(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_fieldstores_" in profile_name:
                scheduled = schedule_ee_field_stores(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_spawnargs_" in profile_name:
                scheduled = schedule_ee_spawn_arguments(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_cameraloads_" in profile_name:
                scheduled = schedule_ee_camera_loads(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and ("_widgetstores_" in profile_name or "_outstores_" in profile_name):
                scheduled = schedule_ee_scalar_stores(
                    tmp_s.read_text(encoding="utf-8"), outgoing="_outstores_" in profile_name)
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and ("_loopargs_" in profile_name or "_transitionargs_" in profile_name):
                scheduled = schedule_ee_track_arguments(
                    tmp_s.read_text(encoding="utf-8"), loop="_loopargs_" in profile_name)
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_startargs_" in profile_name:
                scheduled = schedule_ee_track_start(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_history_" in profile_name:
                scheduled = schedule_ee_history_vectors(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_aimscan_" in profile_name:
                scheduled = schedule_ee_aim_scan(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_shotowner_" in profile_name:
                scheduled = forward_ee_shot_owner(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_debris_" in profile_name:
                scheduled = schedule_ee_debris_stores(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_caption_" in profile_name:
                scheduled = schedule_ee_caption_window(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_padcursors_" in profile_name:
                scheduled = allocate_ee_pad_draw_cursors(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_volumeblend_" in profile_name:
                scheduled = schedule_ee_volume_blend(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile.get("schedule_carousel_buffers"):
                scheduled = schedule_ee_carousel_buffers(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_widgetframe_" in profile_name:
                scheduled = schedule_ee_widget_frame(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_sparkloop_" in profile_name:
                scheduled = allocate_ee_spark_loop(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_sideprobe_" in profile_name:
                scheduled = schedule_ee_side_probes(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_bindingformats_" in profile_name:
                scheduled = schedule_ee_binding_formats(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_vehiclefields_" in profile_name:
                scheduled = schedule_ee_vehicle_fields(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile.get("schedule_view_dividers"):
                scheduled = schedule_ee_view_dividers(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile.get("schedule_id_cache"):
                scheduled = schedule_ee_id_cache(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name == "g16_opt_stack_vu0_orbit_eeas_loop6_g1":
                scheduled = schedule_ee_pickup_orbit(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_eventbits_" in profile_name:
                scheduled = fold_ee_event_mask(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_notifyevent_" in profile_name:
                scheduled = schedule_ee_event_notification(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_burstcursor_" in profile_name:
                scheduled = schedule_ee_burst_cursors(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_camconstants_" in profile_name:
                scheduled = schedule_ee_camera_constants(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_deferredindex_" in profile_name:
                scheduled = schedule_ee_deferred_index(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile.get("schedule_family_slot"):
                scheduled = schedule_ee_family_slot(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile.get("schedule_gui_arena"):
                scheduled = schedule_ee_gui_arena(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile.get("schedule_path_search"):
                scheduled = schedule_ee_path_search(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_ringhistory_" in profile_name:
                scheduled = schedule_ee_ring_history(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_scriptedview_" in profile_name:
                scheduled = schedule_ee_scripted_camera(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_bindingwidth_" in profile_name:
                scheduled = schedule_ee_binding_width(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile.get("schedule_stream_directory"):
                scheduled = schedule_ee_stream_directory(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile.get("schedule_gameplay_loops"):
                scheduled = schedule_ee_gameplay_loops(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_childpackets_" in profile_name:
                scheduled = schedule_ee_child_packets(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_atlascolors_" in profile_name:
                scheduled = schedule_ee_atlas_colors(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_streamslot_" in profile_name:
                scheduled = schedule_ee_stream_slot(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_viewportlayout_" in profile_name:
                scheduled = schedule_ee_viewport(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_spritefields_" in profile_name:
                scheduled = schedule_ee_sprite_fields(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile.get("schedule_terrain_packets"):
                scheduled = schedule_ee_terrain_packets(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_displaystrips_" in profile_name:
                scheduled = schedule_ee_display_strips(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_emitters_" in profile_name:
                scheduled = schedule_ee_emitter_setup(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_beamquads_" in profile_name:
                scheduled = schedule_ee_beam_quads(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_minesparks_" in profile_name:
                scheduled = schedule_ee_mine_sparks(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile.get("schedule_anim_texture"):
                scheduled = schedule_ee_anim_texture(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_reversepair_" in profile_name:
                scheduled = schedule_ee_reverse_pair(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_impactburst_" in profile_name:
                scheduled = schedule_ee_impact_burst(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_sphereresult_" in profile_name:
                scheduled = schedule_ee_sphere_result(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_wrappi_" in profile_name:
                scheduled = schedule_ee_wrap_pi(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_phasepart_" in profile_name:
                scheduled = schedule_ee_phase_particle(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_gifpages_" in profile_name:
                scheduled = schedule_ee_gif_pages(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_axisfade_" in profile_name:
                scheduled = schedule_ee_axis_fade(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_axisopacity_" in profile_name:
                scheduled = schedule_ee_axis_opacity(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_busywait_" in profile_name:
                scheduled = schedule_ee_busy_wait(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_contactbits_" in profile_name:
                scheduled = schedule_ee_contact_bits(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_viewportquad_" in profile_name:
                scheduled = schedule_ee_viewport_quad(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_lockrings_" in profile_name:
                scheduled = schedule_ee_lock_on_rings(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_stateburst_" in profile_name:
                scheduled = schedule_ee_state_burst(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_blitzimpact_" in profile_name:
                scheduled = schedule_ee_blitz_impact(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_scatterprobes_" in profile_name:
                scheduled = schedule_ee_scatter_probes(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_pathribbon_" in profile_name:
                scheduled = schedule_ee_path_ribbon(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_branch_surfaceprobes_" in profile_name:
                scheduled = schedule_ee_surface_probes(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_effectcorners_" in profile_name:
                scheduled = schedule_ee_effect_corners(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_fourquads_" in profile_name:
                scheduled = schedule_ee_four_quads(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile.get("schedule_stack_argument"):
                scheduled = schedule_ee_stack_argument(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_stripsetup_" in profile_name:
                scheduled = schedule_ee_strip_setup(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_indexfloat_" in profile_name:
                scheduled = schedule_ee_index_float(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_storeloop_" in profile_name:
                scheduled = schedule_ee_store_loop(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            if profile_name and "_scalarret_" in profile_name:
                scheduled = schedule_ee_scalar_return(tmp_s.read_text(encoding="utf-8"))
                tmp_s.write_text(scheduled, encoding="utf-8")
            fpu_profile = profile_name or ""
            if profile.get("pad_fpu") or profile.get("keep_cvt_div") or "_fpu2_" in fpu_profile or "_fpu1_" in fpu_profile:
                padded = pad_ee_fpu_ops(
                    tmp_s.read_text(encoding="utf-8"),
                    reuse_scale_divisor="_divscale_" in fpu_profile,
                    keep_div_pairs="_keeppairs_" in fpu_profile,
                    count_doubled_divisor="_divdouble_" in fpu_profile,
                    count_div_add="_divadd_" in fpu_profile,
                    count_sqrt_zero="_sqrtzero_" in fpu_profile,
                    count_div_zero="_divzero_" in fpu_profile,
                    count_div_move="_divmove_" in fpu_profile,
                    count_div_steps="_divsteps_" in fpu_profile,
                    keep_length_reciprocal=profile.get("keep_length_reciprocal", False),
                    count_div_sub=profile.get("count_div_sub", False) or "_divsub_" in fpu_profile,
                    count_div_mul="_divmul_" in fpu_profile,
                    keep_return_div="_divret_" in fpu_profile,
                    keep_constant_numerator="_divnum_" in fpu_profile,
                    count_div_load="_divload_" in fpu_profile,
                    count_ratio_slots=profile.get("count_ratio_slots", False),
                    count_div_address="_divla_" in fpu_profile,
                    keep_constant_div="_divconst_" in fpu_profile,
                    sqrt_only="_sqrtonly_" in fpu_profile,
                    keep_added_numerator="_addsrc_" in fpu_profile,
                    count_bar_ratios=profile.get("count_bar_ratios", False),
                    count_text_extents=profile.get("count_text_extents", False),
                    keep_subtracted_numerator="_subsrc_" in fpu_profile,
                    keep_converted_sources="_cvtsrc_" in fpu_profile,
                    keep_loaded_divisor=profile.get("keep_loaded_divisor", False),
                    keep_loaded_numerator="_immnum_" in fpu_profile,
                    keep_cvt_div=profile.get("keep_cvt_div", 0),
                    idle_slots=1 if "_fpu1_" in fpu_profile else 2,
                )
                if "_minevelocity_" in fpu_profile:
                    padded = schedule_ee_mine_velocity(padded)
                if "_recordpoints_" in fpu_profile:
                    padded = schedule_ee_record_points(padded)
                if "_teambeam_" in fpu_profile:
                    padded = schedule_ee_team_beam(padded)
                if "_chainproj_" in fpu_profile:
                    padded = schedule_ee_chain_projection(padded)
                if "_parttint_" in fpu_profile:
                    padded = schedule_ee_particle_tint(padded)
                if "_spherefade_" in fpu_profile:
                    padded = schedule_ee_sphere_fade(padded)
                if "_texturefade_" in fpu_profile:
                    padded = schedule_ee_texture_fade(padded)
                if "_texturereflect_" in fpu_profile:
                    padded = schedule_ee_texture_reflect(padded)
                if "_driftchildren_" in fpu_profile:
                    padded = schedule_ee_drift_children(padded)
                tmp_s.write_text(padded, encoding="utf-8")
            if profile_name and "_single_pulse_" in profile_name:
                tmp_s.write_text(schedule_ee_pulse_setup(tmp_s.read_text(encoding="utf-8")), encoding="utf-8")
            if profile_name and "_single_shifted_" in profile_name:
                tmp_s.write_text(expand_ee_shifted_literal(tmp_s.read_text(encoding="utf-8")), encoding="utf-8")
            if profile_name and "_eeas_loop6_packed_" in profile_name:
                tmp_s.write_text(expand_ee_packed_literal(tmp_s.read_text(encoding="utf-8")), encoding="utf-8")
            if profile_name and "_eeas_loop6_transfer_" in profile_name:
                tmp_s.write_text(preserve_ee_conversion_transfer(tmp_s.read_text(encoding="utf-8")), encoding="utf-8")
            if profile_name and "_eeas_loop6_single_" in profile_name:
                tmp_s.write_text(keep_independent_single_ops(tmp_s.read_text(encoding="utf-8")), encoding="utf-8")
            if use_eeas_loop6:
                tmp_s.write_text(pad_r5900_short_loops(tmp_s.read_text(encoding="utf-8")), encoding="utf-8")
            win_o = subprocess.check_output(["wslpath", "-w", str(tmp_o)], text=True).strip()
            win_s = subprocess.check_output(["wslpath", "-w", str(tmp_s)], text=True).strip()
            as_flags = list(profile.get("as_flags", []))
            if use_eeas_loop6:
                as_flags = ["-EL", "-mcpu=5900", *as_flags]
            subprocess.run([str(asm_bin), *as_flags, "-o", win_o, win_s], check=True)
            if profile.get("trim_rodata_tail"):
                import struct
                trim_n = profile["trim_rodata_tail"]
                elf = bytearray(tmp_o.read_bytes())
                e_shoff, = struct.unpack_from("<I", elf, 32)
                e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", elf, 46)
                str_off, str_sz = struct.unpack_from("<II", elf, e_shoff + e_shstrndx * e_shentsize + 16)
                shstr = bytes(elf[str_off:str_off + str_sz])
                for idx in range(e_shnum):
                    off = e_shoff + idx * e_shentsize
                    sh_name, sh_type, _, _, sh_offset, sh_size = struct.unpack_from("<IIIIII", elf, off)
                    name = shstr[sh_name:shstr.find(b"\x00", sh_name)].decode("ascii", errors="ignore")
                    if name == ".rodata":
                        assert sh_size >= trim_n
                        assert elf[sh_offset + sh_size - trim_n:sh_offset + sh_size] == b"\x00" * trim_n
                        struct.pack_into("<I", elf, off + 20, sh_size - trim_n)
                        break
                tmp_o.write_bytes(bytes(elf))
            shutil.copyfile(tmp_o, output)
        else:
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


def resolved_function_script() -> Path:
    """Keep generated fallback addresses from overriding newly linked C functions."""
    auto = BUILD_ROOT / "undefined_funcs_auto.txt"
    layout = YAML_CONFIG.read_text(encoding="utf-8")
    text = layout.split("- name: text", 1)[1]
    start = int(re.search(r"start:\s*(0x\w+)", text)[1], 16)
    vram = int(re.search(r"vram:\s*(0x\w+)", text)[1], 16)
    addresses = {vram + int(off, 16) - start
                 for off in re.findall(r"\[(0x\w+),\s*c,", text)}

    # Splat can emit func_ADDR for a call into the middle of an old ASM segment.
    # After splitting, the verifier checks that the C file defines that symbol.
    # Leave all other auto assignments intact, including external game functions.
    lines = []
    for line in auto.read_text(encoding="utf-8").splitlines():
        match = re.fullmatch(r"func_([0-9A-Fa-f]{8})\s*=\s*(0x[0-9A-Fa-f]+);", line)
        if match and int(match[1], 16) == int(match[2], 16) in addresses:
            continue
        lines.append(line)
    output = BUILD_ROOT / f"{NAME}.undefined_funcs.ld"
    output.write_text("\n".join(lines) + "\n", encoding="utf-8")
    return output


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
        "game/weapons/weaponPickupMapOClassToWeaponId.o(.rodata)": 0x0039E920,
        "game/weapons/weaponPickupMapWeaponIdToHeldOClass.o(.rodata)": 0x0039EA70,
        "game/weapons/weaponAvailabilityMapWeaponIdToBitIndex.o(.rodata)": 0x0039E3C0,
        "game/guber/weaponPickupMapWeaponIdToPickupOClass.o(.rodata)": 0x0039EA90,
        "game/guber/weaponPickupDamageOrProximityCallback.o(.rodata)": 0x0039EAB0,
        "game/sound/playerSoundTickPatternGroup.o(.rodata)": 0x0039CB30,
        "game/level/levelLoadAdvanceStagedBootstrap.o(.rodata)": 0x0039CE40,
        "game/ui/uiDrawModeChangePromptText.o(.rodata)": 0x0039D490,
        "game/ui/uiApplyModeChangePromptDecision.o(.rodata)": 0x0039D510,
        "game/ui/uiDrawFrameWidget.o(.rodata)": 0x0039D650,
        "game/guber/guberMobyRootHandleEvent.o(.rodata)": 0x0039E380,
        "game/vehicle/tankUpdate.o(.rodata)": 0x0039E560,
        "game/moby/chunkUpdate.o(.rodata)": 0x0039CB70,
        "game/effect/effectOClass18e1ChildUpdate.o(.rodata)": 0x0039E500,
        "game/weapon/weaponPickup1af3Update.o(.rodata)": 0x0039E520,
        "game/effect/shieldEffectEmitPreSpawnSparkles.o(.rodata)": 0x0039EB30,
        "game/camera/cameraCandidateCanReplaceActive.o(.rodata)": 0x0039CB50,
        "game/misc/func_00427560.o(.rodata)": 0x0039EC00,
        "game/effect/effectMultiTargetLinkCreateOClass1be6.o(.rodata)": 0x0039EBC0,
        "game/weapon/weaponImpactBurstUpdate.o(.rodata)": 0x0039EC20,
        "game/moby/mobyResolveDamageSourceKind.o(.rodata)": 0x0039D0C0,
        "game/va/vaPartType59UpdateOptionalLifetimeVu.o(.rodata)": 0x0039D440,
        "game/ui/uiDispatchModeChangePrompt.o(.rodata)": 0x0039D460,
        "game/mode/vaModeApplyPendingChange.o(.rodata)": 0x0039D240,
        "game/ui/uiUpdatePlayerPauseVisualMenuCore.o(.rodata)": 0x0039D590,
        "game/ui/uiBuildWidgetSpecListAlt.o(.rodata)": 0x0039D5B0,
        "game/ui/uiBuildWidgetSpecList.o(.rodata)": 0x0039D5D0,
        "game/ui/uiColorPreloadedImageMenuCell.o(.rodata)": 0x0039D5F0,
        "game/ui/uiBuildWidgetSpecListControls.o(.rodata)": 0x0039D610,
        "game/camera/cameraResolveModeOffset.o(.rodata)": 0x0039EC70,
        "game/camera/cameraSetPlayerModeRequest.o(.rodata)": 0x0039EC90,
        "game/misc/func_004B8010.o(.rodata)": 0x0039D630,
        "game/weapon/weaponAvailabilityMapSetupWeaponIdToBitIndex.o(.rodata)": 0x0039E420,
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
                    f"    {sec_name} 0x{vram:08X} : AT(0x{0x00800000 + idx * 0x1000:08X}) {{ build/overlays/level44_metropolis/code/overlays/level44_metropolis/{obj_sec}; }}"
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
            str(resolved_function_script()),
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
