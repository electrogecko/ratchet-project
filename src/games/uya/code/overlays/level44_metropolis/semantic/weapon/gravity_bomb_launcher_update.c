/* Gravity-bomb launcher acquisition, event consumption, and firing state.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

extern unsigned char vaPlayerObfuscateAddr_Metropolis[];
extern float D_247290;
extern float D_247294;
extern float D_247298;
extern float D_24729C;
extern unsigned char D_2472A0[20];
extern int D_249840[];
extern unsigned char vaWeaponsPvar_Metropolis[];
extern signed char D_3BA331;

extern void mobyGetJointWorldPosition_Metropolis(
    Moby *moby, int joint, float *out);
extern void mobyAnimBlendToSequenceEx_Metropolis(
    Moby *moby, int sequence, int startFrame, int blendFrames, int zero);
extern float *mobyGetPVarStateObject_Metropolis(Moby *moby);
extern int metropolisRecoveredDirectCall_0050b230(void *player);
extern Moby *metropolisRecoveredDirectCall_0047d938(
    float coneAngle, float halfConeAngle, float range, float zeroA,
    float zeroB, const float *origin, const void *aimState,
    void *scratch, int zeroC, int zeroD, int queryState, int zeroE,
    const unsigned char *filter, int enabled, int playerShort, int zeroF);
extern void playerBuildWeaponAimOriginAndDirection_Metropolis(
    float originScale, float directionScale, float frameScale,
    float fineScale, void *player, float *outDirection,
    const float *jointPosition, Moby *target, int zero);
extern int playerResolveRelativeLineTrace_Metropolis(
    float tolerance, void *player, const float *jointPosition,
    const float *direction, void *launcherPvars, float *outEnd,
    Moby *launcher, int enabled, int zeroA, int zeroB, int zeroC);
extern void mobyResolveOwningPlayerAndHandle_Metropolis(
    Moby *moby, void **outPlayer);
extern void playerResolvePendingWeaponSwitch_Metropolis(void *player);
extern int playerWeaponEventQueuePopReadyEvent_Metropolis(
    unsigned char *queue, int slot, int requireFlags, void *outCopy);
extern void *vaGuberGetObjectByUID_Metropolis(int uid);
extern void playerBeginWeaponSwitch_Metropolis(void *player, int weapon);
extern int playerSoundQueuePattern_Metropolis(
    const void *pattern, void *soundContext);
extern Moby *gravityBombShot1Create_Metropolis(
    Moby *parent, const float *position, const float *pvarVector,
    int field48, int field4C, int field50);
extern int vaSoundMobyPlayFunc_Metropolis(int sound, int flags, Moby *moby);
extern int playerHasWeaponUpgradeBit_Metropolis(void *player, int weapon);
extern void playerSoundSilencePatternGroup_Metropolis(
    int group, void *soundContext);
extern void vaRegisterDrawFunction_Metropolis(
    void (*callback)(Moby *), Moby *moby);
extern void gravityBombLauncherDrawTargetLine_Metropolis(Moby *moby);

#define GB_U8(base, offset) \
    (*(unsigned char *)((unsigned char *)(base) + (offset)))
#define GB_S16(base, offset) \
    (*(short *)((unsigned char *)(base) + (offset)))
#define GB_I32(base, offset) \
    (*(int *)((unsigned char *)(base) + (offset)))
#define GB_F32(base, offset) \
    (*(float *)((unsigned char *)(base) + (offset)))
#define GB_PTR(base, offset) \
    (*(void **)((unsigned char *)(base) + (offset)))

static unsigned int gravityBombDecodeStoreA(const unsigned char *field)
{
    unsigned char decoded[8];
    unsigned char marker = field[0];
    unsigned int address = (unsigned int)field;
    unsigned int row;
    unsigned int first;
    unsigned int second;
    int step;
    int i;

    if (marker == 0)
        return 0;
    row = (address - marker) & 7u;
    step = 0;
    for (i = 0; i < 8; ++i, step += 5) {
        unsigned int lane = (row + (unsigned int)step) & 7u;

        decoded[i] = vaPlayerObfuscateAddr_Metropolis[
            marker + 1u + lane * 255u];
    }
    first = *(unsigned int *)(decoded + 0) ^ address;
    second = *(unsigned int *)(decoded + 4);
    return second ^ first;
}

static void gravityBombCopyVector(float *out, const float *in)
{
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = in[3];
}

static Moby *gravityBombResolveUidMoby(int uid)
{
    void *object = vaGuberGetObjectByUID_Metropolis(uid);
    unsigned char *vtable;
    Moby *(*resolve)(void *);

    if (object == 0)
        return 0;
    vtable = (unsigned char *)GB_PTR(object, 0x14);
    resolve = *(Moby *(**)(void *))(vtable + 0x10);
    return resolve(object);
}

/* gravityBombLauncherUpdate_Metropolis  420 instructions
 * contract : acquire/trace a launcher target, consume queued fire/release events,
 *            create the primary shot, and maintain animation/sound/draw state
 * confidence: high
 * matchable: NO -- retail uses lq/sq for event-target vector copies
 * risks    : player, packet, sound, class-table, and resolved guber/vtable data
 *            are trusted exactly as in retail
 *
 * Pvars are launch start +0x00, traced end +0x10, launch direction +0x20,
 * line-active +0x34, sound group +0x3c, owner +0x40, and target +0x44.
 * Packet bit +0x26:7 selects direct direction (+0x3c); otherwise +0x30 is a
 * target point and UID +0x2c may replace it with the resolved moby's position.
 */
