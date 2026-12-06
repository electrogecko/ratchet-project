/* Recovered direct-call runtime-package relocation and the match-setup pulsing prompt
 * (Task 16, unnamed recovered-call tier -- not linked).
 * Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

extern void fontPrintCenteredScaledAlt_Metropolis(const char *text, int y, unsigned int colour,
                                                  int style, int slot, float scale); /* 0x4564e0 */

extern void *g_packageSection0Base;      /* 0x25ba00 */
extern void *g_packageSection1Table;     /* 0x248280, gp+0x140 */
extern void *g_packageSection2Table;     /* 0x248284, gp+0x144 */

extern int    g_matchPromptPulse;        /* 0x246840, gp-6400 */
extern int    g_matchPromptPulseDir;     /* 0x246844, gp-6396 */
extern float  g_matchPromptYScale;       /* 0x246848, gp-6392 */
extern int    g_matchPromptStyleTable[]; /* 0x2467a0, gp-6560 */
extern const char *g_matchPromptText;    /* 0x249698, gp+5464 */
extern int    g_matchPromptYBase;        /* 0x240484, loaded with lwc1 then cvt.s.w */
extern unsigned char g_matchPromptStyleIndex; /* 0x1a5a47 */

#define SECTION0_OFFSET  0x0000
#define SECTION1_OFFSET  0x0004
#define SECTION2_OFFSET  0x0008
#define TABLE_COUNT      0x0000
#define TABLE_FIRST      0x001C
#define TABLE_STRIDE     0x0010
#define ENTRY_POINTER    0x0000   /* relative on disk, absolute after this pass */

#define PROMPT_RGB       0x0066CCFFu
#define PROMPT_PULSE_LO  32
#define PROMPT_PULSE_HI  129

/* metropolisRecoveredDirectCall_00461540  192 bytes / 48 instructions
 * proposed : levelRelocateRuntimePackageTables  == metropolisRecoveredDirectCall_00461540 0x461540
 * evidence : sole caller is `levelLoadInstallRuntimePackage`, which passes a package header just
 *            after reading its own section offsets; every pointer this touches is rewritten from
 *            `base + offset` to an absolute address, which is what a relocation pass is.
 * contract : (unsigned char *packageBase) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the entry stride of 16 and the pointer at `+0x1c` are read off the loops; nothing
 *            here describes the record, so "table" and "entry" are structural, not semantic
 *
 * ## IT IS A RELOCATION PASS: RELATIVE OFFSETS ARE REWRITTEN IN PLACE
 *
 *     entry->pointer = tableBase + entry->pointer;
 *
 * The load and the store are to the *same address*. Running this twice on one package would
 * double-relocate every entry, so it is install-once and there is no idempotence guard. Worth
 * knowing before anyone calls it from a reload path.
 *
 * ## THREE SECTIONS, AND ONLY THE LAST TWO ARE RELOCATED
 *
 * Section 0 (`base[+0x00]`) only has its resolved address published to `0x25ba00` -- no loop, no
 * entry rewriting. Sections 1 and 2 (`+0x04`, `+0x08`) each publish a table pointer *and* walk it.
 * The two walks are separate, fully unrolled copies of the same six-instruction loop rather than a
 * shared helper, using different registers (`$6`/`$3`/`$5` against `$4`/`$5`/`$3`). Duplicated
 * code, not a loop over sections -- reproduce both.
 *
 * ## AN ABSENT SECTION NULLS ITS PUBLISHED POINTER, BUT AN EMPTY ONE DOES NOT
 *
 * If `base[+0x04]` is zero the code jumps to `0x4615a0` and stores **0** to `0x248280`. But if the
 * section exists with `count <= 0`, the pointer has already been published (the `sw` sits in the
 * `blez` delay slot) and is left pointing at an empty table. Two different "nothing here" states,
 * distinguishable only by whether the published pointer is null.
 *
 * ## THE SAME GLOBAL IS WRITTEN GP-RELATIVE AND ABSOLUTELY IN ONE FUNCTION
 *
 *     sw $3,320($28)          ; $gp + 0x140 = 0x248280   -- the publish path
 *     sw $0,-32128($1)        ; lui 0x25    = 0x248280   -- the null path
 *
 * Third instance of this split in Task 13/16 (`effectChildListAdd`,
 * `effect109dQueueDetachChildEvent`). It is reliably a sign that two paths came from different
 * inline expansions, and a byte-exact attempt has to reproduce both addressing modes.
 *
 * ## Both exits are `jr $31` with an empty delay slot
 *
 * Unusual in this overlay -- the epilogue has nothing to schedule because the function keeps no
 * saved registers and no frame at all. 48 instructions, leaf, no stack.
 */
