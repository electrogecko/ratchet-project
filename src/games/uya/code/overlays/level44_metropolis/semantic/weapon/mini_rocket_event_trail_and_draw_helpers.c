/* Mini-rocket tube event patching/reconstruction, trail emission, and draw leaf
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct MiniRocketVec4 {
    float x, y, z, w;
} MiniRocketVec4;

typedef Moby *(*MiniRocketGuberGetMobyCallback)(void *guber);

extern unsigned char g_miniRocketBaseWeaponConfig_Metropolis[];       /* 0x3ba290 */
extern unsigned char g_weaponConfigTable_Metropolis[];               /* 0x3ba090 */
extern signed char g_miniRocketUpgradeConfigIndex_Metropolis;        /* 0x3ba2b1 */
extern unsigned char *vaPlayerStructArray_Metropolis[8];              /* 0x2494a0 */
extern void *vaCollMobyList_Metropolis[];                             /* 0x25fa80 */
extern unsigned char g_miniRocketAnimatedDrawDescriptors_Metropolis[]; /* 0x386b20 */

extern void mobyResolveOwningPlayerAndHandle_Metropolis(
    Moby *moby, void **outPlayer);
extern int vaGuberGetUID_Metropolis(Moby *moby);
extern void *vaGuberGetObjectByUID_Metropolis(int uid);
extern void mobyGetJointWorldPosition_Metropolis(
    void *moby, int joint, float *out);
extern Moby *miniRocketTubeShotCreate_Metropolis(
    float packetScalarZ, float packetScalarX,
    Moby *launcher, const float *jointPosition, Moby *target,
    const float *packetVector, void *ownerPlayer, int packetScalarY);
extern int modeAllowsNetworkedGameplaySystems_Metropolis(void);
extern int vehicleWeaponNetEventCreateForPlayer_Metropolis(
    void *sourcePlayer, int eventType, void *spawnedMoby,
    void *targetObject, const MiniRocketVec4 *eventVector);
extern void vecScale_Metropolis(
    float scale, float *out, const float *in);
extern int metropolisRecoveredDirectCall_003f7930(void);
extern int playerHasWeaponUpgradeBit_Metropolis(void *player, int weaponId);
extern void mode8RestoreTeamMobyTargets_Metropolis(int team);
extern void mode8ClearTeamMobyTargets_Metropolis(void);
extern int vaCollMobysSphereFix_Metropolis(
    float radius, const float *center, int flags,
    void *ignoreMoby, int mode);
extern void effectEmitTowardMobyTargetList_Metropolis(
    void *source, const MiniRocketVec4 *origin,
    void *const *targets, int count, void *skipTarget,
    int word, unsigned char byteA, unsigned char byteB,
    int trailingWord, float payloadFloat,
    float speed, float verticalSpeed);
extern void miniRocketTubeShotBuildDrawAnchor_Metropolis(
    Moby *moby, float *out);
extern void renderDrawDefaultEffectTexQuad_Metropolis(
    const MiniRocketVec4 *position, unsigned int color, int mode);
extern void miniRocketTubeShotDrawAnimatedEffect_Metropolis(
    float phase, float scale, const MiniRocketVec4 *position,
    const void *descriptor, unsigned int color, int mode);

static Moby *miniRocketResolveEventTarget(int uid)
{
    unsigned char *guber;
    unsigned char *vtable;

    if (uid == -1)
        return 0;
    guber = (unsigned char *)vaGuberGetObjectByUID_Metropolis(uid);
    if (guber == 0)
        return 0;
    vtable = *(unsigned char **)(guber + 0x14);
    return (*(MiniRocketGuberGetMobyCallback *)(vtable + 0x10))(guber);
}

/* miniRocketTubePatchShotEventPayload_Metropolis  43 instructions
 * contract : for type-eight packets, lazily resolve pvar +0x50's owner player,
 *            copy player +0x3b0 XYZ to packet +0x18, and write target UID/-1
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : packet, pvar, resolved player, and optional player target are trusted
 *
 * ## FAILURE TO RESOLVE THE OWNER LEAVES THE PACKET UNCHANGED
 *
 * Resolution writes directly into pvar +0x50. Retail reloads both pvar and that
 * slot after the call before deciding whether to return.
 */
