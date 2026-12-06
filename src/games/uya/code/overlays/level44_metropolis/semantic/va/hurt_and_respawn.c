/* Damage application and respawn -- the producer and consumer of the obfuscated health field
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void playerQueueWeaponRewardCreateEvent_Metropolis(void *player);
extern void vaWeaponStripMeFunc_Metropolis(void *player);
extern int weaponSelectFirstEnabledRespawnFallback_Metropolis(void);
extern void vaGiveWeaponFunc_Metropolis(void *field, unsigned int weaponId, long long quiet);
extern int vaEquipWeaponFunc_Metropolis(void *field, unsigned int weaponBit);
extern void vaGiveMeRandomWeaponsFunc_Metropolis(void *player, int wanted);
extern void playerResetRespawnMovementTuning_Metropolis(void *player);
extern void *mobyGetPVarStateObject_Metropolis(void *moby);
extern void vaGetRandomSpawnPointFunc_Metropolis(void *player, float *pos, float *rot,
                                                 int mode);
extern void vaPlayerSetPosRotFunc_Metropolis(void *player, const float *pos,
                                             const float *rot, int mode);
extern void playerEmitRespawnSpawnEffects_Metropolis(void *player, const float *pos);
extern void vaSoundHeroPlayFunc_Metropolis(void *player, int id, int flags);

extern unsigned char g_obfStoreA[];                        /* 0x3b6fe0 */
extern unsigned char vaPlayerObfuscateAddr_Metropolis[];   /* store A body, 0x3b6fe1 */
extern unsigned int vaGSFrame_Metropolis;                  /* 0x248048 */
extern unsigned char *g_matchSetup;                        /* *(void **)0x2417c0 */

#define P_MOBY          0x02CC
#define P_ACTIVE        0x0004
#define P_HELD_WEAPONS  0x1A40
#define P_EVENT_LATCH   0x1A0A
#define P_SWITCH_LATCH  0x1A15
#define P_IS_LOCAL      0x1A14
#define P_HEALTH        0x2476   /* FLOAT, store A step 5 -- see the note */
#define P_MAX_HEALTH    0x2456   /* FLOAT, store A step 5 */
#define P_LAST_DAMAGE   0x24D4
#define P_HUD_TIMER     0x2514
#define P_ATTACHED      0x2488
#define P_NET_RECORD    0x2558
#define P_RESPAWN_FLAG  0x2501
#define P_DEATH_CAUSE   0x2502

#define SETUP_RANDOM_LOADOUT 0x19C
#define SETUP_GIVE_WEAPON_F  0x19A

#define STORE_A_STRIDE  255
#define STORE_A_MODULUS 510

