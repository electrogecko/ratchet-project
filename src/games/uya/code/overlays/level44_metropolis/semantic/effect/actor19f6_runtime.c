/* 19f6 creation, target search, event processing and runtime update
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 { float x, y, z, w; } Vec4;

extern int family2ObjectIsLocalOwner_Metropolis(void *event);                     /* 0x530fb0 */
extern void *family2ObjectCreateOrReuseMoby_Metropolis(
    int oClass, int eventUid, int eventObject, int localOwner, int eventSequence); /* 0x531248 */
extern void memFill32_Metropolis(void *dst, int value, int bytes);                /* 0x451c90 */
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(void *moby);             /* 0x46d628 */
extern void mobySetStateAndRememberPrevious_Metropolis(
    void *moby, int state, int previous);                                         /* 0x475180 */
extern void *family2ObjectFreeQueuedPacket_Metropolis(void *packet, void **head); /* 0x531110 */
extern void family2ObjectReleaseForMobyAndQueuePacket_Metropolis(void *moby);     /* 0x5313b8 */
extern void family2ObjectUnregisterActiveActorTarget_Metropolis(int actorUid);    /* 0x52f8f0 */
extern void family2ObjectRegisterActiveActorTarget_Metropolis(int actorUid, int mode); /* 0x52f7c0 */
extern void family2ObjectQueueReleasePacket_Metropolis(int actorUid);             /* 0x531470 */
extern void vaSoundMobyPlayFunc_Metropolis(int sound, int flags, void *moby);     /* 0x4b78b0 */
extern void soundStopHandlesForOwner_Metropolis(void *moby, int mode);            /* 0x4b74c8 */
extern void effectEmitImpactBurst_Metropolis(
    float loA, float hiA, float loB, float hiB,
    float loC, float hiC, float loD, float hiD,
    void *moby, int count, const void *anchor, int alpha,
    int e, int f, int g, int h, int i, int j);                                   /* 0x47f8d0 */
extern int family2ActorTargetFindNearbyUid_Metropolis(
    float radius, float minHeight, float maxHeight,
    void *moby, int targetMode, int a, int b);                                   /* 0x52fe80 */
extern void *vaGuberGetObjectByUID_Metropolis(int uid);                          /* 0x4e0e88 */
extern void mobyGetJointWorldPosition_Metropolis(void *moby, int joint, float *out); /* 0x46bb60 */
extern int effect109aQueueCreateFromPosition_Metropolis(
    const float *position, int teamSlot, int linkedMobyIndex, int targetUid);      /* 0x3e1248 */
extern void *family2ObjectAllocOutgoingPacket_Metropolis(void);                  /* 0x531000 */
extern int family2ObjectBuildPacketHeader_Metropolis(
    int kind, unsigned long long id, int tag, int type, void *packet);            /* 0x530fc8 */
extern void *family2ObjectFindByUid_Metropolis(int uid);                         /* 0x530f20 */
extern float collSampleRaisedPointLineHit_Metropolis(
    const float *point, int a, int b, float raise);                              /* 0x476108 */
extern int family2ActorUpdateDamagePulseState_Metropolis(
    void *moby, void *pulse, int mode);                                           /* 0x531528 */
extern int family2MobyGetLocalStateLatch_Metropolis(void *moby);                 /* 0x530cf0 */
extern float vecDistanceSquared_Metropolis(const float *a, const float *b);       /* 0x4520d0 */
extern void mobyRefreshEffectFacingVector_Metropolis(void *moby);                /* 0x476ed8 */
extern int mobyConsumeStateEntryLatch_Metropolis(void *moby);                    /* 0x483030 */
extern void mobyAnimBlendToSequence_Metropolis(void *moby, int sequence,
                                                int a, int b);                    /* 0x474e40 */
extern unsigned int mobyUpdateEffectMotionAndDamagePulse_Metropolis(
    void *moby, void *pulse);                                                      /* 0x4811e8 */

