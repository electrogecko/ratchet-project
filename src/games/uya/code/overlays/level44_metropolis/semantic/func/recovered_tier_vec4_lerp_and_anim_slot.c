/* Recovered direct-call 4-component lerp and animation-layer slot push (Task 16, unnamed
 * recovered-call tier -- not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

typedef struct Task16QuadWord {
    unsigned long long lo;
    unsigned long long hi;
} Task16QuadWord;

extern float lerpFloat_Metropolis(float a, float b, float t);   /* 0x477bd8, 16 bytes */

extern unsigned char g_animLayerSlots[];   /* 0x2651c0, 24 slots of 64 bytes */

#define AL_STRIDE     64
#define AL_COUNT      24
#define AL_INDEX      0x0000   /* short */
#define AL_FRAME      0x0002   /* short */
#define AL_STATE      0x0004   /* byte -- non-zero means occupied */
#define AL_DATA       0x000C
#define AL_ARG        0x0010
#define AL_CLASS      0x0014
#define AL_NEXT       0x001C

#define MOBY_CLASS    0x0024
#define MOBY_ANIMLIST 0x0050

/* metropolisRecoveredDirectCall_00477be8  152 bytes / 38 instructions
 * proposed : vec4LerpComponentwise  == metropolisRecoveredDirectCall_00477be8 0x477be8
 * evidence : four calls to `lerpFloat` (`0x477bd8`, a 16-byte helper), one per component, with a
 *            shared `t`. Callers are `oClass18abUpdate` and
 *            `metropolisRecoveredDirectCall_0049a588`.
 * contract : (float *dst, const float *a, const float *b, float t) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## IT CALLS A 16-BYTE LERP FOUR TIMES RATHER THAN INLINING IT
 *
 * `lerpFloat` is four instructions. This function still issues four `jal`s to it, marshalling
 * `$f12`/`$f13`/`$f14` each time. Thirty-eight instructions to do what an inlined version would do
 * in about twenty. That is the -O1 profile the `game/` tree documents, and it is why a
 * reconstruction that writes the arithmetic out will not match.
 *
 * Note this is a *different* lerp from `0x4363d0` (`lerpf`, batch 6, 28 bytes). Two lerp helpers
 * exist in the overlay; this one is the small one. Do not merge them.
 *
 * ## BOTH SOURCES ARE COPIED TO THE STACK BEFORE ANY COMPONENT IS READ
 *
 *     lq $2,0($5)  /  sq $2,0($29)      ; a -> stack + 0
 *     lq $3,0($6)  /  sq $3,16($29)     ; b -> stack + 16
 *
 * The four component reads then come from the copies, never from the caller's pointers. Same
 * pattern as `distanceWithHeightGate` (batch 21) -- 32 bytes copied so the callee cannot observe
 * aliasing, and so `dst` may safely equal `a` or `b`.
 *
 * ## The components run ASCENDING, and the last pair is marshalled backwards
 *
 * Offsets `0, 4, 8, 12` -- ascending, like `vectorAddUniformJitter` (batch 24) and unlike the
 * descending euler accumulator (batch 16). For the first three components `$f12` is loaded before
 * `$f13`; for the **fourth**, `$f13` is loaded first and `$f12` rides the `jal` delay slot. The
 * scheduler ran out of slack at the end.
 *
 * `t` is kept in `$f20` across all four calls and copied into `$f14` before each one -- four
 * `mov.s` instructions rather than one register assignment.
 */
void vec4LerpComponentwise_Metropolis(float *dst, const float *a, const float *b, float t)
{
    Task16QuadWord pa = *(const Task16QuadWord *)a;
    Task16QuadWord pb = *(const Task16QuadWord *)b;
    const float *sa = (const float *)&pa;
    const float *sb = (const float *)&pb;

    dst[0] = lerpFloat_Metropolis(sa[0], sb[0], t);
    dst[1] = lerpFloat_Metropolis(sa[1], sb[1], t);
    dst[2] = lerpFloat_Metropolis(sa[2], sb[2], t);
    dst[3] = lerpFloat_Metropolis(sa[3], sb[3], t);
}

