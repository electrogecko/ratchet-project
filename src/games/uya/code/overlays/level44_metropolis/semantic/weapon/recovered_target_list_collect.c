/* Recovered direct-call target-list collection (Task 16, unnamed recovered-call tier --
 * not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

extern void *g_ownerSlots[8];          /* 0x2494a0 */
extern unsigned char g_activeRecords[]; /* 0x337360, 68-byte records; scan starts at +28 */
extern void *g_targetList[];            /* 0x2f76c0 -- output, null-terminated */

#define OWNER_KEY      0x2548
#define OWNER_VALUE    0x2524
#define OWNER_LINK     0x2528
#define LINK_VALUE     0x02D0

#define REC_STRIDE     68
#define REC_COUNT      50
#define REC_OBJECT     0x0000
#define REC_KEY        (-4)
#define REC_LIVE       0x0015   /* byte */

#define MOBY_PVAR      0x0068
#define MOBY_OCLASS    0x00AA   /* short */
#define GPV_LINK_TARGET 0x0270

#define OCLASS_109E    0x109E
#define OCLASS_109F    0x109F

/* metropolisRecoveredDirectCall_0050b230  340 bytes / 85 instructions
 * proposed : gravityBombCollectTargetList  == metropolisRecoveredDirectCall_0050b230 0x50b230
 * evidence : sole caller `gravityBombLauncherUpdate`; two scans append into one array which is
 *            null-terminated and whose base is returned.
 * contract : (unsigned char *owner) -> void **
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `0x2494a0` and `0x2f76c0` are unnamed elsewhere; the `+0x2524`/`+0x2528` pair is
 *            structural
 *
 * ## THE OUTPUT IS NULL-TERMINATED AND THE BASE IS RETURNED FROM THE `jr` DELAY SLOT
 *
 *     jr $31
 *       addiu $2,$13,30400        ; 0x2f76c0
 *
 * There is **no count** -- every consumer must walk to the null. The terminator is written on both
 * tail paths, so an empty result is a valid one-element array holding zero.
 *
 * ## THE SAME ACCESSOR PAIR APPEARS AT THREE SITES
 *
 *     value = x[+0x2528] ? x[+0x2528][+0x2d0] : x[+0x2524];
 *
 * Phase 1 applies it to each owner slot; the tail applies it to the owner itself, split across two
 * appends. In phase 1 the fallback rides a `beqzl` **annulled slot** -- the same
 * default-in-the-annulled-slot shape as `shotSlotClaim` (batch 22). In the tail it is an ordinary
 * branch. One expression, two encodings, in one function.
 *
 * ## PHASE 2 PULLS EACH `0x109f`'s `0x109e` PARTNER THROUGH THE BATCH-115 PAIRING FIELD
 *
 *     if (obj->oClass == 0x109f) {
 *         partner = obj->pVar[+0x270];
 *         if (partner && partner->oClass == 0x109e) append(partner);
 *     }
 *
 * `pvars[+0x270]` is exactly the field `effect109dGroupCanAddChild` uses to stop a `0x109e` being
 * claimed twice (Task 13, batch 115). **This is the reader for that pairing** -- Task 13 found the
 * rule that maintains it and this function consumes it, so a 109f drags its partner into the
 * target list.
 *
 * The `$6++` that counts the object sits in the `bne` delay slot, so it lands whether or not the
 * oclass matched -- the object is always appended, and only the partner is conditional.
 *
 * ## The two scans count in opposite directions
 *
 * Phase 1 walks eight owner slots with `$7` from 7 down to 0 (`bgez`); phase 2 walks fifty records
 * with `$9` from 49 down to 0. Both descend, but the **output** index `$6` ascends and is shared
 * across both phases and the tail. Three writers, one cursor.
 *
 * Phase 2's record base is `0x33737c` = `g_activeRecords + 28`, and the stride is 68 -- the table
 * `activeRecordFindHandleByKey` established in batch 12. Its key is read at `record[-4]`, i.e.
 * *behind* the scan pointer, because the pointer is biased to the object field.
 */
void **gravityBombCollectTargetList_Metropolis(unsigned char *owner)
{
    int key = *(int *)(owner + OWNER_KEY);
    unsigned char *rec = g_activeRecords + 28;
    int n = 0;
    int i;

    for (i = 7; i >= 0; i--) {
        unsigned char *slot = (unsigned char *)g_ownerSlots[7 - i];

        if (slot == 0 || *(int *)(slot + OWNER_KEY) != key) {
            continue;
        }
        g_targetList[n++] = (*(void **)(slot + OWNER_LINK) != 0)
            ? *(void **)(*(unsigned char **)(slot + OWNER_LINK) + LINK_VALUE)
            : *(void **)(slot + OWNER_VALUE);
    }

    for (i = REC_COUNT - 1; i >= 0; i--, rec += REC_STRIDE) {
        unsigned char *obj;

        if (rec[REC_LIVE] != 1 || *(int *)(rec + REC_KEY) != key) {
            continue;
        }
        obj = *(unsigned char **)(rec + REC_OBJECT);
        if (obj == 0) {
            continue;
        }
        g_targetList[n++] = obj;

        if (*(short *)(obj + MOBY_OCLASS) == OCLASS_109F) {
            unsigned char *pvars = *(unsigned char **)(obj + MOBY_PVAR);
            unsigned char *partner;

            if (pvars == 0) {
                continue;
            }
            partner = *(unsigned char **)(pvars + GPV_LINK_TARGET);
            if (partner != 0 && *(short *)(partner + MOBY_OCLASS) == OCLASS_109E) {
                g_targetList[n++] = partner;
            }
        }
    }

    g_targetList[n++] = *(void **)(owner + OWNER_VALUE);
    if (*(void **)(owner + OWNER_LINK) != 0) {
        g_targetList[n++] =
            *(void **)(*(unsigned char **)(owner + OWNER_LINK) + LINK_VALUE);
    }
    g_targetList[n] = 0;

    return g_targetList;
}