extern int *g_vaMissionDefCount;                      /* 0x2412a0 -- pointer */
extern int g_family2PacketTag;                        /* 0x1a5f78 */
extern unsigned char g_effectDefaultAnchor[];         /* 0x242ab0 */
extern unsigned char *g_matchTeamControlTable;        /* 0x34f4ec -- pointer */
extern Vec4 g_vaGameCamera;                            /* 0x24a040 */

#define MOBY_POSITION       0x0010
#define MOBY_STATE          0x0020
#define MOBY_UPDATE_DIST    0x0030
#define MOBY_DRAWN          0x0031
#define MOBY_DRAW_DIST      0x0032
#define MOBY_MODE_BITS      0x0034
#define MOBY_ANIM_SEQUENCE  0x0043
#define MOBY_MOTION_FLAGS   0x0060
#define MOBY_FIELD_62       0x0062
#define MOBY_PVAR           0x0068
#define MOBY_SHADOW_INDEX   0x006F
#define MOBY_GUBER          0x0090
#define MOBY_COLL_DATA      0x0098

#define GUBER_UID           0x0000
#define GUBER_TARGET_MOBY   0x0018
#define GUBER_PACKET_HEAD   0x0038

#define PV_PROGRESS_FLOAT       0x0030
#define PV_PROGRESS_SHORT       0x0034
#define PV_RELEASE_STATE        0x003E
#define PV_COLOR_PULSE          0x00E0
#define PV_FLAGS_118            0x0118
#define PV_TARGET_BYTE_128      0x0128
#define PV_NEAR_SCALAR_A        0x0138
#define PV_NEAR_SCALAR_B        0x013C
#define PV_ANIM_MODE_A          0x00F0
#define PV_ANIM_MODE_B          0x00F1
#define PV_ANIM_MODE_C          0x00F2
#define PV_TEAM_CONTROL_SLOT    0x01A0
#define PV_RUNTIME_CLEAR        0x01A4
#define PV_ACTIVE_TARGET_OBJECT 0x01A8
#define PV_ACTIVE_TARGET_UID    0x01AC
#define PV_LIFECYCLE_MODE       0x01B0
#define PV_TARGET_SEARCH_STATE  0x01B4
#define PV_TARGET_SEARCH_TIMER  0x01B8
#define PV_RUNTIME_WORD_1C0     0x01C0
#define PV_SETUP_PROGRESS_MAX   0x01C4
#define PV_TARGET_SEARCH_RADIUS 0x01C8
#define PV_SEARCH_COOLDOWN      0x01CC
#define PV_LINKED_SETUP_INDEX   0x01D0
#define PV_TARGET_RESCAN_TIMER  0x01D4

#define PACKET_TYPE             0x0008
#define PACKET_TAG              0x0010
#define PACKET_SUBTYPE          0x0014
#define PACKET_NEXT             0x0084

/* effect19f6CreateFromEvent  292 bytes / 73 instructions
 * contract : (void *unused0, void *unused1, void *eventRecord) -> void *
 * confidence: high
 * matchable: unknown
 * risks    : preserved setup fields remain generically named
 *
 * ## CREATE/REUSE AGAIN HAS A HIDDEN `$8` EVENT WORD
 *
 * As in 1a91, event `+0x18` follows oClass, `+0x0c`, `+0x04`, and local-owner result. The pvar
 * clear covers 0x48 bytes from `+0x1a4`; progress/radius/cooldown/linked-index are saved first and
 * restored after. Cooldown is clamped to at least 250. Progress conversion is `trunc.w.s`, not
 * the FCSR-dependent ROUND/FLOOR construct printed by Ghidra.
 */
