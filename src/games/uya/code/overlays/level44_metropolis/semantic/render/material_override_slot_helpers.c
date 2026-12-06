/* Point-light deletion and reattachment helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char D_262A80[];
extern unsigned char D_262B80[];
extern void DetachPointLight_Metropolis(int slot);
extern void AttachPointLight_Metropolis(int slot);
extern void memClearBlock16_Metropolis(void *memory, int size);

/* DeletePointLight_Metropolis  25 instructions
 * contract : for light slots zero through seven, detach and clear both records
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : negative slots are rejected by the unsigned range test
 *
 * ## DETACHES THEN CLEARS THE 0X20- AND 0X30-BYTE LIGHT RECORDS
 */
void DeletePointLight_Metropolis(int slot)
{
    if ((unsigned int)slot < 8u) {
        DetachPointLight_Metropolis(slot);
        memClearBlock16_Metropolis(D_262A80 + slot * 0x20, 0x20);
        memClearBlock16_Metropolis(D_262B80 + slot * 0x30, 0x30);
    }
}

/* ReattachPointLight_Metropolis  11 instructions
 * contract : detach geometry membership, then attach the same light again
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * ## REBUILDS ONE POINT LIGHT'S GEOMETRY MEMBERSHIP
 */
void ReattachPointLight_Metropolis(int slot)
{
    DetachPointLight_Metropolis(slot);
    AttachPointLight_Metropolis(slot);
}