void gravityBombLauncherUpdate_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    unsigned char *player = (unsigned char *)GB_PTR(pvars, 0x40);
    float jointPosition[4];
    Moby *target;
    int eventKind;
    unsigned char event[96];

    if (player != 0 && GB_U8(player, 0x1A14) != 0)
        mobyGetJointWorldPosition_Metropolis(moby, 0, jointPosition);

    if (GB_U8(moby, 0x42) == GB_U8(moby, 0x43) &&
        (GB_U8(moby, 0x60) & 2u) != 0) {
        mobyAnimBlendToSequenceEx_Metropolis(moby, 1, 0, 2, 0);
    }

    GB_PTR(pvars, 0x44) = 0;
    if (player != 0) {
        target = (Moby *)GB_PTR(player, 0x3E0);
        if (target != 0 && (unsigned char)target->state != 0xFEu &&
            (unsigned char)target->state != 0xFDu) {
            float *targetState = mobyGetPVarStateObject_Metropolis(target);

            if (targetState != 0 && *targetState > 0.0f)
                GB_PTR(pvars, 0x44) = target;
        }

        if (GB_U8(player, 0x1A14) != 0) {
            unsigned int state = gravityBombDecodeStoreA(player + 0x19E4);
            int suppressSearch =
                state == 1u || state == 0x1Du ||
                GB_U8(player, 0x24FE) != 0 || GB_U8(player, 0x2500) != 0;

            if (!suppressSearch && GB_I32(player, 0x1310) == 0 &&
                GB_PTR(pvars, 0x44) == 0) {
                unsigned char filter[20];
                unsigned char scratch[16];
                int queryState;

                __builtin_memcpy(filter, D_2472A0, sizeof(filter));
                queryState = metropolisRecoveredDirectCall_0050b230(player);
                GB_PTR(pvars, 0x44) =
                    metropolisRecoveredDirectCall_0047d938(
                        0.39269909f, 0.78539819f, 11.1f, 0.0f, 0.0f,
                        jointPosition, player + 0x3B0, scratch,
                        0, 0, queryState, 0, filter, 1,
                        GB_S16(player, 0x2D8), 0);
            }

            playerBuildWeaponAimOriginAndDirection_Metropolis(
                D_247294, D_247290, D_24729C * (1.0f / 60.0f),
                D_247298 * (1.0f / 3600.0f), player,
                (float *)(pvars + 0x20), jointPosition,
                (Moby *)GB_PTR(pvars, 0x44), 0);
            GB_I32(pvars, 0x34) = playerResolveRelativeLineTrace_Metropolis(
                D_247298 * (1.0f / 3600.0f), player, jointPosition,
                (const float *)(pvars + 0x20), pvars,
                (float *)(pvars + 0x10), moby, 1, 0, 0, 0);
        }
    }

    if ((unsigned char)moby->state == 0) {
        mobyResolveOwningPlayerAndHandle_Metropolis(
            moby, (void **)(pvars + 0x40));
        player = (unsigned char *)GB_PTR(pvars, 0x40);
        moby->state = 1;
        GB_I32(pvars, 0x3C) = -1;
    } else if ((unsigned char)moby->state != 1) {
        if (GB_U8(player, 0x1A14) != 0)
            vaRegisterDrawFunction_Metropolis(
                gravityBombLauncherDrawTargetLine_Metropolis, moby);
        return;
    }

    if (player == 0)
        return;
    if (GB_I32(player, 0x30C) > 20)
        playerResolvePendingWeaponSwitch_Metropolis(player);

    eventKind = playerWeaponEventQueuePopReadyEvent_Metropolis(
        player + 0x1A40, 0, 1, event);
    if (eventKind == 8) {
        float direction[4];

        if (GB_U8(player, 0x1A14) == 0)
            mobyGetJointWorldPosition_Metropolis(moby, 0, jointPosition);
        if ((event[0x26] & 0x80u) != 0) {
            gravityBombCopyVector(direction, (const float *)(event + 0x3C));
        } else {
            float targetPosition[4];
            Moby *eventTarget;

            targetPosition[0] = *(float *)(event + 0x30);
            targetPosition[1] = *(float *)(event + 0x34);
            targetPosition[2] = *(float *)(event + 0x38);
            targetPosition[3] = 0.0f;
            if (GB_I32(event, 0x2C) != -1) {
                eventTarget = gravityBombResolveUidMoby(GB_I32(event, 0x2C));
                if (eventTarget != 0)
                    gravityBombCopyVector(targetPosition, eventTarget->position);
            }
            playerBuildWeaponAimOriginAndDirection_Metropolis(
                D_247294, D_247290, D_24729C * (1.0f / 60.0f),
                D_247298 * (1.0f / 3600.0f), player,
                direction, jointPosition, (Moby *)targetPosition, 0);
        }

        D_249840[GB_I32(player, 0x2544)] = 1;
        playerBeginWeaponSwitch_Metropolis(player, -1);
        GB_I32(pvars, 0x3C) = playerSoundQueuePattern_Metropolis(
            (const void *)0x3985E0, GB_PTR(player, 0x2534));
        mobyAnimBlendToSequenceEx_Metropolis(moby, 2, 0, 2, 0);
        gravityBombShot1Create_Metropolis(
            moby, jointPosition, direction, 0,
            GB_I32(player, 0x2524), (int)player);
        vaSoundMobyPlayFunc_Metropolis(0, 0, moby);
        if (playerHasWeaponUpgradeBit_Metropolis(player, 5) == 0) {
            GB_F32(pvars, 0x30) = 1.0f / GB_F32(vaWeaponsPvar_Metropolis, 0x280 + 0x28);
        } else {
            GB_F32(pvars, 0x30) = 1.0f /
                GB_F32(vaWeaponsPvar_Metropolis,
                       (int)D_3BA331 * 0x80 + 0x28);
        }
    } else if (eventKind == 4 &&
               ((GB_I32(GB_PTR(player, 0x2534), 0x1A4) &
                 GB_I32(player, 0x460)) != 0 ||
                D_249840[GB_I32(player, 0x2544)] == 1)) {
        vaSoundMobyPlayFunc_Metropolis(1, 0, moby);
        D_249840[GB_I32(player, 0x2544)] = 0;
    }

    if (eventKind != 8 || GB_U8(player, 0x1A07) == 0) {
        int soundGroup = GB_I32(pvars, 0x3C);

        if (soundGroup >= 0) {
            playerSoundSilencePatternGroup_Metropolis(
                soundGroup, GB_PTR(player, 0x2534));
            GB_I32(pvars, 0x3C) = -1;
        }
        moby->state = 1;
    } else {
        moby->state = 8;
    }

    if (GB_U8(player, 0x1A14) != 0)
        vaRegisterDrawFunction_Metropolis(
            gravityBombLauncherDrawTargetLine_Metropolis, moby);
}