void *effect19f6CreateFromEvent_Metropolis(
    void *unused0, void *unused1, void *eventRecord)
{
    unsigned char *event = (unsigned char *)eventRecord;
    unsigned char *moby;
    unsigned char *pvars;
    int localOwner;
    float progress, radius;
    int cooldown, linkedIndex;
    (void)unused0;
    (void)unused1;

    localOwner = family2ObjectIsLocalOwner_Metropolis(eventRecord);
    moby = (unsigned char *)family2ObjectCreateOrReuseMoby_Metropolis(
        0x19F6, *(int *)(event + 0x0C), *(int *)(event + 0x04),
        localOwner, *(int *)(event + 0x18));
    if (moby == 0) return 0;

    moby[MOBY_UPDATE_DIST] = 0x7F;
    *(unsigned short *)(moby + MOBY_DRAW_DIST) = 0x007F;
    *(unsigned short *)(moby + MOBY_MODE_BITS) |= 0x0020;
    pvars = *(unsigned char **)(moby + MOBY_PVAR);
    if (*g_vaMissionDefCount >= 2) moby[MOBY_FIELD_62] = 1;
    *(int *)(pvars + PV_RUNTIME_WORD_1C0) = 0;
    moby[MOBY_STATE] = 0;
    *(int *)(pvars + PV_TARGET_SEARCH_STATE) = 0;

    progress = *(float *)(pvars + PV_SETUP_PROGRESS_MAX);
    cooldown = *(int *)(pvars + PV_SEARCH_COOLDOWN);
    radius = *(float *)(pvars + PV_TARGET_SEARCH_RADIUS);
    linkedIndex = *(int *)(pvars + PV_LINKED_SETUP_INDEX);
    memFill32_Metropolis(pvars + PV_RUNTIME_CLEAR, 0, 0x48);
    if (cooldown < 250) cooldown = 250;
    *(int *)(pvars + PV_LINKED_SETUP_INDEX) = linkedIndex;
    *(float *)(pvars + PV_TARGET_SEARCH_RADIUS) = radius;
    *(float *)(pvars + PV_SETUP_PROGRESS_MAX) = progress;
    *(float *)(pvars + PV_PROGRESS_FLOAT) = progress;
    *(unsigned short *)(pvars + PV_PROGRESS_SHORT) = (unsigned short)(int)progress;
    *(int *)(pvars + PV_LIFECYCLE_MODE) = 2;
    *(int *)(pvars + PV_SEARCH_COOLDOWN) = cooldown;
    mobyRefreshTransformBoundsAndGrid_Metropolis(moby);
    return moby;
}

/* effect19f6ProcessActorEvents  428 bytes / 107 instructions
 * contract : (int actorUid, void *moby) -> void
 * confidence: high
 * matchable: unknown
 * risks    : packet type names are not available
 *
 * Future-tag packets and type-one packets with nonzero subtype advance through `+0x84` without
 * being freed. Type-one subtype zero enters state 2 and is freed. Unknown top-level types are
 * freed. Type two emits the full `(3,7,4,7,-1,-1,1,1)` eighteen-input burst, then releases and
 * enters state `0x25` without freeing that packet locally.
 */
void effect19f6ProcessActorEvents_Metropolis(int actorUid, void *mobyPtr)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *guber = *(unsigned char **)(moby + MOBY_GUBER);
    void *packet = *(void **)(guber + GUBER_PACKET_HEAD);
    while (packet != 0) {
        unsigned char *p = (unsigned char *)packet;
        int type;
        if (g_family2PacketTag < *(int *)(p + PACKET_TAG)) {
            packet = *(void **)(p + PACKET_NEXT);
            continue;
        }
        type = *(int *)(p + PACKET_TYPE);
        if (type == 1) {
            if (*(int *)(p + PACKET_SUBTYPE) != 0) {
                packet = *(void **)(p + PACKET_NEXT);
                continue;
            }
            mobySetStateAndRememberPrevious_Metropolis(moby, 2, -1);
        } else if (type == 2) {
            unsigned short mode;
            effectEmitImpactBurst_Metropolis(
                3.0f, 7.0f, 4.0f, 7.0f, -1.0f, -1.0f, 1.0f, 1.0f,
                moby, 15, g_effectDefaultAnchor, 0xFF, 180, 0, 0, 35, 0, 3);
            vaSoundMobyPlayFunc_Metropolis(2, 0, moby);
            family2ObjectReleaseForMobyAndQueuePacket_Metropolis(moby);
            family2ObjectUnregisterActiveActorTarget_Metropolis(actorUid);
            *(void **)(moby + MOBY_COLL_DATA) = 0;
            mode = *(unsigned short *)(moby + MOBY_MODE_BITS);
            mode = (unsigned short)(mode | 0x0041);
            mode = (unsigned short)(mode & 0xEFFF);
            *(unsigned short *)(moby + MOBY_MODE_BITS) = mode;
            soundStopHandlesForOwner_Metropolis(moby, 1);
            mobySetStateAndRememberPrevious_Metropolis(moby, 0x25, -1);
            return;
        }
        packet = family2ObjectFreeQueuedPacket_Metropolis(
            packet, (void **)(guber + GUBER_PACKET_HEAD));
    }
}