void miniRocketTubePatchShotEventPayload_Metropolis(
    Moby *moby, void *packetPointer)
{
    unsigned char *packet = (unsigned char *)packetPointer;
    unsigned char *pvars;
    unsigned char *player;
    Moby *target;

    if (packet[3] != 8)
        return;
    pvars = (unsigned char *)moby->pVar;
    player = *(unsigned char **)(pvars + 0x50);
    if (player == 0) {
        mobyResolveOwningPlayerAndHandle_Metropolis(
            moby, (void **)(pvars + 0x50));
        pvars = (unsigned char *)moby->pVar;
        player = *(unsigned char **)(pvars + 0x50);
        if (player == 0)
            return;
    }

    *(float *)(packet + 0x18) = *(float *)(player + 0x3B0);
    *(float *)(packet + 0x1C) = *(float *)(player + 0x3B4);
    *(float *)(packet + 0x20) = *(float *)(player + 0x3B8);
    target = *(Moby **)(player + 0x1078);
    *(int *)(packet + 0x08) =
        target != 0 ? vaGuberGetUID_Metropolis(target) : -1;
}

/* miniRocketTubeCreateShotFromEvent_Metropolis  77 instructions
 * contract : decode the event's UID and packed scalar/vector lanes, create a
 *            shot at launcher joint zero, optionally create network event four,
 *            then attach the successful shot and store its event id at pvar +0x54
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : event/pvar/vtable layouts are trusted; float-to-int conversion of
 *            event +0x34 follows retail trunc.w.s for finite in-range inputs
 *
 * ## UID -1 ALONE BYPASSES THE +0x34 INTEGER CONVERSION
 *
 * Any other UID converts +0x34 even when lookup fails. The shot creator receives
 * floats +0x38/+0x30 in f12/f13, the converted +0x34 in t1, the resolved target
 * in a2, and a zero-W copy of event +0x3c in a3.
 *
 * ## NETWORK EVENT CREATION RECEIVES A NULL EVENT-VECTOR LANE
 *
 * The raw objdump clears t0 at the call; Ghidra incorrectly forwarded the local
 * event vector there.
 */
void miniRocketTubeCreateShotFromEvent_Metropolis(
    Moby *launcher, const void *eventPointer)
{
    const unsigned char *event = (const unsigned char *)eventPointer;
    unsigned char *pvars = (unsigned char *)launcher->pVar;
    MiniRocketVec4 jointPosition;
    MiniRocketVec4 packetVector;
    Moby *target = 0;
    Moby *shot;
    int packetScalarY = -1;
    int netEventId = -1;
    int targetUid;
    float packetScalarX;
    float packetScalarYSource;
    float packetScalarZ;

    mobyGetJointWorldPosition_Metropolis(launcher, 0, &jointPosition.x);
    packetVector.x = *(const float *)(event + 0x3C);
    packetVector.y = *(const float *)(event + 0x40);
    packetVector.z = *(const float *)(event + 0x44);
    packetVector.w = 0.0f;
    packetScalarX = *(const float *)(event + 0x30);
    packetScalarYSource = *(const float *)(event + 0x34);
    packetScalarZ = *(const float *)(event + 0x38);
    targetUid = *(const int *)(event + 0x2C);

    if (targetUid != -1) {
        target = miniRocketResolveEventTarget(targetUid);
        packetScalarY = (int)packetScalarYSource;
    }
    shot = miniRocketTubeShotCreate_Metropolis(
        packetScalarZ, packetScalarX,
        launcher, &jointPosition.x, target, &packetVector.x,
        *(void **)(pvars + 0x40), packetScalarY);

    if (modeAllowsNetworkedGameplaySystems_Metropolis() != 0) {
        netEventId = vehicleWeaponNetEventCreateForPlayer_Metropolis(
            *(void **)(pvars + 0x40), 4, shot,
            *(void **)(pvars + 0x20), 0);
    }
    if (shot != 0) {
        shot->pParent = launcher;
        *(int *)((unsigned char *)shot->pVar + 0x54) = netEventId;
    }
}

/* miniRocketTubePatchLaunchEventPayload_Metropolis  57 instructions
 * contract : for type-eight packets, write negative launcher basis-row XYZ;
 *            target absence writes UID -1 only, while target presence also writes
 *            UID and pvar +0x44 / float(slot allocator) / pvar +0x28 at +0x0c
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : retail uses MMI por/lq/sq to assemble and copy the scalar qword;
 *            packet, pvar, target, and moby transform storage are trusted
 *
 * ## NULL TARGET LEAVES PACKET +0x0c..+0x14 UNTOUCHED
 */
