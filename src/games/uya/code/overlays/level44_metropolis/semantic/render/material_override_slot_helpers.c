/* Material-override slot reset/reapply helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char D_262A80[];
extern unsigned char D_262B80[];
extern void materialOverrideFlushPendingBuckets_Metropolis(int slot);
extern void materialOverrideApplySlotBuckets_Metropolis(int slot);
extern void memClearBlock16_Metropolis(void *memory, int size);

/* materialOverrideResetSlot_Metropolis  25 instructions
 * contract : for slots zero through seven, flush and clear both slot records
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : negative slots are rejected by the unsigned range test
 *
 * ## FLUSHES THEN CLEARS THE 0X20- AND 0X30-BYTE SLOT RECORDS
 */
void materialOverrideResetSlot_Metropolis(int slot)
{
    if ((unsigned int)slot < 8u) {
        materialOverrideFlushPendingBuckets_Metropolis(slot);
        memClearBlock16_Metropolis(D_262A80 + slot * 0x20, 0x20);
        memClearBlock16_Metropolis(D_262B80 + slot * 0x30, 0x30);
    }
}

/* materialOverrideReapplySlotBuckets_Metropolis  11 instructions
 * contract : flush pending bucket state, then apply the same slot again
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * ## REBUILDS ONE MATERIAL-OVERRIDE SLOT'S BUCKET MEMBERSHIP
 */
void materialOverrideReapplySlotBuckets_Metropolis(int slot)
{
    materialOverrideFlushPendingBuckets_Metropolis(slot);
    materialOverrideApplySlotBuckets_Metropolis(slot);
}