/* effect19f6DeferredTargetSearch  500 bytes / 125 instructions
 * contract : (void *moby) -> void
 * confidence: high
 * matchable: unknown
 * risks    : the candidate-guber rejection chain has only structural names
 *
 * ## THE NEARBY SEARCH HAS THREE FLOAT LANES, NOT TWO
 *
 * `$f12/$f13/$f14 = (radius,-1,10)` while moby/mode/zeros occupy `$4..$7`. This also corrected
 * batch 116's 109a call, which omitted `$f13=-1`. Invalid active objects rescan only after the
 * incremented timer exceeds 10; one exact nested oClass-107e guber shape rejects the candidate.
 *
 * Accepted search queues a 109a create at joint zero, enters state 2, and optionally emits a
 * header-only packet. That header helper consumes the packet in `$8`, and its returned size is
 * stored directly as packet word zero.
 */
void effect19f6DeferredTargetSearch_Metropolis(void *mobyPtr)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *pvars = *(unsigned char **)(moby + MOBY_PVAR);
    unsigned char *guber = *(unsigned char **)(moby + MOBY_GUBER);
    int state = *(int *)(pvars + PV_TARGET_SEARCH_STATE);
    int actorUid = *(int *)(guber + GUBER_UID);

    if (state == 0) {
        *(int *)(pvars + PV_TARGET_SEARCH_STATE) = 1;
        return;
    }
    if (state == 2) {
        int timer = *(int *)(pvars + PV_TARGET_SEARCH_TIMER) + 1;
        *(int *)(pvars + PV_TARGET_SEARCH_TIMER) = timer;
        if (timer > *(int *)(pvars + PV_SEARCH_COOLDOWN)) {
            *(int *)(pvars + PV_TARGET_SEARCH_STATE) = 1;
            *(void **)(pvars + PV_ACTIVE_TARGET_OBJECT) =
                family2ObjectFindByUid_Metropolis(*(int *)(pvars + PV_ACTIVE_TARGET_UID));
        }
        return;
    }
    if (state != 1) return;

    {
        unsigned char *active = *(unsigned char **)(pvars + PV_ACTIVE_TARGET_OBJECT);
        int candidateUid = -1;
        if (active == 0 || active[MOBY_DRAWN] == 0 ||
            *(short *)(*(unsigned char **)(active + 0x1C) + 0xAA) != 0x109A) {
            int timer = *(int *)(pvars + PV_TARGET_RESCAN_TIMER) + 1;
            *(int *)(pvars + PV_TARGET_RESCAN_TIMER) = timer;
            if (timer <= 10) return;
            candidateUid = family2ActorTargetFindNearbyUid_Metropolis(
                *(float *)(pvars + PV_TARGET_SEARCH_RADIUS), -1.0f, 10.0f,
                moby,
                *(int *)(g_matchTeamControlTable +
                         *(int *)(pvars + PV_TEAM_CONTROL_SLOT) * 4 + 0x88),
                0, 0);
            if (candidateUid == -1) return;
            {
                unsigned char *candidate =
                    (unsigned char *)vaGuberGetObjectByUID_Metropolis(candidateUid);
                if (candidate != 0 && (candidate[3] & 0x0F) == 0 &&
                    *(void **)(candidate + 0x2528) != 0 &&
                    *(short *)(*(unsigned char **)(
                        *(unsigned char **)(candidate + 0x2528) + 0x2D0) + 0xAA) == 0x107E)
                    candidateUid = -1;
            }
            if (candidateUid == -1) return;
            *(int *)(pvars + PV_TARGET_RESCAN_TIMER) = 0;
        }

        if (candidateUid != -1) {
            Vec4 jointPosition;
            int queuedUid;
            int *packet;
            mobyGetJointWorldPosition_Metropolis(moby, 0, (float *)&jointPosition);
            queuedUid = effect109aQueueCreateFromPosition_Metropolis(
                (const float *)&jointPosition,
                *(int *)(pvars + PV_TEAM_CONTROL_SLOT),
                *(int *)(pvars + PV_LINKED_SETUP_INDEX), -1);
            *(int *)(pvars + PV_TARGET_SEARCH_TIMER) = 0;
            *(int *)(pvars + PV_ACTIVE_TARGET_UID) = queuedUid;
            *(int *)(pvars + PV_TARGET_SEARCH_STATE) = 2;
            packet = (int *)family2ObjectAllocOutgoingPacket_Metropolis();
            if (packet != 0) {
                packet[0] = family2ObjectBuildPacketHeader_Metropolis(
                    1, (unsigned long long)(long long)actorUid,
                    g_family2PacketTag + 500, 0, packet);
            }
        }
    }
}

