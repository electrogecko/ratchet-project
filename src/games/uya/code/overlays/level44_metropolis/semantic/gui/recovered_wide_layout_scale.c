/* Recovered wide-screen layout scale mode and its byte flag (Task 18, gui/hud/matchHud
 * cluster -- not linked). Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

/* Three consecutive words, and retail addresses each of them a different way.
 * See "THREE ADJACENT WORDS, THREE ADDRESSING MODES" below -- they are three
 * separate symbols, not one struct. */
extern int   g_guiWideLayoutScaleMode;  /* 0x249250 -- gp+4368 here, absolute in mode */
extern float g_guiWideLayoutScaleA;     /* 0x249254 -- only ever `lui $1` absolute */
extern float g_guiWideLayoutScaleB;     /* 0x249258 -- written gp+4376, read absolutely
                                         * by guiAnimImageBehaviorRender; multiplies
                                         * scale.y, so this is the vertical scale */
extern unsigned char g_guiWideScaleFlag; /* 0x245240 -- gp-12032 at all four sites */

/* guiSetWideScaleFlag_Metropolis  0x4c43a0  8 bytes / 2 instructions
 * name     : TSV name retained.
 * contract : (int flag) -> void
 * confidence: high
 * matchable: yes -- scanned clean (see the cluster note's pre-batch triage)
 * risks    : none; the whole function is one store.
 *
 * ## THE STORE IS IN THE `jr` DELAY SLOT
 *
 *     jr   $31
 *     sb   $4,-12032($28)
 *
 * The store executes. A `jr` has no annulment -- only branch-likely forms annul --
 * so this is an ordinary leaf setter written in the delay slot by the scheduler.
 *
 * `sb` keeps only the low byte, so the flag is written truncated: passing 256 clears
 * it. The getter reads it back with `lbu`, so the round trip is `arg & 0xff`.
 */
void guiSetWideScaleFlag_Metropolis(int flag)
{
    g_guiWideScaleFlag = (unsigned char)flag;
}

/* guiGetWideScaleFlag_Metropolis  0x4c43a8  8 bytes / 2 instructions
 * name     : TSV name retained.
 * contract : (void) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none.
 *
 * `lbu`, so the result is zero-extended: 0..255, never negative.
 *
 * ## WHAT THE FLAG ACTUALLY GATES IS NOT DECIDED HERE
 *
 * Four sites touch `0x245240` in the whole overlay: this pair, plus reads in
 * `guiMeasureAnimBounds` (0x4c46c4) and `guiEmitAnimDrawPackets` (0x4c4c50). Both
 * readers are still open in this cluster's backlog, so the name stays the TSV's
 * until one of them is read. It is *not* the same thing as the layout scale mode
 * below -- different address, different width, different setter.
 */
int guiGetWideScaleFlag_Metropolis(void)
{
    return g_guiWideScaleFlag;
}

