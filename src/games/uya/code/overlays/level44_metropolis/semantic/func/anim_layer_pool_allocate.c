/* Unnamed moby animation-layer pool allocator
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct FuncAnimLayerSlot {
    short sequence;
    unsigned short frameCount;
    unsigned char active;
    unsigned char pad05[7];
    const unsigned char *frameData;
    void *externalState;
    void *mobyClass;
    unsigned char pad18[4];
    struct FuncAnimLayerSlot *next;
    unsigned char pad20[0x20];
} FuncAnimLayerSlot;

extern FuncAnimLayerSlot g_animLayerSlots[24]; /* 0x2651c0, stride 0x40 */

/* func_0046B0A0  46 instructions
 * contract : (moby, sequence, external state, ignored size) -> layer slot or null
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : sequence/class descriptor links are unchecked; the fourth argument is ignored
 *
 * ## ALLOCATION LINKS AT THE MOBY HEAD AND MARKS ACTIVE STATE TWO
 *
 * Retail first-fit scans 24 slots by byte +4. A free slot stores sequence and
 * external state, resolves frame count/data from the moby's class descriptor,
 * links the old moby +0x50 head at slot +0x1c, and publishes the new head in
 * the return delay slot. Exhaustion returns null.
 */
FuncAnimLayerSlot *func_0046B0A0(
    unsigned char *moby, short sequence, void *externalState, int ignoredSize)
{
    int i;
    (void)ignoredSize;

    for (i = 0; i < 24; ++i) {
        FuncAnimLayerSlot *slot = &g_animLayerSlots[i];
        if (slot->active == 0) {
            unsigned char *mobyClass = *(unsigned char **)(moby + 0x24);
            unsigned char *sequenceTable = *(unsigned char **)(mobyClass + 0x1C);
            const unsigned char *descriptor =
                *(const unsigned char **)(sequenceTable + (int)sequence * 4 + 4);

            slot->active = 2;
            slot->externalState = externalState;
            slot->sequence = sequence;
            slot->mobyClass = mobyClass;
            slot->frameCount = descriptor[2];
            slot->frameData = descriptor + descriptor[0] + 4;
            slot->next = *(FuncAnimLayerSlot **)(moby + 0x50);
            *(FuncAnimLayerSlot **)(moby + 0x50) = slot;
            return slot;
        }
    }
    return 0;
}