/* effect19f6InitOrUpdateCore  444 bytes / 111 instructions
 * contract : (void *moby, void *pvars, int actorUid) -> void
 * confidence: high
 * matchable: unknown
 * risks    : animation-mode byte roles remain unnamed
 *
 * State zero seeds three mode bytes to 3, two small scalars, progress, target state, and a
 * ground probe one unit above the moby before entering state 1. Release is queued when
 * `(damageResult==4 || progress<=0)` and either the local latch is true or progress is strictly
 * negative. Thus zero progress still requires the latch; negative progress does not.
 */
void effect19f6InitOrUpdateCore_Metropolis(
    void *mobyPtr, void *pvarsPtr, int actorUid)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *pvars = (unsigned char *)pvarsPtr;
    int pulseResult;
    float progress;

    if (moby[MOBY_STATE] == 0) {
        Vec4 probe = *(Vec4 *)(moby + MOBY_POSITION);
        int teamSlot = *(int *)(pvars + PV_TEAM_CONTROL_SLOT);
        family2ObjectRegisterActiveActorTarget_Metropolis(
            actorUid, *(int *)(g_matchTeamControlTable + teamSlot * 4 + 0x88));
        pvars[PV_TARGET_BYTE_128] = 0xFF;
        *(float *)(pvars + PV_NEAR_SCALAR_B) = 0.000500000024f;
        *(unsigned short *)(pvars + PV_FLAGS_118) &= 0xFFFC;
        pvars[PV_ANIM_MODE_C] = 3;
        *(float *)(pvars + PV_NEAR_SCALAR_A) = 0.0000999999975f;
        *(float *)(pvars + PV_PROGRESS_FLOAT) = *(float *)(pvars + PV_SETUP_PROGRESS_MAX);
        pvars[PV_RELEASE_STATE] = 1;
        pvars[PV_ANIM_MODE_A] = 3;
        pvars[PV_ANIM_MODE_B] = 3;
        *(void **)(pvars + PV_ACTIVE_TARGET_OBJECT) = 0;
        probe.z += 1.0f;
        *(float *)(moby + MOBY_POSITION + 8) =
            collSampleRaisedPointLineHit_Metropolis((const float *)&probe, 0, 0, 0.5f);
        mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
    }

    pulseResult = family2ActorUpdateDamagePulseState_Metropolis(
        moby, pvars + PV_COLOR_PULSE, 0);
    progress = *(float *)(pvars + PV_PROGRESS_FLOAT);
    if ((pulseResult == 4 || progress <= 0.0f) &&
        (family2MobyGetLocalStateLatch_Metropolis(moby) || progress < 0.0f))
        family2ObjectQueueReleasePacket_Metropolis(actorUid);

    effect19f6ProcessActorEvents_Metropolis(actorUid, moby);
    if (moby[MOBY_DRAWN] != 0 &&
        vecDistanceSquared_Metropolis((const float *)&g_vaGameCamera,
                                      (const float *)(moby + MOBY_POSITION)) < 256.0f) {
        mobyRefreshEffectFacingVector_Metropolis(moby);
        moby[MOBY_SHADOW_INDEX] = 15;
    }
}