void levelRelocateRuntimePackageTables_Metropolis(unsigned char *packageBase)
{
    unsigned char *table;
    unsigned char *entry;
    int i;

    if (*(int *)(packageBase + SECTION0_OFFSET) != 0) {
        g_packageSection0Base = packageBase + *(int *)(packageBase + SECTION0_OFFSET);
    }

    if (*(int *)(packageBase + SECTION1_OFFSET) == 0) {
        g_packageSection1Table = 0;
    } else {
        table = packageBase + *(int *)(packageBase + SECTION1_OFFSET);
        g_packageSection1Table = table;
        i = 0;
        if (*(int *)(table + TABLE_COUNT) > 0) {
            entry = table + TABLE_FIRST;
            do {
                *(unsigned char **)(entry + ENTRY_POINTER) =
                    table + *(int *)(entry + ENTRY_POINTER);
                i++;
                entry += TABLE_STRIDE;
            } while (i < *(int *)(table + TABLE_COUNT));
        }
    }

    if (*(int *)(packageBase + SECTION2_OFFSET) == 0) {
        g_packageSection2Table = 0;
        return;
    }
    table = packageBase + *(int *)(packageBase + SECTION2_OFFSET);
    i = 0;
    if (*(int *)(table + TABLE_COUNT) > 0) {
        g_packageSection2Table = table;
        entry = table + TABLE_FIRST;
        do {
            *(unsigned char **)(entry + ENTRY_POINTER) = table + *(int *)(entry + ENTRY_POINTER);
            i++;
            entry += TABLE_STRIDE;
        } while (i < *(int *)(table + TABLE_COUNT));
    }
}

/* metropolisRecoveredDirectCall_0053edc8  164 bytes / 41 instructions
 * proposed : matchSetupDrawPulsingPrompt  == metropolisRecoveredDirectCall_0053edc8 0x53edc8
 * evidence : it advances a bounded oscillator, folds the result into the alpha byte of a fixed
 *            RGB, and tail-calls `fontPrintCenteredScaledAlt`. Sole caller is
 *            `levelLoadRenderMatchSetupFrame`.
 * contract : (void) -> void   -- see the dead-argument note
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `0x2467a0` is indexed by a byte from `0x1a5a47` and handed to the font call as `$7`;
 *            calling it a style is inference from the font routine's shape, not from evidence here
 *
 * ## A SECOND CALLER THAT MARSHALS A REGISTER THE CALLEE NEVER READS
 *
 * The call site sets both `$4` and `$5`:
 *
 *     addiu $4,$28,5464
 *     addiu $5,$28,5472
 *     jal   0x53edc8
 *
 * `$4` is used (dereferenced to the prompt string). **`$5` is dead** -- this function overwrites
 * it with `addiu $5,$28,-6560` before any read. That is the same trap as
 * `metropolisRecoveredDirectCall_0042f458` in batch 1, and two independent sightings make it a
 * pattern rather than an accident: **in this tier, argument-shaped setup at the call site is not
 * evidence of an argument.** Confirm every parameter against the callee's own reads.
 *
 * Strictly the contract is `(const char **textSlot)`, since `$4` is read. I have written it `void`
 * and taken the text from the global, because `$4` is loaded with the address of a fixed
 * gp-relative slot at the only call site -- but the honest statement is that `$4` is a real
 * parameter and `$5` is not.
 *
 * ## THE PULSE IS A PING-PONG, AND ITS BOUNDS ARE ASYMMETRIC
 *
 *     pulse += dir * 2;                 (stored unconditionally, in a delay slot)
 *     if      (pulse <  32)  dir = +1;
 *     else if (pulse >= 129) dir = -1;
 *     else                   dir unchanged;
 *
 * The middle case *skips the store* -- the `bnez` at `0x53ee08` jumps past it, and the
 * `addiu $2,$0,-1` in its delay slot is dead on that path. So direction is only rewritten at the
 * turning points. Note the bounds are 32 and 129, not 32 and 128: the comparison is
 * `slti $2,$3,129`, and with a step of 2 the value alternates parity, so it can reach 130 before
 * turning. Do not "tidy" 129 to 128.
 *
 * ## The alpha uses the pulse from *before* the step
 *
 *     lw  $2,-6400($28)      ; pulse, loaded at entry
 *     ... $3 = $2 + dir*2 ... ; new value computed and stored
 *     sll $2,$2,0x18          ; but the COLOUR uses the OLD $2
 *     or  $6,$2,$5            ; (oldPulse << 24) | 0x66ccff
 *
 * One frame of lag between the stored pulse and the drawn alpha. Harmless, but a reconstruction
 * that reads the global after the update draws a different colour.
 *
 * ## The y coordinate is an int loaded through the FPU
 *
 *     lwc1    $f1,1156($1)    ; 0x240484 -- loaded into a float register...
 *     cvt.s.w $f1,$f1         ; ...then converted FROM INTEGER
 *
 * So `0x240484` holds an `int`, moved to the FPU with `lwc1` rather than `mtc1` to save the
 * integer round trip. It is scaled by the float at `0x246848` and truncated back with
 * `trunc.w.s`. Declaring `0x240484` a float would be wrong; the `cvt.s.w` is the tell.
 *
 * The font scale `$f12` is `0x3f99999a` = 1.2f, and `$8` is a literal -1.
 */
void matchSetupDrawPulsingPrompt_Metropolis(void)
{
    int pulse = g_matchPromptPulse;
    int stepped = pulse + g_matchPromptPulseDir * 2;
    unsigned int colour = ((unsigned int)pulse << 24) | PROMPT_RGB;
    int y;

    g_matchPromptPulse = stepped;
    if (stepped < PROMPT_PULSE_LO) {
        g_matchPromptPulseDir = 1;
    } else if (stepped >= PROMPT_PULSE_HI) {
        g_matchPromptPulseDir = -1;
    }

    y = (int)(g_matchPromptYScale * (float)g_matchPromptYBase);

    fontPrintCenteredScaledAlt_Metropolis(
        g_matchPromptText, y, colour,
        g_matchPromptStyleTable[g_matchPromptStyleIndex], -1, 1.2f);
}
