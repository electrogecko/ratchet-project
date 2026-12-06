/* 109f/109e lifecycle controller
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void vaMobyDeleteFunc_Metropolis(void *moby);                            /* 0x46a7b0 */
extern void mobyRegisterTrackedMoby_Metropolis(void *moby, int mode);           /* 0x4dfe90 */
extern void effectActorRegisterOClassCallbacks_Metropolis(
    int oClass, void *update, void *deferred, void *create);                    /* 0x52f4f0 */
extern void effect109fUpdate_Metropolis(void *moby);                            /* 0x400e38 */
extern int effect109fDeferredTargetSearch_Metropolis(void *moby);               /* 0x3ffd00 */
extern void *effect109fCreateFromEvent_Metropolis(void *a, void *b, void *event); /* 0x3ffb50 */
extern void soundStopHandlesForOwner_Metropolis(void *moby, int mode);          /* 0x4b74c8 */
extern void *vaMobyCreateFunc_Metropolis(int oClass, int pvarSize);             /* 0x46a400 */
extern void mobySpawnInitFromSource_Metropolis(void *created, void *source);    /* 0x482fd8 */
extern float collSampleRaisedPointLineHit_Metropolis(
    const float *point, int a, int b, float raise);                             /* 0x476108 */
extern void mobyGetJointWorldPosition_Metropolis(void *moby, int joint, float *out); /* 0x46bb60 */
extern int family2HostIsLocalOrMigratable_Metropolis(int mobyIndex);            /* 0x5314c8 */
extern void *family2ObjectAllocOutgoingPacket_Metropolis(void);                 /* 0x531000 */
extern unsigned long long func_0x00197588(int kind);                            /* 0x197588 */
extern int family2ObjectBuildPacketHeader_Metropolis(
    int kind, unsigned long long id, int tag, int type, void *packet);           /* 0x530fc8 */
extern int vaCollMobysSphereFix_Metropolis(
    float radius, const float *position, int mode, void *ignore, int flags);    /* 0x444898 */

extern unsigned char *g_effectControllerGameState; /* 0x2417c0 -- pointer */
extern unsigned char *g_matchTeamControlTable;     /* 0x34f4ec -- pointer */
extern unsigned char *vaBEGIN_MOBY_PTR_Metropolis; /* 0x2485dc -- pointer */
extern int g_effect109fDefaultColorSelector;        /* 0x2473d4 */
extern int g_family2PacketTag;                      /* 0x1a5f78 */

#define MOBY_POSITION       0x0010
#define MOBY_STATE          0x0020
#define MOBY_UPDATE_DIST    0x0030
#define MOBY_MODE_BITS      0x0034
#define MOBY_PVAR           0x0068
#define MOBY_COLOR_BYTE     0x007E
#define MOBY_ROTATION_Z     0x00F8
#define MOBY_COLL_DATA      0x0098

#define PV_HEALTH                  0x0030
#define PV_HEALTH_ROUNDED          0x0034
#define PV_PAIRED_109E             0x0270
#define PV_TARGET_TABLE_INDEX      0x02B8
#define PV_EMPTY_RELEASE_TIMER     0x02CC
#define PV_ACTOR_TARGET_MODE       0x02F0
#define PV_CONTROLLER_LIFECYCLE    0x0348
#define PV_REACTIVATION_TIMER      0x034C
#define PV_DEFERRED_TARGET_STATE   0x0360
#define PV_RESET_HEALTH            0x03D0
#define PV_RETRY_INTERVAL          0x03D8

static void effect109fDisableMoby(unsigned char *moby)
{
    unsigned short mode = *(unsigned short *)(moby + MOBY_MODE_BITS);
    mode = (unsigned short)(mode | 0x0041);
    mode = (unsigned short)(mode & 0xEFFF);
    *(unsigned short *)(moby + MOBY_MODE_BITS) = mode;
    *(void **)(moby + MOBY_COLL_DATA) = 0;
    soundStopHandlesForOwner_Metropolis(moby, 1);
}