void miniRocketTubePatchLaunchEventPayload_Metropolis(
    Moby *moby, void *packetPointer)
{
    unsigned char *packet = (unsigned char *)packetPointer;
    unsigned char *pvars;
    float direction[4];
    Moby *target;

    if (packet[3] != 8)
        return;
    pvars = (unsigned char *)moby->pVar;
    vecScale_Metropolis(-1.0f, direction,
        (const float *)((const unsigned char *)moby + 0xD0));
    *(float *)(packet + 0x18) = direction[0];
    *(float *)(packet + 0x1C) = direction[1];
    *(float *)(packet + 0x20) = direction[2];

    target = *(Moby **)(pvars + 0x20);
    if (target == 0) {
        *(int *)(packet + 0x08) = -1;
        return;
    }

    *(int *)(packet + 0x08) = vaGuberGetUID_Metropolis(target);
    *(float *)(packet + 0x0C) = *(float *)(pvars + 0x44);
    *(float *)(packet + 0x10) =
        (float)metropolisRecoveredDirectCall_003f7930();
    *(float *)(packet + 0x14) = *(float *)(pvars + 0x28);
}

/* miniRocketTubeShotEmitTrailParticles_Metropolis  83 instructions
 * contract : preserve a dead -3x vector calculation, choose base/upgraded weapon
 *            config, restore the owner's team target filter, sphere-query radius
 *            four around the shot, clear the filter, and emit toward the results
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : retail qword-copies shot position; owner/player indices, config,
 *            collision list capacity, and all extended emitter lanes are trusted
 *
 * ## THE SECOND INPUT IS SCALED BUT THE RESULT IS NEVER CONSUMED
 *
 * The third and fourth integer inputs remain live: the third is the skipped target,
 * and nonzero fourth input changes emitter word 0x01010001 to 0x01010000.
 */
void miniRocketTubeShotEmitTrailParticles_Metropolis(
    Moby *shot, const float *deadDirection,
    Moby *skipTarget, int variantFlag)
{
    unsigned char *pvars = (unsigned char *)shot->pVar;
    unsigned char *owner = *(unsigned char **)(pvars + 0x58);
    unsigned char *config;
    unsigned char *teamPlayer;
    MiniRocketVec4 origin;
    float deadScaled[4];
    int team = -1;
    int count;
    int emitterWord;

    vecScale_Metropolis(-3.0f, deadScaled, deadDirection);
    if (playerHasWeaponUpgradeBit_Metropolis(owner, 4) == 0) {
        config = g_miniRocketBaseWeaponConfig_Metropolis;
    } else {
        config = g_weaponConfigTable_Metropolis +
            (int)g_miniRocketUpgradeConfigIndex_Metropolis * 0x80;
    }

    teamPlayer = vaPlayerStructArray_Metropolis[
        *(int *)(owner + 0x2544)];
    if (teamPlayer != 0)
        team = *(int *)(teamPlayer + 0x2548);
    mode8RestoreTeamMobyTargets_Metropolis(team);
    count = vaCollMobysSphereFix_Metropolis(
        4.0f, shot->position, 0x10, shot, 0);
    mode8ClearTeamMobyTargets_Metropolis();

    origin.x = shot->position[0];
    origin.y = shot->position[1];
    origin.z = shot->position[2];
    origin.w = shot->position[3];
    emitterWord = variantFlag != 0 ? 0x01010000 : 0x01010001;
    effectEmitTowardMobyTargetList_Metropolis(
        shot, &origin, vaCollMobyList_Metropolis, count,
        skipTarget, emitterWord, 3, 1, -1,
        *(float *)(config + 0x34),
        (float)*(int *)(pvars + 0x54), 1.0f);
}

/* miniRocketTubeShotDrawCallback_Metropolis  37 instructions
 * contract : validate live shot/pvar, build the VU-owned draw anchor, draw the
 *            default 0x103080 quad, then animated descriptor pvar[0x2c]*0x40
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : draw-anchor helper is architecturally declined for VU/COP2; signed
 *            descriptor index is trusted and can address outside the table
 */
void miniRocketTubeShotDrawCallback_Metropolis(Moby *moby)
{
    unsigned char *pvars;
    MiniRocketVec4 anchor;
    int descriptorIndex;

    if (moby == 0 || (unsigned char)moby->state == 0xFEu ||
        (unsigned char)moby->state == 0xFDu) {
        return;
    }
    pvars = (unsigned char *)moby->pVar;
    if (pvars == 0)
        return;

    miniRocketTubeShotBuildDrawAnchor_Metropolis(moby, &anchor.x);
    renderDrawDefaultEffectTexQuad_Metropolis(&anchor, 0x00103080, 0);
    descriptorIndex = *(int *)(pvars + 0x2C);
    miniRocketTubeShotDrawAnimatedEffect_Metropolis(
        0.0f, 0.25f, &anchor,
        g_miniRocketAnimatedDrawDescriptors_Metropolis +
            descriptorIndex * 0x40,
        0x00103080, 4);
}