/* effect19f6Update  456 bytes / 114 instructions
 * contract : (void *moby) -> void
 * confidence: high
 * matchable: unknown
 * risks    : moby `+0x60` bit-1 meaning remains unnamed
 *
 * Release state 2 performs object release before queuing the actor UID, then enters moby state
 * `0x25`. State 2 blends animation 2 only on entry but checks moby byte `+0x60` bit 1 every frame.
 * State 1 changes animation only on entry. State 3 optionally blends animation 3, then always
 * runs motion/damage and returns to state 1 when result bit 1 is set.
 */
void effect19f6Update_Metropolis(void *mobyPtr)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *pvars = *(unsigned char **)(moby + MOBY_PVAR);
    unsigned char *guber = *(unsigned char **)(moby + MOBY_GUBER);
    int actorUid = *(int *)(guber + GUBER_UID);
    int teamSlot = *(int *)(pvars + PV_TEAM_CONTROL_SLOT);
    *(unsigned int *)(guber + GUBER_TARGET_MOBY) =
        *(unsigned int *)(g_matchTeamControlTable + teamSlot * 4 + 0x88);

    effect19f6InitOrUpdateCore_Metropolis(moby, pvars, actorUid);
    if (pvars[PV_RELEASE_STATE] == 2) {
        unsigned short mode;
        family2ObjectReleaseForMobyAndQueuePacket_Metropolis(moby);
        family2ObjectQueueReleasePacket_Metropolis(actorUid);
        *(void **)(moby + MOBY_COLL_DATA) = 0;
        mode = *(unsigned short *)(moby + MOBY_MODE_BITS);
        mode = (unsigned short)(mode | 0x0041);
        mode = (unsigned short)(mode & 0xEFFF);
        *(unsigned short *)(moby + MOBY_MODE_BITS) = mode;
        soundStopHandlesForOwner_Metropolis(moby, 1);
        mobySetStateAndRememberPrevious_Metropolis(moby, 0x25, -1);
    }

    if (moby[MOBY_STATE] == 2) {
        if (mobyConsumeStateEntryLatch_Metropolis(moby) &&
            moby[MOBY_ANIM_SEQUENCE] != 2)
            mobyAnimBlendToSequence_Metropolis(moby, 2, 0, 10);
        if ((moby[MOBY_MOTION_FLAGS] & 2) != 0)
            mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
    } else if (moby[MOBY_STATE] == 1) {
        if (mobyConsumeStateEntryLatch_Metropolis(moby) &&
            moby[MOBY_ANIM_SEQUENCE] != 0)
            mobyAnimBlendToSequence_Metropolis(moby, 0, 0, 10);
    } else if (moby[MOBY_STATE] == 3) {
        if (mobyConsumeStateEntryLatch_Metropolis(moby) &&
            moby[MOBY_ANIM_SEQUENCE] != 3)
            mobyAnimBlendToSequence_Metropolis(moby, 3, 0, 10);
        if ((mobyUpdateEffectMotionAndDamagePulse_Metropolis(
                 moby, pvars + PV_COLOR_PULSE) & 2) != 0)
            mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
    }
}
