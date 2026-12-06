/* oClass 0x166f path-source controller update.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

typedef struct OClass166fVec4 {
    float x;
    float y;
    float z;
    float w;
} OClass166fVec4;

extern unsigned char *vaBEGIN_MOBY_PTR_Metropolis;              /* 0x2485dc */
extern unsigned short *g_effectPathLists[];                     /* 0x28eaa0 */
extern int g_effectPathListMaxIndex;                            /* 0x248618 */
extern unsigned char g_effectNetworkEnabled;                    /* 0x1a5fb8 */
extern Moby *g_vaCollidedMoby;                                  /* 0x25ba18 */

extern int effectActorRegisterOClassCallbacks_Metropolis(
    int oClass, void *update, void *deferred, void *create);     /* 0x52f4f0 */
extern void effect109dUpdate_Metropolis(Moby *moby);             /* 0x3e5950 */
extern void effect109dDeferredTargetSearch_Metropolis(Moby *moby);/* 0x3e3ca8 */
extern void *effect109dCreateFromEvent_Metropolis(
    void *a, void *b, void *event);                             /* 0x3e3460 */
extern void mobyRegisterTrackedMoby_Metropolis(Moby *moby, int slot);/* 0x4dfe90 */
extern int vaCollMobysSphereFix_Metropolis(
    float radius, const float *position, int flags,
    Moby *ignoreMoby, void *descriptor);                        /* 0x444898 */
extern void oClass166fRefreshTrackedMoby_Metropolis(
    unsigned char **trackedMobySlot, int *sourceUidSlot);       /* 0x409bb0 */
extern int oClass166fTrackedSlotsEmpty_Metropolis(const void *pvars);/* 0x409c90 */
extern int oClass166fLinkedSourceIsCurrent_Metropolis(const void *moby);/* 0x409c30 */
extern void vaFastDecTimeInt_Metropolis(int *timer);             /* 0x451b78 */
extern void effect109dGroupQueueCreateChildren_Metropolis(
    const OClass166fVec4 *position, int pathIndex, int valueA,
    int *sourceUids, int valueB, int linkedSourceUid, int valueC);/* 0x3e3148 */

#define OC166F_I32(base, offset) \
    (*(int *)((unsigned char *)(base) + (offset)))
#define OC166F_PTR(base, offset) \
    (*(void **)((unsigned char *)(base) + (offset)))

/* oClass166fUpdate_Metropolis  162 instructions
 * contract : initialize the 109d callback/path sources, refresh five UID-keyed
 *            child caches, and queue a replacement group when its retry gates clear
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : retail copies the queue position with lq/sq; the callback registration
 *            is deliberately repeated once per cleared source slot
 */
void oClass166fUpdate_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    int *sourceUids = (int *)(pvars + 0x70);
    unsigned char **trackedMobies = (unsigned char **)(pvars + 0xa4);
    int slot;

    moby->updateDist = (char)0xff;
    if (moby->state == 0) {
        unsigned int pathIndex;
        unsigned short *first;
        unsigned short *cursor;

        for (slot = 0; slot < 5; ++slot) {
            sourceUids[slot] = 0;
            trackedMobies[slot] = 0;
            effectActorRegisterOClassCallbacks_Metropolis(
                0x109d,
                (void *)effect109dUpdate_Metropolis,
                (void *)effect109dDeferredTargetSearch_Metropolis,
                (void *)effect109dCreateFromEvent_Metropolis);
        }

        pathIndex = (unsigned int)OC166F_I32(pvars, 0xbc);
        first = g_effectPathLists[pathIndex];
        cursor = first;
        if ((pathIndex & 0xff) != 0xff &&
            (int)pathIndex <= g_effectPathListMaxIndex && cursor != 0) {
            for (;;) {
                Moby *pathMoby = (Moby *)(
                    vaBEGIN_MOBY_PTR_Metropolis +
                    ((unsigned int)*cursor & 0x7fffu) * 0x100);

                if (pathMoby == 0)
                    break;
                mobyRegisterTrackedMoby_Metropolis(pathMoby, -1);
                ++cursor;

                pathIndex = (unsigned int)OC166F_I32(pvars, 0xbc);
                if ((pathIndex & 0xff) == 0xff ||
                    (int)pathIndex > g_effectPathListMaxIndex || cursor == 0) {
                    break;
                }
                if ((short)cursor[-1] < 0 &&
                    cursor != g_effectPathLists[pathIndex]) {
                    break;
                }
            }
        }

        if (OC166F_I32(pvars, 0x84) < 1)
            OC166F_I32(pvars, 0x84) = 30;
        if (vaCollMobysSphereFix_Metropolis(
                3.0f, moby->position, 1, 0, 0) != 0) {
            OC166F_PTR(pvars, 0x98) = g_vaCollidedMoby;
        }
        moby->state = 1;
    }

    if (g_effectNetworkEnabled != 0) {
        OClass166fVec4 queuePosition;

        for (slot = 0; slot < 5; ++slot) {
            oClass166fRefreshTrackedMoby_Metropolis(
                &trackedMobies[slot], &sourceUids[slot]);
        }

        if (oClass166fTrackedSlotsEmpty_Metropolis(pvars))
            vaFastDecTimeInt_Metropolis((int *)(pvars + 0x90));
        if (OC166F_I32(pvars, 0x90) > 0)
            return;
        if (!oClass166fLinkedSourceIsCurrent_Metropolis(moby))
            return;
        if (vaCollMobysSphereFix_Metropolis(
                3.0f, moby->position, 1,
                (Moby *)OC166F_PTR(pvars, 0x98), 0) != 0) {
            return;
        }

        queuePosition = *(const OClass166fVec4 *)moby->position;
        effect109dGroupQueueCreateChildren_Metropolis(
            &queuePosition, OC166F_I32(pvars, 0xbc), -1,
            sourceUids, -1, OC166F_I32(pvars, 0xa0), -1);
    }

    OC166F_I32(pvars, 0x90) = OC166F_I32(pvars, 0x84) * 60;
}
