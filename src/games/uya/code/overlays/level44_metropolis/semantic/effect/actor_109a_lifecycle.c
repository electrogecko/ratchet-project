/* 109a actor creation, targeting, event processing and lifecycle helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int metropolisRecoveredDirectCall_003e1200(void *moby);                    /* 0x3e1200 */
extern unsigned long long func_0x00197588(int kind);                              /* 0x197588 */
extern void *family2ObjectAllocOutgoingPacket_Metropolis(void);                   /* 0x531000 */
extern int family2ObjectBuildPacketHeader_Metropolis(int kind, unsigned long long id,
                                                      int tag, int type, void *packet); /* 0x530fc8 */
extern int family2ObjectIsLocalOwner_Metropolis(void *event);                     /* 0x530fb0 */
extern void *family2ObjectCreateOrReuseMoby_Metropolis(int oClass, int eventUid,
                                                       int eventObject, int localOwner,
                                                       int eventSequence);         /* 0x531248 */
extern void memFill32_Metropolis(void *dst, int value, int bytes);                /* 0x451c90 */
extern void effectPulseChildrenForParent_Metropolis(void *moby, int oClass);      /* 0x3c9218 */
extern void attachedMoby10aePulseChildrenForParent_Metropolis(void *moby,
                                                               int oClass);       /* 0x408138 */
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(void *moby);             /* 0x46d628 */
extern void *family2ActorTargetResolveUidPosition_Metropolis(int uid, float *position,
                                                              int mode, int flag); /* 0x530438 */
extern int family2ActorTargetFindNearbyUid_Metropolis(float radius, float minHeight,
                                                       float maxHeight,
                                                       void *moby, int targetMode,
                                                       int a, int b);              /* 0x52fe80 */
extern void *vaGuberGetObjectByUID_Metropolis(int uid);                           /* 0x4e0e88 */
extern void family2ObjectQueueReleasePacket_Metropolis(int actorUid);             /* 0x531470 */
extern void family2ObjectReleaseForMobyAndQueuePacket_Metropolis(void *moby);      /* 0x5313b8 */
extern void *family2ObjectFreeQueuedPacket_Metropolis(void *packet, void **head);  /* 0x531110 */
extern int family2MobyGetLocalStateLatch_Metropolis(void *moby);                  /* 0x530cf0 */
extern void vaSoundPlayByOClassFunc_Metropolis(int sound, int a, void *moby,
                                               int oClass);                        /* 0x4b7958 */
extern void mobySetStateAndRememberPrevious_Metropolis(void *moby, int state,
                                                        int previous);             /* 0x475180 */
extern void soundStopHandlesForOwner_Metropolis(void *moby, int mode);            /* 0x4b74c8 */
extern float vecDistance_Metropolis(const float *a, const float *b);              /* 0x452068 */
extern float vecDistance3_Metropolis(const float *a, const float *b);             /* 0x4520a0 */
extern float vecDistanceSquared_Metropolis(const float *a, const float *b);       /* 0x4520d0 */
extern int vaCollLineFix_Metropolis(const float *from, const float *to, int flags,
                                    void *ignore, int mode);                       /* 0x441b10 */
extern void mobyRefreshEffectFacingVector_Metropolis(void *moby);                 /* 0x476ed8 */
extern void *vaMobyGetDamageFunc_Metropolis(void *moby, int mask, int mode);      /* 0x477090 */
extern void *vaGetDamager_Metropolis(void);                                       /* 0x4e0b50 */
extern void mobyApplyDamageAndMotionPulse_Metropolis(void *moby, void *pulse,
                                                      int a, int b, int c);         /* 0x47ff78 */
extern void mobyAttitudeSetControllerTuning_Metropolis(void *moby, float a, float b,
                                                        float c, float d);          /* 0x485868 */
extern void mobyAnimBlendToSequence_Metropolis(void *moby, int sequence,
                                                int a, int b);                     /* 0x474e40 */
extern void effectEmitImpactBurst_Metropolis(float loA, float hiA, float loB, float hiB,
                                              float loC, float hiC, float loD, float hiD,
                                              void *moby, int count, const void *anchor,
                                              int alpha, int e, int f, int g, int h,
                                              int i, int j);                       /* 0x47f8d0 */

/* The actor-event call at 0x3e1860 supplies four independent float arguments, then all eight
 * integer argument registers and eighteen stack words.  The generic names are intentional:
 * the callee is not reconstructed here, but the arity and every value are read from objdump. */
