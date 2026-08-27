/* Attached-moby 0x10ae list/pulse and player-indexed effect events
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"
#include <stdint.h>

extern Moby *g_attachedMoby10aeChildList_Metropolis[16]; /* 0x2498a8 */
extern unsigned char *vaPlayerStructArray_Metropolis[8]; /* 0x2494a0 */
extern unsigned char *vaBEGIN_MOBY_PTR_Metropolis;       /* 0x2485dc */

extern int attachedMoby10aeChildListIsFull_Metropolis(void);
extern void attachedMoby10aeChildListRemove_Metropolis(void *moby);
extern void attachedMobyDeleteOClass10aeChildWithBurst_Metropolis(
    Moby *child);
extern int randomIntMod_Metropolis(int modulus);
extern void mobyColorPulseQueuePushDefault_Metropolis(
    Moby *moby, Moby *parentContext, int flags,
    const float *colorVector, float duration);
extern void *guberEventCreateForMoby_Metropolis(
    Moby *moby, int eventType, int arg, int priority);
extern void guberEventWriteBytes_Metropolis(
    void *event, const void *source, int byteCount);
extern void guberEventReadBytes_Metropolis(
    void *event, void *destination, int byteCount);
extern void playerBeginMoveToPositionSequence_Metropolis(
    unsigned char *player, const float *target,
    int sourceMobyAddress, int durationTicks, float speed);

/* attachedMoby10aeChildListAdd_Metropolis  40 instructions
 * contract : insert into the first empty child slot, or replace one random slot
 *            after deleting and unregistering its current child when full
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the full-list predicate and list contents are trusted
 *
 * ## FULL-LIST REPLACEMENT RELOADS THE SLOT BETWEEN DELETE AND REMOVE
 */
void attachedMoby10aeChildListAdd_Metropolis(Moby *childMoby)
{
    if (!attachedMoby10aeChildListIsFull_Metropolis()) {
        int slot;

        for (slot = 0; slot < 16; ++slot) {
            if (g_attachedMoby10aeChildList_Metropolis[slot] == 0) {
                g_attachedMoby10aeChildList_Metropolis[slot] = childMoby;
                return;
            }
        }
    } else {
        int slot = randomIntMod_Metropolis(16);

        attachedMobyDeleteOClass10aeChildWithBurst_Metropolis(
            g_attachedMoby10aeChildList_Metropolis[slot]);
        attachedMoby10aeChildListRemove_Metropolis(
            g_attachedMoby10aeChildList_Metropolis[slot]);
        g_attachedMoby10aeChildList_Metropolis[slot] = childMoby;
    }
}

/* attachedMoby10aePulseChildrenForParent_Metropolis  36 instructions
 * contract : find the first tracked child whose pvar +0x160 is parent and queue
 *            one five-second all-ones pulse with flags 0x10000
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * hand_reason: NO -- retail zeroes the temporary qword with MMI `por` and `sq`
 * risks    : nonnull child pvars are trusted; only the first match is pulsed
 *
 * ## THE PARENT POINTER IS ALSO FORWARDED AS THE SECOND INTEGER PULSE LANE
 */
void attachedMoby10aePulseChildrenForParent_Metropolis(Moby *parentMoby)
{
    int slot;

    if (parentMoby == 0)
        return;
    for (slot = 0; slot < 16; ++slot) {
        Moby *child = g_attachedMoby10aeChildList_Metropolis[slot];

        if (child != 0 &&
            *(Moby **)((unsigned char *)child->pVar + 0x160) == parentMoby) {
            float colorVector[4] = {1.0f, 1.0f, 1.0f, 1.0f};

            mobyColorPulseQueuePushDefault_Metropolis(
                child, parentMoby, 0x10000, colorVector, 5.0f);
            return;
        }
    }
}

/* attachedMobyQueuePlayerIndexedEffectGuberEvent_Metropolis  42 instructions
 * contract : create player-indexed priority-minus-one event, then append player,
 *            one qword position, effect scalar, and flag as four writes
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : player index is also used directly as event type; event/position
 *            pointers are trusted
 *
 * ## EFFECT PARAMETER IS THE FLOAT LANE IN F12; FLAG IS THE FOURTH INTEGER LANE
 */
void attachedMobyQueuePlayerIndexedEffectGuberEvent_Metropolis(
    float effectParam, Moby *moby, int playerIndex,
    const float *position, int flag)
{
    unsigned char payload[12];
    void *event = guberEventCreateForMoby_Metropolis(
        moby, playerIndex, 0, -1);

    *(int *)(payload + 0) = playerIndex;
    guberEventWriteBytes_Metropolis(event, payload, 4);
    guberEventWriteBytes_Metropolis(event, position, 16);
    *(float *)(payload + 4) = effectParam;
    guberEventWriteBytes_Metropolis(
        event, (const void *)((uintptr_t)payload | 4u), 4);
    *(int *)(payload + 8) = flag;
    guberEventWriteBytes_Metropolis(
        event, (const void *)((uintptr_t)payload | 8u), 4);
}

/* attachedMobyHandlePlayerIndexedEffectGuberEvent_Metropolis  55 instructions
 * contract : for low event types zero through seven, read player/position/speed/
 *            flag, start the player's 60-tick move sequence, and latch flag byte
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : payload player index is unbounded before table indexing; pvar first
 *            word is trusted as a moby-pool index
 *
 * ## THE SOURCE MOBY POINTER IS PASSED AS THE MOVE HELPER'S INTEGER ARGB LANE
 */
void attachedMobyHandlePlayerIndexedEffectGuberEvent_Metropolis(
    Moby *moby, void *eventPointer)
{
    unsigned char *event = (unsigned char *)eventPointer;
    unsigned char *pvars = (unsigned char *)moby->pVar;

    if ((*(unsigned int *)(event + 0) & 0x0Fu) < 8u) {
        float position[4];
        int playerIndex;
        float effectParam;
        int flag;

        guberEventReadBytes_Metropolis(event, &playerIndex, 4);
        guberEventReadBytes_Metropolis(event, position, 16);
        guberEventReadBytes_Metropolis(event, &effectParam, 4);
        guberEventReadBytes_Metropolis(event, &flag, 4);

        if (vaPlayerStructArray_Metropolis[playerIndex] != 0) {
            unsigned char *player =
                vaPlayerStructArray_Metropolis[playerIndex];
            unsigned char *sourceMoby = vaBEGIN_MOBY_PTR_Metropolis +
                *(int *)(pvars + 0x00) * 0x100;

            playerBeginMoveToPositionSequence_Metropolis(
                player, position, (int)(uintptr_t)sourceMoby, 0x3C,
                effectParam);
            vaPlayerStructArray_Metropolis[playerIndex][0x1A15] =
                (unsigned char)flag;
        }
    }
}