static int effect109fQueueControllerPacket(
    unsigned char *moby, unsigned char *pvars, int tagOffset)
{
    int *packet = (int *)family2ObjectAllocOutgoingPacket_Metropolis();
    int header;
    int *payload;
    unsigned long long id;
    if (packet == 0) return 0;
    id = func_0x00197588(2);
    header = family2ObjectBuildPacketHeader_Metropolis(
        0, id, g_family2PacketTag + tagOffset, 0x109F, packet);
    payload = (int *)((unsigned char *)packet + header);
    payload[0] = (int)((moby - vaBEGIN_MOBY_PTR_Metropolis) >> 8);
    payload[1] = *(int *)(pvars + PV_TARGET_TABLE_INDEX);
    packet[0] = header + 8;
    return 1;
}

/* effect109fControllerUpdate  1312 bytes / 328 instructions
 * contract : (void *moby) -> void
 * confidence: high
 * matchable: unlikely -- three packet sites, duplicated callback paths, and branch-likely exits
 * risks    : color selector and retry-interval meanings remain inferred
 *
 * Target-table `-1` plus state zero is a special initializer. Ordinary lifecycle-zero setup may
 * recreate a partner whose state is exactly 253 or 254 (255 is not tested), then dereferences that
 * partner even if allocation failed. It ground-snaps the 109f, aligns the partner, disables both,
 * and encodes a color selector in moby byte `+0x7e`.
 *
 * Host lifecycle promotion emits an eight-byte `(mobyIndex,targetTable)` packet tagged `+500`;
 * non-host promotion emits none. State 0x25 retries reactivation after an increasing 600-frame
 * interval and emits the same payload at tag `+5000` only on the host. State 0x27 resets
 * immediately and attempts the `+5000` packet without a host gate. Every header carries its packet
 * in hidden `$8`.
 */