extern void sharedEffectBurstCreate_Metropolis(float f0, float f1, float f2, float f3,
                                                const float *position,
                                                int i01, int i02, int i03, int i04, int i05,
                                                int i06, int i07, int i08, int i09, int i10,
                                                int i11, int i12, int i13, int i14, int i15,
                                                int i16, int i17, int i18, int i19, int i20,
                                                int i21, int i22, int i23, int i24, int i25); /* 0x3d9760 */

extern unsigned char *vaBEGIN_MOBY_PTR_Metropolis; /* 0x2485dc -- moby-array base pointer */
extern int g_family2PacketTag;                     /* 0x1a5f78 */
extern int *g_vaMissionDefCount;                   /* 0x2412a0 -- pointer to count */
extern int g_effectPhaseClock;                     /* 0x2412ac */
extern unsigned char *g_matchTeamControlTable;     /* 0x34f4ec -- pointer */
extern float vaGAME_CAMERA_Metropolis[4];          /* 0x24a040 */
extern void *g_vaCollLineHitMoby;                  /* 0x25ba18 */
extern unsigned char g_effectDefaultAnchor[];      /* 0x242ab0 */

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

int effect109aInitRuntimeState_Metropolis(void *moby);
void effect109aProcessActorEvents_Metropolis(int actorUid, void *moby);
void effect109aPlayReleaseBurst_Metropolis(void *moby);

#define MOBY_POSITION       0x0010
#define MOBY_STATE          0x0020
#define MOBY_CLASS          0x0024
#define MOBY_SCALE          0x002C
#define MOBY_UPDATE_DIST    0x0030
#define MOBY_DRAWN          0x0031
#define MOBY_DRAW_DIST      0x0032
#define MOBY_MODE_BITS      0x0034
#define MOBY_ANIM_SEQ       0x0043
#define MOBY_PVAR           0x0068
#define MOBY_SHADOW_INDEX   0x006F
#define MOBY_GUBER          0x0090
#define MOBY_COLL_DATA      0x0098
#define MOBY_COLL_DAMAGE    0x00A8
#define MOBY_TRIGGERS       0x00BE
#define MOBY_STATE_TIMER16  0x0096

#define CLASS_COLLISION     0x0010
#define CLASS_GSCALE        0x0024
#define CLASS_MODE_BITS     0x0044

#define GUBER_UID           0x0000
#define GUBER_EVENT_HEAD    0x0038

#define EVENT_TYPE          0x0008
#define EVENT_TIME          0x0010
#define EVENT_UID           0x0014
#define EVENT_NEXT          0x0084

#define PV_HEALTH_PTR       0x0000
#define PV_TARGET_POS_PTR   0x000C
#define PV_COLOR_PULSE_PTR  0x0010
#define PV_OWNER_PTR        0x001C
#define PV_MOTION_SCALAR    0x0070
#define PV_HEIGHT_OFFSET    0x0078
#define PV_MOTION_FLAGS     0x00A8
#define PV_COLOR_PULSE      0x0160
#define PV_LIFECYCLE_MODE   0x003E
#define PV_TARGET_POS       0x0220
#define PV_TARGET_LATCH     0x0234
#define PV_RESOLVED_TARGET  0x0230
#define PV_FIELD_240        0x0240
#define PV_TARGET_RADIUS    0x0244
#define PV_DEFAULT_TIMER    0x0248
#define PV_DEFAULT_RADIUS   0x024C
#define PV_DIRECT_VECTOR    0x0260
#define PV_TARGET_VECTOR    0x0270
#define PV_DIRECT_COPY      0x0280
#define PV_ACTOR_TARGET_MODE 0x02AC
#define PV_DEFERRED_UID     0x02B0
#define PV_ACTIVE_UID       0x02B4
#define PV_TARGET_TABLE     0x02B8
#define PV_SPAWN_POSITION   0x02C0

/* effect109aQueueCreateFromPosition  244 bytes / 61 instructions
 * contract : (const Vec4 *position, int teamSlot, int linkedMobyIndex, int targetMode) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the meaning of the token returned by `func_0x00197588(2)` is unresolved; its
 *            return register and the caller's store prove the value flow, not the name
 *
 * ## GHIDRA DROPPED A RETURN VALUE THAT THE ONLY CALLER STORES
 *
 * The export types this function `void`.  The assembly deliberately maintains `$2` on all
 * three exits: an existing table match is returned directly; allocation failure returns `-2`;
 * and a newly queued record returns the token from `func_0x00197588(2)`.  The only caller at
 * `0x3ceb94` stores `$2` into its pvar `+0x1ac`, proving this is not incidental residue.
 *
 * ## THE FIFTH HEADER ARGUMENT IS THE PACKET POINTER
 *
 * Immediately before `jal 0x530fc8`, `$4..$8` are `(0, token, tag+500, 0x109a, packet)`.
 * Ghidra prints only the first four.  The returned header size is used as the payload offset,
 * then the total packet length is back-patched to `headerSize + 0x1c`.
 *
 * The position is loaded with `lq` before the initial table lookup and saved to the stack, so
 * it is a snapshot even if either call mutates the source.  The payload stores its linked index
 * at `+0x18` before storing the saved W component at `+0x0c`; keep that odd store order when
 * attempting a byte match.
 */
