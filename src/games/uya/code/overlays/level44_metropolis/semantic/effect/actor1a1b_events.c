/* 1a1b actor-event processing and release burst
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 { float x, y, z, w; } Vec4;

extern void mobySetStateAndRememberPrevious_Metropolis(void *moby, int state, int previous); /* 0x475180 */
extern void mobyAnimBlendToSequence_Metropolis(void *moby, int seq, int a, int ticks); /* 0x474e40 */
extern int family2MobyGetLocalStateLatch_Metropolis(void *moby);                /* 0x530cf0 */
extern void *family2ObjectFreeQueuedPacket_Metropolis(void *packet, void **head); /* 0x531110 */
extern void *vaGetMissionDef_Metropolis(int playerIndex);                      /* 0x4dfbe8, returns Player */
extern void family2MobySetLocalStateLatch_Metropolis(void *moby, int packetTag); /* 0x530d10 */
extern void family2MobyClearLocalStateLatch_Metropolis(
    void *moby, int ownerUid, int packetTag);                                   /* 0x530d40 */
extern void soundStopHandle_Metropolis(int handle);                             /* 0x4b7558 */
extern void effectEmitDirectionalParticleBurst_Metropolis(
    float a, float b, float c, float d, float e, float f, float g,
    void *moby, const float *direction, const float *position,
    int h, int i, int j, int k, int l,
    int stack0, int stack1, int stack2, int stack3);                            /* 0x47a9b8 */
extern void effectEmitImpactBurst_Metropolis(
    float a, float b, float c, float d, float e, float f, float g, float h,
    void *moby, int count, const void *anchor, int alpha,
    int i, int j, int k, int l, int stack0, int stack1);                        /* 0x47f8d0 */
extern void family2ObjectReleaseForMobyAndQueuePacket_Metropolis(void *moby);   /* 0x5313b8 */
extern void soundStopHandlesForOwner_Metropolis(void *moby, int mode);          /* 0x4b74c8 */
extern int family2ActorTargetResolveUidPosition_Metropolis(
    int uid, float *out, int mode, int allowFallback);                          /* 0x530438 */

extern int g_family2PacketTag;                      /* 0x1a5f78 */
extern unsigned char g_effectDefaultAnchor[];       /* 0x242ab0 */
extern unsigned char g_soundHandleRecords[];        /* 0x1fe1a0, stride 0x80 */

#define MOBY_POSITION       0x0010
#define MOBY_STATE          0x0020
#define MOBY_MODE_BITS      0x0034
#define MOBY_ANIM_SEQUENCE  0x0043
#define MOBY_PVAR           0x0068
#define MOBY_GUBER          0x0090
#define MOBY_COLL_DATA      0x0098

#define GUBER_PACKET_HEAD       0x0038
#define PACKET_TYPE             0x0008
#define PACKET_TAG              0x0010
#define PACKET_SUBTYPE          0x0014
#define PACKET_PAYLOAD          0x0018
#define PACKET_NEXT             0x0084

#define PV_EVENT_VECTOR         0x0220
#define PV_EVENT_SCALE_0        0x0230
#define PV_EVENT_SCALE_1        0x0238
#define PV_DEFERRED_STATE       0x02A4
#define PV_BURST_VECTOR         0x02B0
#define PV_TARGET_ACTOR_UID     0x02C0
#define PV_SOUND_HANDLE         0x02CC
#define PV_TRACKED_ACTOR_UID    0x02E0
#define PV_TARGET_POSITION      0x02D0

#define PLAYER_UID              0x0000
#define PLAYER_OWNER_OBJECT     0x2558

/* effect1a1bProcessActorEvents  1168 bytes / 292 instructions
 * contract : (int actorUid, void *moby) -> void
 * confidence: high
 * matchable: unlikely -- use-after-free, unreachable loop exit, and two very wide burst calls
 * risks    : event subtype names and directional-burst payload roles remain structural
 *
 * Future-tag packets are skipped without freeing. Type-one subtypes 0..3 select states 7,2,3,4;
 * unknown subtypes and unknown top-level types are freed. Subtype one frees its packet and then
 * reads the old packet tag while scanning exactly four player slots. The subsequent `index==8`
 * latch-clear test is unreachable. Reproduce both defects rather than repairing them.
 *
 * Type two validates/stops pvar sound handle, emits a 19-input directional burst and the full
 * impact burst `(3,6,3,6,-1,-1,1,1)`, releases the actor, enters state 0x25, disables collision,
 * and returns without locally freeing that packet. After queue exhaustion, any tracked UID other
 * than zero—including -1—is passed to target-position resolution.
 */
