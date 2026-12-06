/* Health-pad activation, guarded-health refill, and visual-state update.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

typedef struct HealthPadQword {
    unsigned int word[4];
} HealthPadQword;

typedef void (*HealthPadDeferredCallback)(void *argument);

extern int *g_missionCount;                                 /* 0x2412a0 */
extern unsigned char *g_effectControllerGameState;          /* 0x2417c0 */
extern unsigned char g_obfStoreA[];                         /* 0x3b6fe0 */
extern unsigned char vaPlayerObfuscateAddr_Metropolis[];    /* 0x3b6fe1 */
extern unsigned int vaGSFrame_Metropolis;                   /* 0x248048 */

extern int playerProbeNearestActiveCollisionVolume_Metropolis(
    const float *point, float *outDistanceSquared, float radius);/* 0x4835a8 */
extern int healthPadLinkedControlCanUse_Metropolis(Moby *moby);/* 0x429a88 */
extern void *vaGetMissionDef_Metropolis(int index);         /* 0x4dfbe8 */
extern int mobyConsumeStateEntryLatch_Metropolis(Moby *moby);/* 0x483030 */
extern void mobySetStateAndRememberPrevious_Metropolis(
    Moby *moby, int state, int previousState);              /* 0x475180 */
extern void vaMobyDeleteFunc_Metropolis(Moby *moby);        /* 0x46a7b0 */
extern void mobyAttachManipulator_Metropolis(
    Moby *moby, int joint, void *manipulator);              /* 0x46b818 */
extern void queueDeferredCallback_Metropolis(
    HealthPadDeferredCallback callback, void *argument);    /* 0x44b780 */
extern void dampFloatTowardTarget_Metropolis(
    float *value, float target, float rate);                /* 0x477d38 */
extern int vaSoundMobyPlayFunc_Metropolis(
    int sound, int flags, Moby *moby);                      /* 0x4b78b0 */
extern void quatFromAxisAngle_Metropolis(
    float angle, float *outQuaternion, int axis);           /* 0x452ba0 */
extern float angleSubWrapPi_Metropolis(float angle, float delta);/* 0x452f50 */
extern void healthPadDrawCallback_Metropolis(void *moby);   /* 0x42a0a8 */

#define HEALTHPAD_I32(base, offset) \
    (*(int *)((unsigned char *)(base) + (offset)))
#define HEALTHPAD_F32(base, offset) \
    (*(float *)((unsigned char *)(base) + (offset)))
#define HEALTHPAD_PTR(base, offset) \
    (*(void **)((unsigned char *)(base) + (offset)))

#define PLAYER_HEALTH_OFFSET 0x2476
#define PLAYER_HUD_TIMER_OFFSET 0x2514
#define PLAYER_MAX_HEALTH_OFFSET 0x2554
#define STORE_A_STRIDE 255
#define STORE_A_MODULUS 510

static float healthPadDecodeGuardedFloat(const unsigned char *field)
{
    unsigned char decoded[8];
    unsigned int address =
        (unsigned int)(field - (const unsigned char *)0);
    unsigned int marker = *field;
    unsigned int row;
    unsigned int key;
    unsigned int valueBits;
    int byteIndex;
    int step;

    if (marker == 0)
        return 0.0f;

    row = (address - marker) & 7;
    for (byteIndex = 0, step = 0; step < 40; ++byteIndex, step += 5) {
        decoded[byteIndex] = vaPlayerObfuscateAddr_Metropolis[
            ((row + step) & 7) * STORE_A_STRIDE + marker];
    }
    key = *(unsigned int *)&decoded[0] ^ address;
    valueBits = *(unsigned int *)&decoded[4] ^ key;
    return *(float *)&valueBits;
}

static void healthPadEncodeGuardedFloat(unsigned char *field, float value)
{
    unsigned char encoded[8];
    unsigned int address = (unsigned int)(field - (unsigned char *)0);
    unsigned int marker;
    unsigned int key;
    unsigned int row;
    int byteIndex;
    int step;

    if (*field == 0) {
        *field = ++g_obfStoreA[0];
    } else {
        unsigned char old = *field;
        *field = vaPlayerObfuscateAddr_Metropolis[0];
        vaPlayerObfuscateAddr_Metropolis[0] = old;
    }

    marker = *field;
    key = *(unsigned int *)&g_obfStoreA[
        ((address * vaGSFrame_Metropolis) % STORE_A_MODULUS) * 4];
    *(unsigned int *)&encoded[0] = address ^ key;
    *(unsigned int *)&encoded[4] = *(unsigned int *)&value ^ key;

    row = (address - marker) & 7;
    for (byteIndex = 0, step = 0; step < 40; ++byteIndex, step += 5) {
        vaPlayerObfuscateAddr_Metropolis[
            ((row + step) & 7) * STORE_A_STRIDE + marker] =
                encoded[byteIndex];
    }
}