int effect109aQueueCreateFromPosition_Metropolis(const Vec4 *position, int teamSlot,
                                                  int linkedMobyIndex, int targetMode)
{
    Vec4 savedPosition = *position;
    int result;
    void *packet;
    unsigned long long token;
    int headerSize;
    unsigned char *payload;

    result = metropolisRecoveredDirectCall_003e1200(
        vaBEGIN_MOBY_PTR_Metropolis + linkedMobyIndex * 0x100);
    if (result != -1) {
        return result;
    }

    packet = family2ObjectAllocOutgoingPacket_Metropolis();
    if (packet == 0) {
        return -2;
    }

    token = func_0x00197588(2);
    headerSize = family2ObjectBuildPacketHeader_Metropolis(
        0, token, g_family2PacketTag + 500, 0x109A, packet);
    payload = (unsigned char *)packet + headerSize;
    *(float *)(payload + 0x00) = savedPosition.x;
    *(float *)(payload + 0x04) = savedPosition.y;
    *(float *)(payload + 0x08) = savedPosition.z;
    *(int *)(payload + 0x18) = linkedMobyIndex;
    *(float *)(payload + 0x0C) = savedPosition.w;
    *(int *)(payload + 0x10) = teamSlot;
    *(int *)(payload + 0x14) = targetMode;
    *(int *)packet = headerSize + 0x1C;
    return (int)token;
}

/* effect109aCreateFromEvent  456 bytes / 114 instructions
 * contract : (void *unused0, void *unused1, void *eventRecord) -> Moby *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : pvar field names follow their consumers in this same family; the external table
 *            at 0x34f4ec is structurally known but its game-level name remains provisional
 *
 * ## THREE MORE ARGUMENTS THAT GHIDRA HIDES
 *
 * `family2ObjectCreateOrReuseMoby` receives `$8 = eventRecord+0x30`, not four arguments.
 * Both child-pulse calls receive `$5 = 0x109a`; the export shows only the moby.  These are the
 * same integer-register truncation failure already seen in batches 114-115.
 *
 * ## THE COLLISION POINTER STORE IS THE CLEAR CALL'S DELAY SLOT
 *
 * `sw $2,152($16)` installs `pClass->collision` immediately before `memFill32(pVar,0,0x2e0)`.
 * It therefore precedes the clear even though Ghidra's expression sequencing obscures why.
 *
 * Trigger bits 0x08 and 0x10 form a three-way encoding: target mode 0 sets 0x10/clears 0x08;
 * mode 1 sets 0x08/clears 0x10; every other mode clears both.  The mission-count byte at moby
 * `+0x62` is written from an annulled `beqzl` delay slot only when `**0x2412a0 >= 2`.
 */