void effect109fControllerUpdate_Metropolis(void *mobyPtr)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *p = *(unsigned char **)(moby + MOBY_PVAR);
    int lifecycle;

    if (*(int *)(p + PV_TARGET_TABLE_INDEX) == -1 && moby[MOBY_STATE] == 0) {
        unsigned char *paired;
        if (*(signed char *)(g_effectControllerGameState + 0x18D) == 0) {
            vaMobyDeleteFunc_Metropolis(moby);
            return;
        }
        mobyRegisterTrackedMoby_Metropolis(moby, -1);
        effectActorRegisterOClassCallbacks_Metropolis(
            0x109F, (void *)effect109fUpdate_Metropolis,
            (void *)effect109fDeferredTargetSearch_Metropolis,
            (void *)effect109fCreateFromEvent_Metropolis);
        moby[MOBY_STATE] = 0x26;
        *(int *)(p + PV_CONTROLLER_LIFECYCLE) = 2;
        effect109fDisableMoby(moby);
        paired = *(unsigned char **)(p + PV_PAIRED_109E);
        if (paired != 0) effect109fDisableMoby(paired);
        return;
    }

    lifecycle = *(int *)(p + PV_CONTROLLER_LIFECYCLE);
    if (lifecycle == 0) {
        unsigned char *paired;
        int selector = g_effect109fDefaultColorSelector;
        if (*(signed char *)(g_effectControllerGameState + 0x18D) == 0) {
            vaMobyDeleteFunc_Metropolis(moby);
            return;
        }
        mobyRegisterTrackedMoby_Metropolis(moby, -1);
        effectActorRegisterOClassCallbacks_Metropolis(
            0x109F, (void *)effect109fUpdate_Metropolis,
            (void *)effect109fDeferredTargetSearch_Metropolis,
            (void *)effect109fCreateFromEvent_Metropolis);
        *(int *)(p + PV_CONTROLLER_LIFECYCLE) = 1;
        moby[MOBY_UPDATE_DIST] = 0xFF;
        if ((unsigned int)*(int *)(p + PV_ACTOR_TARGET_MODE) < 2) {
            int index = *(int *)(p + PV_TARGET_TABLE_INDEX);
            selector = *(int *)(g_matchTeamControlTable + index * 4 + 0x88);
        }
        paired = *(unsigned char **)(p + PV_PAIRED_109E);
        if (paired == 0 || paired[MOBY_STATE] == 0xFE || paired[MOBY_STATE] == 0xFD) {
            paired = (unsigned char *)vaMobyCreateFunc_Metropolis(0x109E, 0);
            *(unsigned char **)(p + PV_PAIRED_109E) = paired;
            if (paired != 0) mobySpawnInitFromSource_Metropolis(paired, moby);
        }
        *(float *)(moby + MOBY_POSITION + 8) = collSampleRaisedPointLineHit_Metropolis(
            (const float *)(moby + MOBY_POSITION), 0, 0, 0.5f);
        paired = *(unsigned char **)(p + PV_PAIRED_109E);
        *(float *)(paired + MOBY_ROTATION_Z) = *(float *)(moby + MOBY_ROTATION_Z);
        mobyGetJointWorldPosition_Metropolis(moby, 0, (float *)(paired + MOBY_POSITION));
        effect109fDisableMoby(moby);
        moby[MOBY_COLOR_BYTE] = (unsigned char)(
            (moby[MOBY_COLOR_BYTE] & 0x8F) | 0x80 | (selector << 4));
        paired = *(unsigned char **)(p + PV_PAIRED_109E);
        if (paired != 0) effect109fDisableMoby(paired);
    } else {
        int host = family2HostIsLocalOrMigratable_Metropolis(
            (int)((moby - vaBEGIN_MOBY_PTR_Metropolis) >> 8));
        if (lifecycle == 1) {
            if (host && !effect109fQueueControllerPacket(moby, p, 500)) return;
            *(int *)(p + PV_CONTROLLER_LIFECYCLE) = 2;
            effectActorRegisterOClassCallbacks_Metropolis(
                0x109F, (void *)effect109fUpdate_Metropolis,
                (void *)effect109fDeferredTargetSearch_Metropolis,
                (void *)effect109fCreateFromEvent_Metropolis);
        }
    }

    if (moby[MOBY_STATE] == 0x25) {
        int timer = *(int *)(p + PV_REACTIVATION_TIMER) + 1;
        *(int *)(p + PV_EMPTY_RELEASE_TIMER) = 0;
        *(int *)(p + PV_REACTIVATION_TIMER) = timer;
        if (timer > *(int *)(p + PV_RETRY_INTERVAL)) {
            int clear = vaCollMobysSphereFix_Metropolis(
                2.0f, (const float *)(moby + MOBY_POSITION), 1, 0, 0);
            *(int *)(p + PV_RETRY_INTERVAL) += 600;
            if (clear == 0) {
                float health = *(float *)(p + PV_RESET_HEALTH);
                moby[MOBY_STATE] = 0;
                *(int *)(p + PV_DEFERRED_TARGET_STATE) = 0;
                *(float *)(p + PV_HEALTH) = health;
                *(unsigned short *)(p + PV_HEALTH_ROUNDED) = (unsigned short)(int)health;
                if (family2HostIsLocalOrMigratable_Metropolis(
                        (int)((moby - vaBEGIN_MOBY_PTR_Metropolis) >> 8)) &&
                    !effect109fQueueControllerPacket(moby, p, 5000)) return;
            }
        }
    }

    if (moby[MOBY_STATE] == 0x27) {
        float health = *(float *)(p + PV_RESET_HEALTH);
        *(int *)(p + PV_EMPTY_RELEASE_TIMER) = 0;
        ++*(int *)(p + PV_REACTIVATION_TIMER);
        moby[MOBY_STATE] = 0;
        *(int *)(p + PV_DEFERRED_TARGET_STATE) = 0;
        *(float *)(p + PV_HEALTH) = health;
        *(unsigned short *)(p + PV_HEALTH_ROUNDED) = (unsigned short)(int)health;
        (void)effect109fQueueControllerPacket(moby, p, 5000);
    }
}
