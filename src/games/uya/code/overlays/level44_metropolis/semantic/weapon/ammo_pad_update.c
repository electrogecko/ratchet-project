/* Ammo-pad activation, refill, and visual-state update.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

typedef struct AmmoPadQword {
    unsigned int word[4];
} AmmoPadQword;

typedef void (*AmmoPadDeferredCallback)(void *argument);

extern int *g_missionCount;                                      /* 0x2412a0 */
extern unsigned char *g_effectControllerGameState;               /* 0x2417c0 */
extern unsigned char g_obfStoreB[];                              /* 0x3a1200 */
extern unsigned char vaPlayerObfuscateWeaponAddr_Metropolis[];   /* 0x3a1201 */
extern unsigned char vaWeaponsPvar_Metropolis[];                 /* 0x3ba090 */
extern unsigned int vaGSFrame_Metropolis;                        /* 0x248048 */

extern int playerProbeNearestActiveCollisionVolume_Metropolis(
    const float *point, float *outDistanceSquared, float radius);/* 0x4835a8 */
extern int ammoPadLinkedControlCanUse_Metropolis(Moby *moby);    /* 0x409230 */
extern void *vaGetMissionDef_Metropolis(int index);              /* 0x4dfbe8 */
extern int playerHasWeaponUpgradeBit_Metropolis(
    const void *player, int weaponId);                           /* 0x50c898 */
extern int mobyConsumeStateEntryLatch_Metropolis(Moby *moby);    /* 0x483030 */
extern void mobySetStateAndRememberPrevious_Metropolis(
    Moby *moby, int state, int previousState);                   /* 0x475180 */
extern void vaMobyDeleteFunc_Metropolis(Moby *moby);             /* 0x46a7b0 */
extern void mobyAttachManipulator_Metropolis(
    Moby *moby, int joint, void *manipulator);                   /* 0x46b818 */
extern void queueDeferredCallback_Metropolis(
    AmmoPadDeferredCallback callback, void *argument);          /* 0x44b780 */
extern void dampFloatTowardTarget_Metropolis(
    float *value, float target, float rate);                     /* 0x477d38 */
extern int vaSoundMobyPlayFunc_Metropolis(
    int sound, int flags, Moby *moby);                           /* 0x4b78b0 */
extern void quatFromAxisAngle_Metropolis(
    float angle, float *outQuaternion, int axis);                /* 0x452ba0 */
extern float angleSubWrapPi_Metropolis(float angle, float delta);/* 0x452f50 */
extern void ammoPadDrawCallback_Metropolis(void *moby);          /* 0x409690 */

#define AMMOPAD_I32(base, offset) \
    (*(int *)((unsigned char *)(base) + (offset)))
#define AMMOPAD_F32(base, offset) \
    (*(float *)((unsigned char *)(base) + (offset)))
#define AMMOPAD_PTR(base, offset) \
    (*(void **)((unsigned char *)(base) + (offset)))

#define AMMO_SEED_OFFSET 0x1a52
#define WEAPON_ROW_BYTES 0x80
#define WEAPON_AMMO_CAPACITY 0x1e
#define WEAPON_UPGRADE_ROW 0x21
#define STORE_B_STRIDE 209
#define STORE_B_MODULUS 418

static void ammoPadEncodeGuardedAmmo(
    unsigned char *field, unsigned short value)
{
    unsigned char encoded[8];
    unsigned int address = (unsigned int)(field - (unsigned char *)0);
    unsigned int marker;
    unsigned int key;
    unsigned int row;
    int byteIndex;
    int step;

    if (*field == 0) {
        *field = ++g_obfStoreB[0];
    } else {
        unsigned char old = *field;
        *field = vaPlayerObfuscateWeaponAddr_Metropolis[0];
        vaPlayerObfuscateWeaponAddr_Metropolis[0] = old;
    }

    marker = *field;
    key = *(unsigned int *)&g_obfStoreB[
        ((address * vaGSFrame_Metropolis) % STORE_B_MODULUS) * 4];
    *(unsigned int *)&encoded[0] = address ^ key;
    *(unsigned int *)&encoded[4] =
        (((unsigned int)value << 16) | value) ^ key;

    row = (address - marker) & 7;
    for (byteIndex = 0, step = 0; step < 24; ++byteIndex, step += 3) {
        vaPlayerObfuscateWeaponAddr_Metropolis[
            ((row + step) & 7) * STORE_B_STRIDE + marker] =
                encoded[byteIndex];
    }
}