void *effect109aCreateFromEvent_Metropolis(void *unused0, void *unused1, void *eventRecord)
{
    unsigned char *event = (unsigned char *)eventRecord;
    unsigned char *moby;
    unsigned char *pvars;
    unsigned char *pclass;
    unsigned short mode;
    unsigned char triggers;
    int targetTableIndex;
    int targetMode;

    (void)unused0;
    (void)unused1;
    moby = (unsigned char *)family2ObjectCreateOrReuseMoby_Metropolis(
        0x109A, *(int *)(event + 0x0C), *(int *)(event + 0x04),
        family2ObjectIsLocalOwner_Metropolis(eventRecord), *(int *)(event + 0x30));
    if (moby == 0) {
        return 0;
    }

    pclass = *(unsigned char **)(moby + MOBY_CLASS);
    mode = *(unsigned short *)(moby + MOBY_MODE_BITS);
    mode = (unsigned short)((mode | 0x0020) & 0xFFBE);
    *(unsigned short *)(moby + MOBY_MODE_BITS) = mode;
    mode = (unsigned short)(mode | (*(unsigned short *)(pclass + CLASS_MODE_BITS) & 0x1000));
    *(unsigned short *)(moby + MOBY_MODE_BITS) = mode;
    *(void **)(moby + MOBY_COLL_DATA) = *(void **)(pclass + CLASS_COLLISION); /* jal delay slot */
    pvars = *(unsigned char **)(moby + MOBY_PVAR);
    memFill32_Metropolis(pvars, 0, 0x2E0);

    moby[MOBY_UPDATE_DIST] = 0x7F;
    *(unsigned short *)(moby + MOBY_DRAW_DIST) = 0x7F;
    *(Vec4 *)(moby + MOBY_POSITION) = *(Vec4 *)(event + 0x18);

    targetTableIndex = *(int *)(event + 0x28);
    targetMode = *(int *)(event + 0x2C);
    *(int *)(pvars + PV_TARGET_TABLE) = targetTableIndex;
    *(int *)(pvars + PV_ACTOR_TARGET_MODE) = targetMode;
    *(void **)(pvars + PV_OWNER_PTR) = pvars + PV_MOTION_SCALAR;
    *(void **)(pvars + PV_TARGET_POS_PTR) = pvars + PV_TARGET_POS;
    *(void **)(pvars + PV_HEALTH_PTR) = pvars + 0x30;
    *(void **)(pvars + PV_COLOR_PULSE_PTR) = pvars + PV_COLOR_PULSE;
    *(float *)(pvars + PV_TARGET_RADIUS) = 35.0f;
    *(float *)(pvars + PV_DEFAULT_RADIUS) = 32.0f;
    *(int *)(pvars + PV_MOTION_FLAGS) |= 0x100;
    pvars[PV_LIFECYCLE_MODE] = 1;
    *(int *)(pvars + PV_FIELD_240) = -1;
    *(int *)(pvars + PV_DEFAULT_TIMER) = -1;

    if (targetTableIndex != -1) {
        *(int *)(pvars + PV_ACTOR_TARGET_MODE) =
            *(int *)(g_matchTeamControlTable + targetTableIndex * 4 + 0x88);
    }
    if (*g_vaMissionDefCount >= 2) {
        moby[0x62] = 1;
    }

    triggers = moby[MOBY_TRIGGERS];
    targetMode = *(int *)(pvars + PV_ACTOR_TARGET_MODE);
    if (targetMode == 0) {
        triggers = (unsigned char)((triggers | 0x10) & 0xF7);
    } else if (targetMode == 1) {
        triggers = (unsigned char)((triggers | 0x08) & 0xEF);
    } else {
        triggers &= 0xE7;
    }
    moby[MOBY_TRIGGERS] = triggers;

    effectPulseChildrenForParent_Metropolis(moby, 0x109A);
    attachedMoby10aePulseChildrenForParent_Metropolis(moby, 0x109A);
    mobyRefreshTransformBoundsAndGrid_Metropolis(moby);
    return moby;
}

/* effect109aDeferredTargetSearch  432 bytes / 108 instructions
 * contract : (Moby *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the nested 0x107e rejection chain is structurally exact, but the intervening
 *            guber/object fields remain unnamed
 *
 * ## THE FRAME CLOCK AND THE MOBY ADDRESS PARTITION THE WORK
 *
 * The function returns unless `(g_effectPhaseClock & 8) == ((moby >> 8) & 8)`.  Because mobies
 * are 0x100-byte records, this is bit 3 of the moby index: half the array is eligible during one
 * phase and the other half during the opposite phase.
 *
 * ## A VALID CACHED TARGET EXPIRES AFTER THE COMBINED 16-BIT STATE AGE PASSES 300
 *
 * The range check can accept `deferredUid`, but state 1 then reads `lhu 150(moby)` -- the pair
 * of bytes conventionally shown as `stateTimer` and `unk_97` -- and clears acceptance at 301.
 * This is an unsigned halfword comparison, not an eight-bit timer test.
 *
 * A candidate whose resolved guber chain ends at oClass `0x107e` is rejected.  A changed UID
 * queues a five-argument header call; `$8` is the outgoing packet, omitted by Ghidra.
 */