void effect1a1bProcessActorEvents_Metropolis(int actorUid, void *mobyPtr)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *guber = *(unsigned char **)(moby + MOBY_GUBER);
    unsigned char *p = *(unsigned char **)(moby + MOBY_PVAR);
    void *packet = *(void **)(guber + GUBER_PACKET_HEAD);
    (void)actorUid;

    while (packet != 0) {
        unsigned char *record = (unsigned char *)packet;
        int type;
        if (g_family2PacketTag < *(int *)(record + PACKET_TAG)) {
            packet = *(void **)(record + PACKET_NEXT);
            continue;
        }
        type = *(int *)(record + PACKET_TYPE);
        if (type == 1) {
            int subtype = *(int *)(record + PACKET_SUBTYPE);
            if (subtype == 0) {
                mobySetStateAndRememberPrevious_Metropolis(moby, 7, -1);
                if (moby[MOBY_ANIM_SEQUENCE] != 2) {
                    mobyAnimBlendToSequence_Metropolis(moby, 2, 0, 6);
                }
                *(Vec4 *)(p + PV_EVENT_VECTOR) = *(Vec4 *)(record + PACKET_PAYLOAD);
            } else if (subtype == 1) {
                int i;
                void *player = 0;
                mobySetStateAndRememberPrevious_Metropolis(moby, 2, -1);
                *(float *)(p + PV_EVENT_SCALE_0) = 0.8f;
                *(float *)(p + PV_EVENT_SCALE_1) = 0.1f;
                if (moby[MOBY_ANIM_SEQUENCE] != 2) {
                    mobyAnimBlendToSequence_Metropolis(moby, 2, 0, 6);
                }
                *(int *)(p + PV_TRACKED_ACTOR_UID) = *(int *)(record + PACKET_PAYLOAD);
                if (!family2MobyGetLocalStateLatch_Metropolis(moby)) {
                    *(int *)(p + PV_DEFERRED_STATE) = 4;
                    *(int *)(p + PV_TARGET_ACTOR_UID) = *(int *)(p + PV_TRACKED_ACTOR_UID);
                }
                packet = family2ObjectFreeQueuedPacket_Metropolis(
                    packet, (void **)(guber + GUBER_PACKET_HEAD));
                if (*(int *)(p + PV_TRACKED_ACTOR_UID) != -1) {
                    for (i = 0; i < 4; ++i) {
                        player = vaGetMissionDef_Metropolis(i);
                        if (*(int *)((unsigned char *)player + PLAYER_UID) ==
                            *(int *)(p + PV_TRACKED_ACTOR_UID)) {
                            /* Deliberate read from the freed packet record. */
                            family2MobySetLocalStateLatch_Metropolis(
                                moby, *(int *)(record + PACKET_TAG));
                        }
                    }
                    if (i == 8) { /* unreachable: loop terminates at four */
                        unsigned char *owner = *(unsigned char **)(
                            (unsigned char *)player + PLAYER_OWNER_OBJECT);
                        family2MobyClearLocalStateLatch_Metropolis(
                            moby, *(int *)owner, *(int *)(record + PACKET_TAG));
                    }
                }
                continue;
            } else if (subtype == 2) {
                *(float *)(p + PV_EVENT_SCALE_0) = 0.8f;
                *(float *)(p + PV_EVENT_SCALE_1) = 0.5f;
                if (moby[MOBY_ANIM_SEQUENCE] != 2) {
                    mobyAnimBlendToSequence_Metropolis(moby, 2, 0, 3);
                }
                mobySetStateAndRememberPrevious_Metropolis(moby, 3, -1);
                if (!family2MobyGetLocalStateLatch_Metropolis(moby)) {
                    *(int *)(p + PV_DEFERRED_STATE) = 1;
                }
            } else if (subtype == 3) {
                mobySetStateAndRememberPrevious_Metropolis(moby, 4, -1);
                if (moby[MOBY_ANIM_SEQUENCE] != 3) {
                    mobyAnimBlendToSequence_Metropolis(moby, 3, 0, 3);
                }
                if (!family2MobyGetLocalStateLatch_Metropolis(moby)) {
                    *(int *)(p + PV_DEFERRED_STATE) = 10;
                }
            }
        } else if (type == 2) {
            int handle = *(int *)(p + PV_SOUND_HANDLE);
            if (handle != -1) {
                unsigned char *sound = g_soundHandleRecords + handle * 0x80;
                if (*(void **)(sound + 0xDC) == moby && sound[0xD0] != 0) {
                    soundStopHandle_Metropolis(handle);
                }
            }
            *(int *)(p + PV_SOUND_HANDLE) = -1;
            effectEmitDirectionalParticleBurst_Metropolis(
                2.0f, 0.0f, 2.0f, 1.0f, 9.0f, 1.0f, 0.0f,
                moby, (const float *)(p + PV_BURST_VECTOR),
                (const float *)(moby + MOBY_POSITION), 5, 2, 4, -1, 0,
                1, -1, 0, 0x01010001);
            effectEmitImpactBurst_Metropolis(
                3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f,
                moby, 15, g_effectDefaultAnchor, 0xFF, 180, 0, 0, 35, 0, 3);
            family2ObjectReleaseForMobyAndQueuePacket_Metropolis(moby);
            mobySetStateAndRememberPrevious_Metropolis(moby, 0x25, -1);
            *(void **)(moby + MOBY_COLL_DATA) = 0;
            {
                unsigned short mode = *(unsigned short *)(moby + MOBY_MODE_BITS);
                mode = (unsigned short)(mode | 0x0041);
                mode = (unsigned short)(mode & 0xEFFF);
                *(unsigned short *)(moby + MOBY_MODE_BITS) = mode;
            }
            soundStopHandlesForOwner_Metropolis(moby, 1);
            return;
        }
        packet = family2ObjectFreeQueuedPacket_Metropolis(
            packet, (void **)(guber + GUBER_PACKET_HEAD));
    }

    if (*(int *)(p + PV_TRACKED_ACTOR_UID) != 0) {
        family2ActorTargetResolveUidPosition_Metropolis(
            *(int *)(p + PV_TRACKED_ACTOR_UID), (float *)(p + PV_TARGET_POSITION), -1, 0);
    }
}