static float decodeA5f(const unsigned char *field)
{
    unsigned char buf[8];
    unsigned int marker = *field;
    unsigned int row;
    unsigned int key;
    unsigned int bits;
    int i;
    int step;

    if (marker == 0) {
        return 0.0f;
    }
    row = ((unsigned int)(field - (const unsigned char *)0) - marker) & 7;
    for (i = 0, step = 0; step < 40; i++, step += 5) {
        buf[i] = vaPlayerObfuscateAddr_Metropolis[((row + step) & 7) * STORE_A_STRIDE
                                                  + marker];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    bits = *(unsigned int *)&buf[4] ^ key;
    return *(float *)&bits;
}

static void encodeA5f(unsigned char *field, float value)
{
    unsigned char buf[8];
    unsigned int address = (unsigned int)(field - (unsigned char *)0);
    unsigned int marker;
    unsigned int key;
    unsigned int row;
    int i;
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
    *(unsigned int *)&buf[4] = *(unsigned int *)&value ^ key;
    *(unsigned int *)&buf[0] = address ^ key;

    row = (address - marker) & 7;
    for (i = 0, step = 0; step < 40; i++, step += 5) {
        vaPlayerObfuscateAddr_Metropolis[((row + step) & 7) * STORE_A_STRIDE
                                         + marker] = buf[i];
    }
}

/* vaHurtPlayerFunc  228 instructions
 * contract : (unsigned char *player, long long damage) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## `+0x2476` IS THE PLAYER'S HEALTH
 *
 * This function subtracts `damage` from it, clamps it at zero, and mirrors the result into
 * `pNetPlayer->pNetPlayerData->hitPoints`. `vaPlayerRespawnFunc` below seeds it with
 * `0x41700000` = **15.0f**. It is a float in store A, step 5, which is why
 * `weaponPickupPlayerCanTake` compares it with `c.lt.s` (batch 70).
 *
 * **This re-reads the `0x1af2` pickup logic.** That function gates on
 * `decode(+0x2476) > 0.0` -- *you must be alive* -- and for oclass `0x1af2` on
 * `decode(+0x2476) < decode(+0x2456)`, i.e. **health below maximum**. And
 * `weaponPickupTryGrantOrConsumeForPlayer` ends that arm with `+0x2476 = decode(+0x2456)`.
 *
 * So `0x1af2` is a **health pickup**: takeable only when hurt, and it restores you to full.
 * The earlier files called `+0x2476` a "take budget" and `+0x2456` "points last kill"
 * (Ghidra's name); the reconstructions were right but the reading was opaque. Both are
 * annotated now.
 *
 * ## THE CLAMP IS A SEPARATE DECODE-TEST-ENCODE, NOT A `max()`
 *
 * The new value is encoded, then **decoded again** and compared against zero, and only then
 * re-encoded as zero if negative. Three full gathers where one arithmetic clamp would do --
 * because the obfuscation has no way to inspect a value without a round trip.
 *
 * ## The zero it writes back is the bare-key form
 *
 * `fStack_c = key` with no xor against a value -- the step-5 zero encoding.
 *
 * ## Damage is recorded before it is applied
 *
 * `+0x24d4 = (int)damage` at the top, unobfuscated. So the last-damage amount is readable
 * without a decode while the health is not.
 *
 * ## Only local players are hurt here
 *
 * `if (player[+0x1a14] == 0) return;` -- remote players' health arrives over the network
 * instead.
 */
void vaHurtPlayerFunc_Metropolis(unsigned char *player, long long damage)
{
    unsigned char *health = player + P_HEALTH;
    unsigned char *record;
    float value;

    if (player[P_IS_LOCAL] == 0 || damage == 0) {
        return;
    }

    *(int *)(player + P_LAST_DAMAGE) = (int)damage;

    value = decodeA5f(health);
    encodeA5f(health, value - (float)(int)damage);

    if (decodeA5f(health) < 0.0f) {
        encodeA5f(health, 0.0f);
    }

    *(int *)(player + P_HUD_TIMER) = 0x168;

    record = *(unsigned char **)(player + P_NET_RECORD);
    if (record != 0 && *(void **)(record + 4) != 0) {
        *(float *)(*(unsigned char **)(record + 4) + 0x44) = decodeA5f(health);
    }
}

/* vaPlayerRespawnFunc  206 instructions
 * contract : (unsigned char *player) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## STARTING HEALTH IS 15.0f, WRITTEN AS A RAW BIT PATTERN
 *
 * `0x41700000` xored straight into the encode buffer rather than materialised as a float and
 * passed through `mtc1`. The encoder does not care -- the scheme is type-agnostic -- so the
 * compiler skipped the FPU entirely.
 *
 * ## THE LOADOUT IS ONE OF TWO SHAPES, CHOSEN BY A SETUP BYTE
 *
 * `matchSetup->+0x19c == 0` gives a single fallback weapon (the wrench when nothing else is
 * enabled) plus an explicit equip; otherwise `vaGiveMeRandomWeaponsFunc(player, 3)` grants
 * three shuffled ones. A second byte, `+0x19a`, additionally grants weapon `0xf` -- and does
 * so **loudly** (`quiet = 0`), so it announces itself where the base loadout is silent.
 *
 * ## The dead-player path skips the health write entirely
 *
 * `if (!active && netData->hitPoints != 0.0) goto past-the-write` -- so a respawn of an
 * inactive player whose network record still shows health leaves the record alone. Only the
 * *encoded* field is reseeded, above.
 *
 * ## The reward event fires before the strip, and only when a flag is clear
 *
 * `if (active && player[+0x2501] == 0) playerQueueWeaponRewardCreateEvent(player);` --
 * dropping the player's weapons as a reward moby happens first, then
 * `vaWeaponStripMeFunc` clears them.
 *
 * ## Six unrelated fields are reset between the two halves
 *
 * `+0x2502 = 0xff` (death cause), `+0x1a0a = 0`, the moby's mode bit 0x8000 cleared,
 * `+0x1a15 = 0`, the pending attached moby nulled, and the movement tuning reset. None of
 * them are obfuscated.
 */
void vaPlayerRespawnFunc_Metropolis(unsigned char *player)
{
    unsigned char *stateObj;
    unsigned char *netPlayer;
    unsigned char *netData;
    float position[4];
    float rotation[4];
    int fallback;

    if (*(int *)(player + P_ACTIVE) != 0 && player[P_RESPAWN_FLAG] == 0) {
        playerQueueWeaponRewardCreateEvent_Metropolis(player);
    }
    player[P_DEATH_CAUSE] = 0xFF;
    vaWeaponStripMeFunc_Metropolis(player);

    if (g_matchSetup[SETUP_RANDOM_LOADOUT] == 0) {
        fallback = weaponSelectFirstEnabledRespawnFallback_Metropolis();
        vaGiveWeaponFunc_Metropolis(player + P_HELD_WEAPONS, fallback, 1);
        vaEquipWeaponFunc_Metropolis(player + P_HELD_WEAPONS, fallback);
    } else {
        vaGiveMeRandomWeaponsFunc_Metropolis(player, 3);
    }
    if (g_matchSetup[SETUP_GIVE_WEAPON_F] != 0) {
        vaGiveWeaponFunc_Metropolis(player + P_HELD_WEAPONS, 0xF, 0);
    }

    player[P_EVENT_LATCH] = 0;
    *(unsigned short *)(*(unsigned char **)(player + P_MOBY) + 0x34) &= 0x7FFF;
    player[P_SWITCH_LATCH] = 0;
    playerResetRespawnMovementTuning_Metropolis(player);
    *(void **)(player + 0x2540) = 0;

    encodeA5f(player + P_HEALTH, 15.0f);     /* 0x41700000 */

    netPlayer = *(unsigned char **)(player + 0x2554);
    if (netPlayer != 0) {
        netData = *(unsigned char **)(netPlayer + 0x04);
        if (netData != 0) {
            if (*(int *)(player + P_ACTIVE) != 0
                || *(float *)(netData + 0x44) == 0.0f) {
                *(float *)(netData + 0x44) = decodeA5f(player + P_HEALTH);
            }
        }
    }

    stateObj = (unsigned char *)mobyGetPVarStateObject_Metropolis(
        *(void **)(player + P_MOBY));
    if (stateObj != 0) {
        stateObj[0x0E] = 1;
    }

    if (*(int *)(player + P_ACTIVE) != 0) {
        vaGetRandomSpawnPointFunc_Metropolis(player, position, rotation, 0);
        vaPlayerSetPosRotFunc_Metropolis(player, position, rotation, 0);
        playerEmitRespawnSpawnEffects_Metropolis(player, position);
        *(int *)(player + 0xF0) = 0;
        *(int *)(player + 0xF4) = 0;
        *(short *)(player + P_ATTACHED) = 1;
        *(int *)(player + 0xF8) = 0x40000000;   /* 2.0f */
        vaSoundHeroPlayFunc_Metropolis(player, 0x1A, 0x10);
    }
}