void effect109aDeferredTargetSearch_Metropolis(void *mobyPtr)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *pvars;
    unsigned char *guber;
    float position[4];
    int uid;
    int accepted = 0;
    void *candidateGuber;
    void *packet;
    int header;

    if (moby == 0) {
        return;
    }
    if ((g_effectPhaseClock & 8) != (((unsigned int)moby >> 8) & 8)) {
        return;
    }

    guber = *(unsigned char **)(moby + MOBY_GUBER);
    pvars = *(unsigned char **)(moby + MOBY_PVAR);
    uid = -1;
    if (*(int *)(pvars + PV_DEFERRED_UID) != -1) {
        if (family2ActorTargetResolveUidPosition_Metropolis(
                *(int *)(pvars + PV_DEFERRED_UID), position, -1, 0) != 0) {
            accepted = vecDistance3_Metropolis((float *)(moby + MOBY_POSITION), position)
                       < *(float *)(pvars + PV_TARGET_RADIUS) * 3.5f;
            if (accepted) {
                uid = *(int *)(pvars + PV_DEFERRED_UID);
            }
            if (moby[MOBY_STATE] == 1
                && *(unsigned short *)(moby + MOBY_STATE_TIMER16) >= 301) {
                accepted = 0;
            }
        }
    }

    if (!accepted) {
        uid = family2ActorTargetFindNearbyUid_Metropolis(
            *(float *)(pvars + PV_TARGET_RADIUS) * 3.0f, -1.0f, 3.0f, moby,
            *(int *)(pvars + PV_ACTOR_TARGET_MODE), 0, 0);
    }
    if (uid == -1) {
        return;
    }

    candidateGuber = vaGuberGetObjectByUID_Metropolis(uid);
    if (candidateGuber != 0
        && (((unsigned char *)candidateGuber)[3] & 0x0F) == 0
        && *(void **)((unsigned char *)candidateGuber + 0x2528) != 0
        && *(short *)(*(unsigned char **)(
                *(unsigned char **)((unsigned char *)candidateGuber + 0x2528) + 0x2D0) + 0xAA)
               == 0x107E) {
        uid = -1;
    }
    if (uid == -1 || *(int *)(pvars + PV_DEFERRED_UID) == uid) {
        return;
    }

    packet = family2ObjectAllocOutgoingPacket_Metropolis();
    if (packet != 0) {
        header = family2ObjectBuildPacketHeader_Metropolis(
            1, *(int *)(guber + GUBER_UID), g_family2PacketTag + 500, uid, packet);
        *(int *)(pvars + PV_DEFERRED_UID) = uid;
        *(int *)packet = header;
    }
}

/* effect109aProcessActorEvents  716 bytes / 179 instructions
 * contract : (int actorUid, Moby *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the 30-argument burst's semantic parameter names are unknown; all register and
 *            stack values are exact, and generic names avoid inventing a false API
 *
 * ## THE TYPE-2 EVENT THAT RELEASES THE ACTOR IS NEVER FREED HERE
 *
 * Ordinary and type-1 events reach `family2ObjectFreeQueuedPacket`.  Type 2 jumps from
 * `0x3e1868` straight to the common release block at `0x3e1870`, bypassing that free call.
 * Reproduce the control flow; whether object release later owns the queue is unresolved.
 *
 * ## THE WIDEST CALL FOUND SO FAR HAS THIRTY ARGUMENTS
 *
 * When the local-state latch is clear, `sharedEffectBurstCreate` receives `$f12..$f15` =
 * `(0.8, 3.0, 2.0, 2.0)`, `$4..$11` = `(position,0,10,4,5,5,10,0)`, and eighteen words at
 * `0($29)` through `136($29)`.  Ghidra renders seven arguments.  This extends the catalogue
 * beyond the eighteen-argument `effectEmitImpactBurst` call from batch 114.
 *
 * Events timestamped later than `g_family2PacketTag` are skipped without unlinking.  Active
 * targets set the range latch only when they are within `radius+5` of the actor and the actor
 * remains within `radius*3` of its spawn position; the first comparison is inclusive and the
 * second strict.
 */
