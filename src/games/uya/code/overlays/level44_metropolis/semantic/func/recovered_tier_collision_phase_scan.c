/* Recovered direct-call four-phase collision scan (Task 16, unnamed recovered-call tier --
 * not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

/* Gate: metropolisRecoveredDirectCall_00452158 -- DECLINED (COP2 sphere containment, batch 12).
 * Returns 1 when |a-b|^2 <= b.w^2. Its recorded semantics are load-bearing here. */
extern int metropolisRecoveredDirectCall_00452158(const void *a, const void *b);

extern int metropolisRecoveredDirectCall_00474628(void *subject, void *entry);  /* phase 1 */
extern int metropolisRecoveredDirectCall_0047bac8(void *subject, void *entry);  /* phase 2 */
extern int metropolisRecoveredDirectCall_0047ba18(void *subject, void *entry);  /* phase 3 */
extern int metropolisRecoveredDirectCall_004761a0(void *subject, void *body, int head); /* 4 */

extern unsigned char *g_collisionTable;    /* 0x2482cc -- read absolutely AND gp-relative */
extern void *g_collisionIndexTable[];      /* 0x28fe00 */

#define REC_STRIDE   48
#define REC_BASE     32

/* metropolisRecoveredDirectCall_004830a8  416 bytes / 104 instructions
 * proposed : collisionScanRecordPhases  == metropolisRecoveredDirectCall_004830a8 0x4830a8
 * evidence : sole caller `hovershipUpdateChildCollisionAndEffects`; a bounds-checked record lookup
 *            gated by a sphere test, then four scans that each return 1 on the first hit.
 * contract : (void *subject, int index) -> int
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the four phase callees are unnamed tier-adjacent routines; only their argument
 *            marshalling is evidence
 *
 * ## A DECLINED ENTRY IS THIS FUNCTION'S PRECONDITION
 *
 * `0x452158` -- declined in batch 12 as COP2 sphere containment -- must return non-zero before any
 * scan runs. **The decline list is not a dead end.** The semantics recorded for that entry
 * ("returns 1 when `|a-b|^2 <= b.w^2`") are exactly what makes this function readable, which is
 * the argument for writing decline notes with their behaviour rather than just their address.
 *
 * ## FOUR PHASES, ONE SHAPE, ONE SHARED `return 1`
 *
 * | phase | count | array | callee |
 * |---|---|---|---|
 * | 1 | `rec[+0x12]` | `rec[+0x20]` | `0x474628` |
 * | 2 | `rec[+0x14]` | `rec[+0x24]` | `0x47bac8` |
 * | 3 | `rec[+0x16]` | `rec[+0x28]` | `0x47ba18` |
 * | 4 | `rec[+0x10]` | `rec[+0x1c]` | `0x4761a0` |
 *
 * The counts are **signed halfwords** at `+0x10`..`+0x16` and the arrays are words at
 * `+0x1c`..`+0x28`, so the two runs are parallel but the phases execute in the order 1, 2, 3, 4 --
 * i.e. `+0x12`, `+0x14`, `+0x16`, then `+0x10`. The lowest-numbered pair runs **last**.
 *
 * Every hit branches to one shared `addiu $2,$0,1` at `0x483104`; every miss falls through to a
 * shared `daddu $2,$0,$0` at `0x483228`, which is also where both entry guards jump. Two exits,
 * six entrances between them.
 *
 * ## PHASE 4 IS NOT A FOURTH COPY -- ITS ARRAY HOLDS INDICES
 *
 *     e    = ((int *)rec[+0x1c])[i];
 *     body = g_collisionIndexTable[e];
 *     call(subject, body + 0x10, *(int *)body);
 *
 * Phases 1-3 pass an array element straight through as a pointer. Phase 4 scales its element by 4
 * into `0x28fe00`, dereferences, and passes **two** derived values -- the body at `+0x10` and the
 * head word at `+0x00`. Reading it as a fourth uniform phase loses an indirection and an argument.
 *
 * ## THE TABLE POINTER IS READ BOTH WAYS, ACROSS THE GATE
 *
 *     lui $3,0x25 / lw $3,-32052($3)     ; 0x2482cc, absolute -- for the bounds check
 *     ...sphere test...
 *     lw $3,396($28)                     ; 0x2482cc, gp-relative -- for the record pointer
 *
 * Ninth split-addressing sighting, and the only one where the two reads straddle a call: the
 * absolute read establishes the bound, the gp-relative read re-fetches the same pointer afterwards
 * because the callee may have moved it.
 *
 * ## The record offset is computed once and reused against two different bases
 *
 * `index * 48 + 32` lands in `$17` before the gate and is added first to the absolutely-read table
 * and then to the gp-relatively-read one. One offset, two bases, and `$17` becomes the record
 * pointer itself after the second add.
 */
int collisionScanRecordPhases_Metropolis(void *subject, int index)
{
    unsigned char *rec;
    int offset;
    int i;

    if (index < 0) {
        return 0;
    }
    if (index >= *(int *)g_collisionTable) {
        return 0;
    }

    offset = index * REC_STRIDE + REC_BASE;
    if (!metropolisRecoveredDirectCall_00452158(subject, g_collisionTable + offset)) {
        return 0;
    }
    rec = g_collisionTable + offset;      /* re-fetched gp-relative after the gate */

    for (i = 0; i < *(short *)(rec + 0x12); i++) {
        if (metropolisRecoveredDirectCall_00474628(subject,
                ((void **)*(void **)(rec + 0x20))[i])) {
            return 1;
        }
    }
    for (i = 0; i < *(short *)(rec + 0x14); i++) {
        if (metropolisRecoveredDirectCall_0047bac8(subject,
                ((void **)*(void **)(rec + 0x24))[i])) {
            return 1;
        }
    }
    for (i = 0; i < *(short *)(rec + 0x16); i++) {
        if (metropolisRecoveredDirectCall_0047ba18(subject,
                ((void **)*(void **)(rec + 0x28))[i])) {
            return 1;
        }
    }
    for (i = 0; i < *(short *)(rec + 0x10); i++) {
        unsigned char *body =
            (unsigned char *)g_collisionIndexTable[((int *)*(void **)(rec + 0x1C))[i]];

        if (metropolisRecoveredDirectCall_004761a0(subject, body + 0x10, *(int *)body)) {
            return 1;
        }
    }
    return 0;
}
