/* shelf-compile-profile: opt_stack */
/* Subsystem: weapons | Shelf: miniRocketTubeShotDrawCallback */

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