void effect109aProcessActorEvents_Metropolis(int actorUid, void *mobyPtr)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *pvars = *(unsigned char **)(moby + MOBY_PVAR);
    unsigned char *guber = *(unsigned char **)(moby + MOBY_GUBER);
    unsigned char *event;
    float resolvedPosition[4];
    void *resolved;
    float distance;
    unsigned short mode;

    if (pvars[PV_LIFECYCLE_MODE] == 2) {
        family2ObjectQueueReleasePacket_Metropolis(actorUid);
        goto release_actor;
    }

    event = *(unsigned char **)(guber + GUBER_EVENT_HEAD);
    while (event != 0) {
        if (g_family2PacketTag < *(int *)(event + EVENT_TIME)) {
            event = *(unsigned char **)(event + EVENT_NEXT);
            continue;
        }

        if (*(int *)(event + EVENT_TYPE) == 1) {
            resolved = family2ActorTargetResolveUidPosition_Metropolis(
                *(int *)(event + EVENT_UID), resolvedPosition, -1, 0);
            if (resolved != 0) {
                vaSoundPlayByOClassFunc_Metropolis(3, 0, moby, 0x109A);
                *(void **)(pvars + PV_RESOLVED_TARGET) = resolved;
                *(int *)(pvars + PV_ACTIVE_UID) = *(int *)(event + EVENT_UID);
            }
        } else if (*(int *)(event + EVENT_TYPE) == 2) {
            if (!family2MobyGetLocalStateLatch_Metropolis(moby)) {
                sharedEffectBurstCreate_Metropolis(
                    0.8f, 3.0f, 2.0f, 2.0f, (float *)(moby + MOBY_POSITION),
                    0, 10, 4, 5, 5, 10, 0,
                    0, 1, 0, 0, 1, 0, 1, 0,
                    0x00388EF7, 0x000063F7, 0x00407FFF, 0x000020FF,
                    0x00008FFF, 0x003064FF, 0x7F60A0FF, 0x280000FF,
                    0x003064FF, 0);
            }
            effect109aPlayReleaseBurst_Metropolis(moby);
            goto release_actor; /* deliberately bypasses queued-packet free */
        }

        event = (unsigned char *)family2ObjectFreeQueuedPacket_Metropolis(
            event, (void **)(guber + GUBER_EVENT_HEAD));
    }

    if (*(int *)(pvars + PV_ACTIVE_UID) != 0) {
        *(short *)(pvars + PV_TARGET_LATCH) = 0;
        resolved = family2ActorTargetResolveUidPosition_Metropolis(
            *(int *)(pvars + PV_ACTIVE_UID), (float *)(pvars + PV_TARGET_POS),
            *(int *)(pvars + PV_ACTOR_TARGET_MODE), 0);
        *(void **)(pvars + PV_RESOLVED_TARGET) = resolved;
        if (resolved != 0) {
            distance = vecDistance3_Metropolis((float *)(moby + MOBY_POSITION),
                                                (float *)(pvars + PV_TARGET_POS));
            if (distance <= *(float *)(pvars + PV_TARGET_RADIUS) + 5.0f
                && vecDistance3_Metropolis((float *)(moby + MOBY_POSITION),
                                           (float *)(pvars + PV_SPAWN_POSITION))
                       < *(float *)(pvars + PV_TARGET_RADIUS) * 3.0f) {
                *(short *)(pvars + PV_TARGET_LATCH) = 1;
            }
        }
    }
    return;

release_actor:
    family2ObjectReleaseForMobyAndQueuePacket_Metropolis(moby);
    mobySetStateAndRememberPrevious_Metropolis(moby, 0x25, -1);
    *(void **)(moby + MOBY_COLL_DATA) = 0;
    mode = *(unsigned short *)(moby + MOBY_MODE_BITS);
    mode = (unsigned short)((mode | 0x0041) & 0xEFFF);
    *(unsigned short *)(moby + MOBY_MODE_BITS) = mode;
    soundStopHandlesForOwner_Metropolis(moby, 1);
}

/* effect109aUpdateCore  296 bytes / 74 instructions
 * contract : (int actorUid, Moby *moby) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the damager's virtual method is identified only by its vtable offset (+0x1c)
 *
 * ## THE INITIALISER FAILURE ARM EXISTS EVEN THOUGH THIS INITIALISER ALWAYS RETURNS ZERO
 *
 * State zero calls `effect109aInitRuntimeState`; a nonzero return would make this function
 * return 1.  The current callee explicitly zeros `$2` at `0x3e286c`, so that arm is dead in
 * this overlay, but removing it would erase real caller structure.  On success the current
 * position is copied to pvar `+0x2c0` with one `lq`/`sq` pair.
 *
 * The near-camera threshold is squared distance `< 256`, hence a 16-unit radius.  A damager
 * whose virtual `+0x1c` method accepts `actorTargetMode` suppresses the normal pulse and sets
 * `collDamage` to 0xff.  Otherwise `mobyApplyDamageAndMotionPulse` receives a fifth zero in
 * `$8`, another argument omitted by Ghidra.
 */