/* metropolisRecoveredDirectCall_0046b0a0  184 bytes / 46 instructions
 * proposed : playerPushAnimLayerSlot  == metropolisRecoveredDirectCall_0046b0a0 0x46b0a0
 * evidence : callers `playerBeginWeaponSwitch` and `playerCreatePendingWeaponEffectAnimLayers`; it
 *            claims a free slot, fills it from the moby's class animation table, and pushes it
 *            onto the list headed at `moby[+0x50]`.
 * contract : (Moby *moby, int animIndex, void *arg) -> void *
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the class-table walk (`class[+0x1c]` then `[index*4 + 4]`) is structural; the byte
 *            fields at `+0x00` and `+0x02` of the pointed-at record are unnamed
 *
 * ## THE SLOT IS PUSHED ONTO A LINKED LIST, NEWEST FIRST
 *
 *     slot[+0x1c] = moby[+0x50];      /- next = old head -/
 *     moby[+0x50] = slot;             /- head = slot, in the jr delay slot -/
 *
 * A singly-linked stack, so layers are traversed most-recent-first. The head update rides the
 * `jr` delay slot, meaning the list is published as the function returns.
 *
 * ## `24` IS BOTH THE BOUND AND THE FAILURE SENTINEL
 *
 *     if (index == 24) return 0;
 *
 * The scan runs to 24 and the post-loop test compares the index against the same literal, so
 * "full" is detected by the counter reaching the bound rather than by a flag. As in the scans of
 * batches 12, 19 and 20, the index is incremented in **two** delay slots -- once for the peeled
 * first probe and once inside the loop.
 *
 * The occupancy byte is at `+0x04` and is set to **2**, not 1. Nothing here reads it back, so
 * whether 2 is a state or just "non-zero" is not decidable; the free test is `!= 0`.
 *
 * ## THE ANIMATION RECORD IS REACHED THROUGH A SCALED SIGNED HALFWORD
 *
 *     sll $7,$5,0x10 ; sra $7,$7,0xe      -> (short)animIndex * 4
 *     table = moby->class[+0x1c];
 *     rec   = *(void **)(table + animIndex * 4 + 4);
 *     slot[+0x02] = rec[2];                    /- byte -> halfword -/
 *     slot[+0x0c] = rec + rec[0] + 4;          /- byte offset from the record head -/
 *
 * `sll 16` then `sra 14` is a narrow-to-short followed by a multiply by four in one pair -- the
 * index is treated as **signed 16-bit**, so a negative index reads before the table. The record's
 * first byte is a length used to skip its own header, and its third byte becomes the slot's frame
 * field.
 *
 * `moby->class` is loaded **twice** (`lw $3,36($8)` then `lw $4,36($8)`) rather than reused, once
 * for the slot's class field and once for the table walk.
 */
void *playerPushAnimLayerSlot_Metropolis(void *moby, int animIndex, void *arg)
{
    unsigned char *m = (unsigned char *)moby;
    unsigned char *slot = g_animLayerSlots;
    unsigned char *rec;
    unsigned char *table;
    int i = 0;

    if (slot[AL_STATE] != 0) {
        unsigned char *p = slot + AL_STATE;

        do {
            i++;
            if (i >= AL_COUNT) {
                break;
            }
            p += AL_STRIDE;
        } while (*p != 0);
    }
    if (i == AL_COUNT) {
        return 0;
    }

    slot = g_animLayerSlots + i * AL_STRIDE;
    slot[AL_STATE] = 2;
    *(void **)(slot + AL_ARG) = arg;
    *(short *)(slot + AL_INDEX) = (short)animIndex;
    *(void **)(slot + AL_CLASS) = *(void **)(m + MOBY_CLASS);

    table = *(unsigned char **)(*(unsigned char **)(m + MOBY_CLASS) + 0x1C);
    rec = *(unsigned char **)(table + (short)animIndex * 4 + 4);
    *(short *)(slot + AL_FRAME) = rec[2];
    *(unsigned char **)(slot + AL_DATA) = rec + rec[0] + 4;

    *(void **)(slot + AL_NEXT) = *(void **)(m + MOBY_ANIMLIST);
    *(void **)(m + MOBY_ANIMLIST) = slot;
    return slot;
}