/* healthPadUpdate_Metropolis  376 instructions
 * contract : validate pad proximity/control, refill a live player's guarded
 *            health from truncated max health, and update the pad visual phase
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : retail uses lq/sq for the probe and inlines four store-A reads plus
 *            one write; zero current health deliberately skips healing
 */
void healthPadUpdate_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    HealthPadQword probePoint;
    int controlCanUse;

    if (*(unsigned short *)((unsigned char *)moby + 0x96) < 0x7ffd)
        ++*(unsigned short *)((unsigned char *)moby + 0x96);

    probePoint = *(const HealthPadQword *)moby->position;
    probePoint.word[3] = 0x40000000u;
    if (playerProbeNearestActiveCollisionVolume_Metropolis(
            (const float *)&probePoint, 0,
            (float)(unsigned char)moby->updateDist) == -1) {
        HEALTHPAD_I32(pvars, 0x08) = 0;
        return;
    }

    controlCanUse = healthPadLinkedControlCanUse_Metropolis(moby);
    if (moby->state == 0) {
        if (*(signed char *)(g_effectControllerGameState + 0x190) == 0) {
            vaMobyDeleteFunc_Metropolis(moby);
            return;
        }
        HEALTHPAD_PTR(pvars, 0x0c) = 0;
        if (pvars[0x11] == 0)
            mobyAttachManipulator_Metropolis(moby, 0, pvars + 0x10);
        mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
    }

    if (moby->state == 1) {
        unsigned char *latchedPlayer =
            (unsigned char *)HEALTHPAD_PTR(pvars, 0x0c);

        if (latchedPlayer != 0) {
            if (*(Moby **)(latchedPlayer + 0x2cc) != moby)
                HEALTHPAD_PTR(pvars, 0x0c) = 0;
        } else {
            int playerIndex = 0;

            while (playerIndex < *g_missionCount) {
                unsigned char *player =
                    (unsigned char *)vaGetMissionDef_Metropolis(playerIndex);

                if (player == 0 || *(Moby **)(player + 0x2cc) != moby ||
                    *(short *)(player + 0x2de) != 0) {
                    HEALTHPAD_I32(pvars, 0x08) = 0;
                } else {
                    float maxHealth = healthPadDecodeGuardedFloat(
                        player + PLAYER_MAX_HEALTH_OFFSET);
                    float health = healthPadDecodeGuardedFloat(
                        player + PLAYER_HEALTH_OFFSET);

                    if (!(health < maxHealth) || controlCanUse == 0) {
                        HEALTHPAD_I32(pvars, 0x08) = 0;
                    } else if (HEALTHPAD_I32(pvars, 0x08) == 0) {
                        int truncatedMaxHealth;

                        HEALTHPAD_I32(pvars, 0x08) = 1;
                        maxHealth = healthPadDecodeGuardedFloat(
                            player + PLAYER_MAX_HEALTH_OFFSET);
                        truncatedMaxHealth = (int)maxHealth;
                        health = healthPadDecodeGuardedFloat(
                            player + PLAYER_HEALTH_OFFSET);
                        if (health != 0.0f) {
                            healthPadEncodeGuardedFloat(
                                player + PLAYER_HEALTH_OFFSET,
                                (float)truncatedMaxHealth);
                            *(int *)(player + PLAYER_HUD_TIMER_OFFSET) = 360;
                        }

                        HEALTHPAD_PTR(pvars, 0x0c) = player;
                        vaSoundMobyPlayFunc_Metropolis(0, 0, moby);
                        mobySetStateAndRememberPrevious_Metropolis(moby, 2, -1);
                        break;
                    }
                }
                ++playerIndex;
            }
        }
    } else if (moby->state == 2) {
        if (mobyConsumeStateEntryLatch_Metropolis(moby))
            HEALTHPAD_F32(pvars, 0x00) = 0.0f;

        if (HEALTHPAD_F32(pvars, 0x00) < 0.85f) {
            queueDeferredCallback_Metropolis(
                healthPadDrawCallback_Metropolis, moby);
            dampFloatTowardTarget_Metropolis(
                (float *)(pvars + 0x00), 0.85f, 0.033333335f);
        } else {
            mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
        }
    }

    HEALTHPAD_F32(pvars, 0x30) = controlCanUse != 0 ? 1.0f : 0.0f;
    quatFromAxisAngle_Metropolis(
        HEALTHPAD_F32(pvars, 0x04), (float *)(pvars + 0x20), 2);
    HEALTHPAD_F32(pvars, 0x04) = angleSubWrapPi_Metropolis(
        HEALTHPAD_F32(pvars, 0x04), 0.058177646f);
}