int effect109aUpdateCore_Metropolis(int actorUid, void *mobyPtr)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *pvars = *(unsigned char **)(moby + MOBY_PVAR);
    void *damage;
    void *damager;
    unsigned char *vtable;
    int (*acceptsTargetMode)(void *, int);
    int applyPulse = 1;

    if (moby[MOBY_STATE] == 0) {
        if (effect109aInitRuntimeState_Metropolis(moby) != 0) {
            return 1;
        }
        *(Vec4 *)(pvars + PV_SPAWN_POSITION) = *(Vec4 *)(moby + MOBY_POSITION);
    }

    if (moby[MOBY_DRAWN] != 0
        && vecDistanceSquared_Metropolis(vaGAME_CAMERA_Metropolis,
                                         (float *)(moby + MOBY_POSITION)) < 256.0f) {
        mobyRefreshEffectFacingVector_Metropolis(moby);
        moby[MOBY_SHADOW_INDEX] = 0x0F;
    }

    damage = vaMobyGetDamageFunc_Metropolis(moby, 0x10000, 1);
    if (damage != 0 && *(void **)((unsigned char *)damage + 0x20) != 0
        && (damager = vaGetDamager_Metropolis()) != 0) {
        vtable = *(unsigned char **)((unsigned char *)damager + 0x14);
        acceptsTargetMode = *(int (**)(void *, int))(vtable + 0x1C);
        if (acceptsTargetMode(damager, *(int *)(pvars + PV_ACTOR_TARGET_MODE)) != 0) {
            applyPulse = 0;
            moby[MOBY_COLL_DAMAGE] = 0xFF;
        }
    }
    if (applyPulse) {
        mobyApplyDamageAndMotionPulse_Metropolis(moby, pvars + PV_COLOR_PULSE, 0, 0, 0);
    }
    effect109aProcessActorEvents_Metropolis(actorUid, moby);
    return 0;
}

/* effect109aInitRuntimeState  412 bytes / 103 instructions
 * contract : (Moby *moby) -> int (always 0)
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : most tuning-field meanings remain unnamed; exact offsets and literal bits are read
 *            directly from assembly
 *
 * ## GHIDRA LOST HALF OF A FOUR-FLOAT TUNING CALL
 *
 * The export shows two integer-looking bit patterns.  Assembly sets `$f12..$f15` to
 * `0x3c4ccccd`, `0x3ea22223`, `0x3be4c389`, and `0x3e567751` before the call.  All four are
 * independent float arguments: approximately 0.0125, 0.3166667, 0.0069813174, 0.20943953.
 *
 * ## THE CLASS SCALE IS LOADED THREE SEPARATE TIMES
 *
 * The code computes pvar `+0x2d4 = gScale/60`, stores raw gScale at `+0x2d8`, then reloads it
 * again for `moby->scale = gScale/60`.  A byte match must not hoist one shared load.
 *
 * Literal `0.5` is materialised once and reused for pvars `+0x78`, `+0x190`, `+0x194`, and
 * `+0x74`; the other unusual literals below retain comments with their exact IEEE words.
 */
int effect109aInitRuntimeState_Metropolis(void *mobyPtr)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *pvars = *(unsigned char **)(moby + MOBY_PVAR);
    unsigned char *pclass;

    *(float *)(pvars + 0x7C) = 1.0f;
    pvars[0x1A8] = 3;
    pvars[0x170] = 4;
    *(float *)(pvars + 0x19C) = 0.15f;          /* 0x3e19999a */
    pvars[0x1D7] = 1;
    *(float *)(pvars + 0x70) = 0.7f;            /* 0x3f333333 */
    *(float *)(pvars + 0x78) = 0.5f;
    *(float *)(pvars + 0x80) = 1.4835298f;      /* 0x3fbde44e */
    *(float *)(pvars + 0xA0) = 0.34906584f;     /* 0x3eb2b8c2 */
    *(float *)(pvars + 0x9C) = 0.008277778f;    /* 0x3c079f84 */
    *(int *)(pvars + 0xAC) = -1;
    *(float *)(pvars + 0x190) = 0.5f;
    *(float *)(pvars + 0x194) = 0.5f;
    *(int *)(pvars + 0x1DC) = -1;
    *(float *)(pvars + 0x74) = 0.5f;

    mobyAttitudeSetControllerTuning_Metropolis(
        moby, 0.0125f, 0.3166667f, 0.0069813174f, 0.20943953f);
    if (*(short *)(pvars + 0x34) == 0) {
        *(float *)(pvars + 0x30) = 1.0f;
        *(short *)(pvars + 0x34) = 1;
    }
    *(float *)(pvars + 0x40) = 0.2f;
    moby[MOBY_UPDATE_DIST] = 0xFF;
    *(unsigned short *)(moby + MOBY_DRAW_DIST) = 0xFF;
    mobySetStateAndRememberPrevious_Metropolis(moby, 5, 4);

    pclass = *(unsigned char **)(moby + MOBY_CLASS);
    *(float *)(pvars + 0x2D4) = *(float *)(pclass + CLASS_GSCALE) / 60.0f;
    pclass = *(unsigned char **)(moby + MOBY_CLASS); /* distinct retail load */
    *(float *)(pvars + 0x2D8) = *(float *)(pclass + CLASS_GSCALE);
    pclass = *(unsigned char **)(moby + MOBY_CLASS); /* distinct retail load */
    *(float *)(moby + MOBY_SCALE) = *(float *)(pclass + CLASS_GSCALE) / 60.0f;

    if (moby[MOBY_ANIM_SEQ] != 0) {
        mobyAnimBlendToSequence_Metropolis(moby, 0, 0, 0);
    }
    return 0;
}

