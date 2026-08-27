/* Recovered direct-call GIF strip-init packet emitter (Task 16, unnamed recovered-call tier --
 * not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

extern void memCopyBlock_Metropolis(void *dst, const void *src, int bytes);   /* 0x451da0 */

extern unsigned char *g_gifWriteCursor;   /* 0x249150 -- ten absolute loads here */
extern unsigned char  g_stripInitPayload[];  /* 0x241330, 48 bytes */

#define DMA_REF_9    0x30000009u
#define DMA_END_9    0x50000009u
#define DMA_CNT_3    0x10000003u
#define DMA_END_3    0x50000003u
#define STRIP_SOURCE 0x001A4250u

/* metropolisRecoveredDirectCall_004c1848  224 bytes / 56 instructions
 * proposed : gifEmitStripInitPackets  == metropolisRecoveredDirectCall_004c1848 0x4c1848
 * evidence : sole caller `vaDrawStripInit`; it writes two four-word DMA/GIF headers at the shared
 *            write cursor and copies a fixed 48-byte payload after them.
 * contract : (void) -> void
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the five tag constants are not decoded here; `0x1a4250` is a source address embedded
 *            in the first header
 *
 * ## TEN ABSOLUTE LOADS OF ONE GLOBAL -- THE SPLIT-ADDRESSING TELL AT ITS LIMIT
 *
 * `0x249150` is reached with its **own `lui $N,0x25` + `lw`** ten separate times, plus one
 * gp-relative store (`sw $2,4112($28)`) and two absolute stores. Batch 29's
 * `gifPacketBeginList` managed six; this is ten in fifty-six instructions.
 *
 * Every single header field re-materialises the base. A reconstruction that caches the cursor in a
 * local -- the obvious and correct-looking thing to write -- collapses ten `lui`/`lw` pairs into
 * one and cannot match. This is now the eighth and strongest sighting of the rule that a global
 * reached both ways and re-materialised per access was declared as a plain extern.
 *
 * ## TWO PACKETS, AND THE CURSOR IS ADVANCED THREE TIMES
 *
 *     header 1: {0x30000009, 0x001a4250, 0, 0x50000009}
 *     cursor += 16;                       /- absolute store -/
 *     header 2: {0x10000003, 0, 0, 0x50000003}
 *     cursor += 16;                       /- gp-relative store, in the jal delay slot -/
 *     memCopyBlock(cursor, 0x241330, 48);
 *     cursor += 48;                       /- absolute store -/
 *
 * Three separate publications of the cursor through two different addressing modes. The middle one
 * rides the `jal` delay slot, so the callee already sees the advanced value -- which is required,
 * since it is also the copy destination.
 *
 * The first header embeds `0x1a4250` as its second word: a **source address inside a DMA tag**,
 * not a payload value.
 *
 * ## THE COPY'S SECOND AND THIRD ARGUMENTS ARE SET TWENTY INSTRUCTIONS EARLY
 *
 *     addiu $5,$5,4912        ; 0x4c18a0 -- source
 *     addiu $6,$0,48          ; 0x4c1894 -- length
 *     ...
 *     jal   memCopyBlock      ; 0x4c1900
 *
 * `$5` and `$6` are materialised long before the call and survive untouched through ten loads and
 * six stores. Reading the listing top-down they look dead -- there is no use between their
 * definition and the `jal`. **A register that appears unused may simply be an argument marshalled
 * early**; check forward to the next `jal` before concluding it is dead, the inverse of the
 * batch-1/batch-3 lesson that call-site setup is not evidence of an argument.
 */
void gifEmitStripInitPackets_Metropolis(void)
{
    *(unsigned int *)(g_gifWriteCursor + 0) = DMA_REF_9;
    *(unsigned int *)(g_gifWriteCursor + 4) = STRIP_SOURCE;
    *(unsigned int *)(g_gifWriteCursor + 8) = 0;
    *(unsigned int *)(g_gifWriteCursor + 12) = DMA_END_9;

    g_gifWriteCursor = g_gifWriteCursor + 16;

    *(unsigned int *)(g_gifWriteCursor + 0) = DMA_CNT_3;
    *(unsigned int *)(g_gifWriteCursor + 4) = 0;
    *(unsigned int *)(g_gifWriteCursor + 8) = 0;
    *(unsigned int *)(g_gifWriteCursor + 12) = DMA_END_3;

    g_gifWriteCursor = g_gifWriteCursor + 16;
    memCopyBlock_Metropolis(g_gifWriteCursor, g_stripInitPayload, 48);

    g_gifWriteCursor = g_gifWriteCursor + 48;
}