/* guiSetWideLayoutScaleMode_Metropolis  0x4c5548  72 bytes / 18 instructions
 * name     : TSV name retained.
 * contract : (int mode) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the two float outputs are named `A`/`B` rather than by axis. The one
 *            consumer that exists inside this overlay does not establish an axis --
 *            see the last section. Do not upgrade these names on the strength of the
 *            1.0769 value "looking horizontal".
 *
 * ## THE MODE WORD IS STORED IN A BRANCH DELAY SLOT, SO IT IS STORED EITHER WAY
 *
 *     bnez $4,0x4c5564
 *     sw   $4,4368($28)        <- delay slot of an ORDINARY bnez
 *
 * Not `bnezl`. Nothing is annulled; the raw argument reaches `0x249250` on both
 * paths. Reading this as "stored only when nonzero" would make mode 0 unobservable
 * through the getter, which is exactly backwards.
 *
 * The stored value is the **raw argument**, not a normalised 0/1. Its only caller,
 * `uiApplyWideLayoutScaleMode` (0x469660), happens to normalise first --
 * `sltu $4,$0,$4` in that function's own delay slot -- but that is the caller's
 * doing. The parameter is `int`.
 *
 * ## THE TWO CONSTANTS ARE SELECTED BY FALL-THROUGH, NOT BY A TERNARY ARM
 *
 * Both blocks materialise the wide value FIRST and then overwrite it with 1.0f on
 * the fall-through path:
 *
 *     lui $1,0x3f89 / ori $1,$1,0xd89d / mtc1 $1,$f0     ; f0 = 1.0769231f
 *     bnez $4,L1
 *     ...
 *     lui $1,0x3f80 / mtc1 $1,$f0                        ; f0 = 1.0f   (mode == 0)
 *   L1: store f0
 *
 * So the sense is: **nonzero mode keeps the wide constant; zero replaces it with
 * 1.0f.** Written as a ternary that names the wide value in the false arm, both
 * scales come out inverted and every wide-screen layout silently reverts.
 *
 *   | mode    | 0x249254 (A) | 0x249258 (B) |
 *   |---------|--------------|--------------|
 *   | nonzero | 1.0769231f   | 0.9f         |
 *   | zero    | 1.0f         | 1.0f         |
 *
 * `0x3f89d89d` is 1.0769231f (14/13 to float precision) and `0x3f666666` is 0.9f.
 * Both have their top bit clear, so `lui`/`ori` is the correct materialisation here
 * -- this is *not* the `dli`/`dsll`/`ori` case.
 *
 * ## THREE ADJACENT WORDS, THREE ADDRESSING MODES
 *
 * `0x249250`, `0x249254` and `0x249258` are consecutive, and a struct is the obvious
 * reading. The addressing says otherwise -- inside this one function:
 *
 *     sw   $4,4368($28)                 ; 0x249250   via $gp
 *     lui  $1,0x25 / swc1 $f0,-28076($1) ; 0x249254   absolute, never gp-relative
 *     swc1 $f0,4376($28)                ; 0x249258   via $gp
 *
 * A struct member reached from a `$gp`-relative base would not switch to an absolute
 * `lui` for the middle word and back again. Three separate symbols. This is the
 * seventh sighting of the split-addressing tell in this project.
 *
 * It also pins `$gp` independently: `modeOverlayRenderStatusPrompt` reads the mode
 * word absolutely as `0x250000 - 28080 = 0x249250`, and this function writes it as
 * `$gp + 4368`, giving `$gp = 0x248140` from two unrelated functions.
 *
 * ## B IS THE VERTICAL SCALE -- CORRECTED
 *
 * This file first said `0x249258` was write-only inside the overlay. **That was
 * wrong**, and it was wrong because the cross-reference was done by grepping the
 * displacement text: `-28076($1)` was searched for and `-28072($1)` was not.
 * `guiAnimImageBehaviorRender` (0x4c5b24) reads it and does exactly one thing with it:
 *
 *     lwc1 $f2,4($6)           ; the scale channel's SECOND lane
 *     lwc1 $f0,-28072($1)      ; 0x249258 = B
 *     mul.s $f2,$f2,$f0
 *
 * So B multiplies **scale.y**, which makes it the vertical scale -- 0.9 in wide mode,
 * squashing content vertically, which is what a 4:3 layout stretched to 16:9 needs.
 *
 * By symmetry A is then very likely the horizontal scale, and 1.0769231f is what it
 * would take to compensate. Still not named `ScaleX`, because A's own consumer does
 * not show an axis; but the balance of evidence has moved.
 *
 * A displacement is not a global. Resolve the base register.
 *
 * ## THE MODE WORD IS LOADED AND DISCARDED WHEREVER A SCALE IS USED -- THREE SITES
 *
 * `modeOverlayRenderStatusPrompt` does it twice (0x459e44, 0x459f34) and
 * `guiAnimImageBehaviorRender` once (0x4c5b2c). In all three the loaded register is
 * overwritten before it is read. Three independent functions with the same dead load
 * next to the same globals looks like a macro or an inline accessor whose result the
 * compiler dropped -- not three separate mistakes. Emit the load.
 *
 * ## THE ONE READER OF A DOES NOT ESTABLISH AN AXIS, AND LOADS THE MODE FOR NOTHING
 *
 * `modeOverlayRenderStatusPrompt` reads `A` at 0x459e30 and 0x459f20, in two
 * byte-identical blocks (a duplicated call, not a loop), each computing
 * `(int)(A * 100.0f + 0.5f + 0.0f)` -- 100 normally, 108 wide -- and passing it as
 * the eighth integer argument to the shared text-window setup at 0x456738, whose
 * other arguments are 240/480/76/436 bounds, 256, line height 16 and flags 3. Which
 * axis that argument is has not been read out, so `A` is not named `ScaleX`.
 *
 * Both blocks also load the mode word (`lw $2,-28080($2)`) into `$2` and then
 * overwrite `$2` with 3 without reading it. A dead load, twice, in delivered mode-
 * cluster work. Recorded here because it is evidence about this global; correcting
 * that file is the mode cluster's call.
 */
void guiSetWideLayoutScaleMode_Metropolis(int mode)
{
    g_guiWideLayoutScaleMode = mode;
    g_guiWideLayoutScaleA = mode ? 1.0769231f : 1.0f;
    g_guiWideLayoutScaleB = mode ? 0.9f : 1.0f;
}

/* guiGetWideLayoutScaleMode_Metropolis  0x4c5590  8 bytes / 2 instructions
 * name     : TSV name retained.
 * contract : (void) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none.
 *
 * `lw`, so the full stored word comes back -- including a value the caller above
 * never normalised. Its only caller is `guiDrawHudBracketCorners`, still open.
 */
int guiGetWideLayoutScaleMode_Metropolis(void)
{
    return g_guiWideLayoutScaleMode;
}