/* effect109aPlayReleaseBurst  156 bytes / 39 instructions
 * contract : (Moby *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the float pairs are named as ranges by analogy with the already reconstructed
 *            109d call; their register values and order are exact
 *
 * ## THIS IS ANOTHER FULL EIGHTEEN-ARGUMENT IMPACT BURST
 *
 * Ghidra prints six arguments and turns `3.0`/`4.0` into integer bit patterns.  The assembly
 * supplies eight floats `(3,7,4,7,-1,-1,1,1)`, eight integer registers
 * `(moby,0x3f,0x242ab0,0xff,180,0,0,35)`, and stack words `(0,3)`.  It differs from the 109d
 * release only in the first four floats; preserve both copies rather than parameterising them.
 */
void effect109aPlayReleaseBurst_Metropolis(void *moby)
{
    vaSoundPlayByOClassFunc_Metropolis(4, 0, moby, 0x109A);
    effectEmitImpactBurst_Metropolis(
        3.0f, 7.0f, 4.0f, 7.0f, -1.0f, -1.0f, 1.0f, 1.0f,
        moby, 0x3F, g_effectDefaultAnchor, 0xFF, 180, 0, 0, 35, 0, 3);
}

/* effect109aRefreshDirectMovementTarget  212 bytes / 53 instructions
 * contract : (Moby *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `g_vaCollLineHitMoby` is named from its use here and the collision subsystem,
 *            but no linker symbol currently pins that friendly name
 *
 * ## AN OBSTRUCTION IS ACCEPTABLE ONLY WHEN IT IS THE RESOLVED TARGET
 *
 * Both endpoints have pvar `+0x78` added to Z.  A target less than 30 units away is accepted
 * immediately when `vaCollLineFix(..., 0x10, moby, 0)` reports no obstruction.  Otherwise the
 * function accepts only when global `0x25ba18` is non-null and equals pvar `+0x230`, the current
 * resolved target object.
 *
 * The fifth line-fix argument is `$8 = 0`, omitted by Ghidra.  The target quad at pvar `+0x270`
 * is loaded in two distinct arms: an annulled `beqzl` delay slot for the clear-line path and a
 * normal load for the target-obstruction path.  Both stores then copy it to `+0x280` and
 * `+0x260`; keep the duplicated loads for byte matching.
 */
void effect109aRefreshDirectMovementTarget_Metropolis(void *mobyPtr)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *pvars = *(unsigned char **)(moby + MOBY_PVAR);
    Vec4 from = *(Vec4 *)(moby + MOBY_POSITION);
    Vec4 to = *(Vec4 *)(pvars + PV_TARGET_VECTOR);
    Vec4 accepted;

    from.z += *(float *)(pvars + PV_HEIGHT_OFFSET);
    to.z += *(float *)(pvars + PV_HEIGHT_OFFSET);
    if (vecDistance_Metropolis((float *)&from, (float *)&to) < 30.0f
        && vaCollLineFix_Metropolis((float *)&from, (float *)&to, 0x10, moby, 0) == 0) {
        accepted = *(Vec4 *)(pvars + PV_TARGET_VECTOR); /* annulled delay-slot load */
    } else {
        if (g_vaCollLineHitMoby == 0
            || g_vaCollLineHitMoby != *(void **)(pvars + PV_RESOLVED_TARGET)) {
            return;
        }
        accepted = *(Vec4 *)(pvars + PV_TARGET_VECTOR); /* separate retail load */
    }
    *(Vec4 *)(pvars + PV_DIRECT_COPY) = accepted;
    *(Vec4 *)(pvars + PV_DIRECT_VECTOR) = accepted;
}