static void ammoPadRefillGuardedAmmo(unsigned char *player)
{
    int weaponId;

    for (weaponId = 1; weaponId < 16; ++weaponId) {
        int row = weaponId;
        unsigned short capacity;

        if (playerHasWeaponUpgradeBit_Metropolis(player, weaponId)) {
            row = *(signed char *)&vaWeaponsPvar_Metropolis[
                weaponId * WEAPON_ROW_BYTES + WEAPON_UPGRADE_ROW];
        }
        capacity = *(unsigned short *)&vaWeaponsPvar_Metropolis[
            row * WEAPON_ROW_BYTES + WEAPON_AMMO_CAPACITY];
        ammoPadEncodeGuardedAmmo(
            player + AMMO_SEED_OFFSET + weaponId, capacity);
    }
}

/* ammoPadUpdate_Metropolis  264 instructions
 * contract : validate pad proximity/control, refill all guarded weapon-ammo
 *            fields for a latched player, and update the pad manipulator/visual phase
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : retail uses lq/sq for the probe point and inlines the store-B writer;
 *            all player, table, and pVar offsets are trusted
 */
void ammoPadUpdate_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    AmmoPadQword probePoint;
    int controlCanUse;

    if (*(unsigned short *)((unsigned char *)moby + 0x96) < 0x7ffd)
        ++*(unsigned short *)((unsigned char *)moby + 0x96);

    probePoint = *(const AmmoPadQword *)moby->position;
    probePoint.word[3] = 0x40000000u;
    if (playerProbeNearestActiveCollisionVolume_Metropolis(
            (const float *)&probePoint, 0,
            (float)(unsigned char)moby->updateDist) == -1) {
        AMMOPAD_I32(pvars, 0x08) = 0;
        return;
    }

    controlCanUse = ammoPadLinkedControlCanUse_Metropolis(moby);
    if (moby->state == 0) {
        if (*(signed char *)(g_effectControllerGameState + 0x190) == 0) {
            vaMobyDeleteFunc_Metropolis(moby);
            return;
        }
        AMMOPAD_PTR(pvars, 0x0c) = 0;
        if (pvars[0x11] == 0)
            mobyAttachManipulator_Metropolis(moby, 0, pvars + 0x10);
        mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
    }

    if (moby->state == 1) {
        unsigned char *latchedPlayer =
            (unsigned char *)AMMOPAD_PTR(pvars, 0x0c);

        if (latchedPlayer != 0) {
            if (*(Moby **)(latchedPlayer + 0x2cc) != moby)
                AMMOPAD_PTR(pvars, 0x0c) = 0;
        } else {
            int playerIndex = 0;

            while (playerIndex < *g_missionCount) {
                unsigned char *player =
                    (unsigned char *)vaGetMissionDef_Metropolis(playerIndex);

                if (player == 0 || *(Moby **)(player + 0x2cc) != moby ||
                    *(short *)(player + 0x2de) != 0 || controlCanUse == 0) {
                    AMMOPAD_I32(pvars, 0x08) = 0;
                } else if (AMMOPAD_I32(pvars, 0x08) == 0) {
                    AMMOPAD_I32(pvars, 0x08) = 1;
                    ammoPadRefillGuardedAmmo(player);
                    vaSoundMobyPlayFunc_Metropolis(0, 0, moby);
                    mobySetStateAndRememberPrevious_Metropolis(moby, 2, -1);
                    AMMOPAD_PTR(pvars, 0x0c) = player;
                    break;
                }
                ++playerIndex;
            }
        }
    } else if (moby->state == 2) {
        if (mobyConsumeStateEntryLatch_Metropolis(moby))
            AMMOPAD_F32(pvars, 0x00) = 0.0f;

        if (AMMOPAD_F32(pvars, 0x00) < 0.85f) {
            queueDeferredCallback_Metropolis(
                ammoPadDrawCallback_Metropolis, moby);
            dampFloatTowardTarget_Metropolis(
                (float *)(pvars + 0x00), 0.85f, 0.033333335f);
        } else {
            mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
        }
    }

    AMMOPAD_F32(pvars, 0x30) = controlCanUse != 0 ? 1.0f : 0.0f;
    quatFromAxisAngle_Metropolis(
        AMMOPAD_F32(pvars, 0x04), (float *)(pvars + 0x20), 2);
    AMMOPAD_F32(pvars, 0x04) = angleSubWrapPi_Metropolis(
        AMMOPAD_F32(pvars, 0x04), 0.058177646f);
}
