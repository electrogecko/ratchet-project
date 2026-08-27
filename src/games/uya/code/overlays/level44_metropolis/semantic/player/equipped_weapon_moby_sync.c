/* Equipped weapon moby synchronisation (Task 13, semantic reconstruction --
 * not linked). */
#include "uya_overlay_types.h"

extern int playerHasWeaponUpgradeBit_Metropolis(unsigned char *p, int weaponId);
extern void *vaMobyCreateFunc_Metropolis(int oClass, int flags);
extern void vaMobyDeleteFunc_Metropolis(void *moby);
extern void mobyAnimBlendToSequence_Metropolis(void *moby, int seq, int mode,
                                               int frames);

extern unsigned char g_obfStoreA[];     /* 0x3b6fe0 -- stride 255, mod 510 */
extern unsigned char g_obfStoreB[];     /* 0x3a1200 -- stride 209, mod 418 */
extern unsigned char g_obfStoreD[];     /* 0x39fb60 -- stride 193, mod 386 */
extern unsigned char g_obfStoreF[];     /* 0x3b82c0 -- stride 193, step 5 */
extern unsigned int g_obfClock;         /* 0x248048 -- see notes */
extern int g_frameCounter;              /* 0x2412ac */
extern unsigned char g_weaponClasses[]; /* 0x3ba090, 128-byte entries */

#define P_PRIMARY_MOBY  0x0450
#define P_SPAWN_TIME    0x0464
#define P_ANIM_FLAG     0x0468
#define P_SLOT_STATE    0x0474
#define P_WEAPON_ID     0x0478
#define P_LOCAL_BLOCK   0x0458
#define P_SPAWN_MODE    0x0460
#define P_RELOAD_LEFT   0x0328
#define P_SECOND_MOBY   0x04A0
#define P_THIRD_MOBY    0x04A4
#define P_AUX_STATE     0x04C4
#define P_AUX_WEAPON    0x04C8
#define P_PENDING_KILL  0x04F0
#define P_HUD_BLOCK     0x1DAC
#define P_FALLBACK_ID   0x18D0
#define P_AUX_ID        0x18D4
#define P_LAYER_FLAGS   0x1A17   /* store A, 255, step 3, divide */
#define P_QUICK_HEAD    0x1A19   /* store D, 193, step 3, divide */
#define P_POSE_VARIANT  0x1A1F   /* store D, 193, step 3, divide */
#define P_SPAWN_STAMP   0x1A42   /* per weapon -- store F, 193, step 5 */
#define P_GUARDED_AMMO  0x1A52   /* per weapon -- store B */
#define P_IS_LOCAL      0x1A14
#define P_ATTACH_LATCH  0x1A0D
#define P_MOBY          0x2524

static unsigned int decodeStep5(const unsigned char *store, int stride,
                                const unsigned char *field)
{
    unsigned char buf[8];
    unsigned int marker = *field;
    unsigned int row;
    unsigned int key;
    int i;
    int step;

    if (marker == 0) {
        return 0;
    }
    row = ((unsigned int)(field - (const unsigned char *)0) - marker) & 7;
    for (i = 0, step = 0; step < 40; i++, step += 5) {
        buf[i] = store[((row + step) & 7) * stride + marker + 1];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    return *(unsigned int *)&buf[4] ^ key;
}

static unsigned int decodeDiv(const unsigned char *store, int stride,
                              const unsigned char *field)
{
    unsigned char buf[8];
    unsigned int marker = *field;
    unsigned int row;
    unsigned int key;
    unsigned int value;
    unsigned int hi;
    int i;
    int step;

    if (marker == 0) {
        return 0;
    }
    row = ((unsigned int)(field - (const unsigned char *)0) - marker) & 7;
    for (i = 0, step = 0; step < 24; i++, step += 3) {
        buf[i] = store[((row + step) & 7) * stride + marker + 1];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    value = *(unsigned int *)&buf[4] ^ key;
    hi = value >> 16;
    return hi / (((value ^ hi) << 16) + 1);
}

static void encodeA3Div(unsigned char *field, unsigned short value)
{
    unsigned char buf[8];
    unsigned int address = (unsigned int)(field - (unsigned char *)0);
    unsigned int marker;
    unsigned int key;
    unsigned int raw;
    unsigned int row;
    int i;
    int step;

    if (*field == 0) {
        *field = ++g_obfStoreA[0];
    } else {
        unsigned char old = *field;
        *field = g_obfStoreA[1];
        g_obfStoreA[1] = old;
    }
    marker = *field;
    raw = ((unsigned int)value << 16) | ((unsigned int)value & 0xFFFF);
    key = *(unsigned int *)&g_obfStoreA[((address * g_obfClock) % 510) * 4];
    *(unsigned int *)&buf[0] = address ^ key;
    *(unsigned int *)&buf[4] = raw ^ key;

    row = (address - marker) & 7;
    for (i = 0, step = 0; step < 24; i++, step += 3) {
        g_obfStoreA[((row + step) & 7) * 255 + marker + 1] = buf[i];
    }
}

static void *makeWeaponMoby(unsigned char *p, int oClass, int hi)
{
    unsigned char *moby = (unsigned char *)vaMobyCreateFunc_Metropolis(oClass,
                                                                       128);
    unsigned char *cls;

    if (moby == 0) {
        return 0;
    }
    *(short *)(moby + 50) = (short)hi;
    moby[49] = 1;
    *(long long *)(moby + 56) =
        *(long long *)(*(unsigned char **)(p + P_MOBY) + 56);

    cls = *(unsigned char **)(moby + 36);
    if (cls != 0 && cls[6] != 0) {
        moby[99] = 16;
    }
    return moby;
}

/* playerSynchronizeEquippedWeaponMobies  571 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Creates the moby for the equipped weapon when one is missing, seeds its reload timer,
 * and then creates the two auxiliary mobies for the secondary slot.
 *
 * ## `0x248048` IS A RUNNING CLOCK, NOT A FIXED SALT
 *
 * This function reads it as a plain integer and compares it against `p->+0x464`:
 * `p->+0x464 < *0x248048` gates the whole body. A constant would make that a compile-time
 * decision; a *deadline* comparison only makes sense against a monotonically increasing
 * value.
 *
 * So the "obfuscation salt" recorded since batch ~25 is the current time. That is
 * consistent with the scheme: `K = store[((address * clock) % (2*stride)) * 4]` re-picks
 * a different key row as time advances, which is exactly what a re-randomising obfuscator
 * wants and why the multiplier lives at a global rather than being an immediate.
 *
 * The decoders are unaffected -- they recover `K` from `buf[0] ^ address` and never read
 * the clock. Only writers do, which is why this took forty batches to surface.
 *
 * ## A SIXTH store: 0x3b82c0, stride 193, step 5, no divide
 *
 * `+0x1a42 + weaponId` decodes through it. Store D (0x39fb60) is also stride 193 but uses
 * step **3** and the divide layer -- so two stores share a stride and agree on nothing
 * else. Independence of the four parameters, one more time.
 *
 * ## Three decodes of two fields just to agree with each other
 *
 * `+0x1a19` is decoded, `+0x1a1f` is decoded, `+0x1a19` is decoded **again**, and the
 * function bails unless the second `+0x1a19` equals the first `+0x1a1f`. Then `+0x1a1f`
 * is decoded a *fourth* time for the actual weapon id. Four full gathers where one would
 * do -- and the re-read is the point: it is a consistency check against a concurrent
 * writer.
 *
 * ## The weapon id has a two-level fallback
 *
 * `+0x1a1f` decoding to zero falls back to `p->+0x18d0`, and *that* being zero falls back
 * to the literal **10**. A `movn` does the second step, so the 10 is loaded first and
 * conditionally replaced.
 *
 * ## The reload timer is frames-to-seconds through two divisions
 *
 * `frames = (int)(60.0f / class->+0x28)`; `elapsed = g_frameCounter - decode(+0x1a42+w)`;
 * if `frames < elapsed` the timer is zeroed, otherwise
 * `+0x328 = (frames - elapsed) * (1/60)`. The class field is a *rate*, so the first
 * divide inverts it and the second converts back -- the round trip is in the original.
 *
 * ## `+0x468` is set to 255 by an ammo test that runs only for limited weapons
 *
 * `class->+0x1e != 0` and `+0x1a52+w` decoding to zero writes 255; otherwise it stays 0
 * from the initialisation twenty instructions earlier. So 255 means "out of ammo", and
 * unlimited weapons never reach the test.
 *
 * ## Weapon 10 takes a different spawn path
 *
 * `+0x460` gets **128** and an animation blend to sequence 1 runs; every other weapon
 * gets **32** and no blend. The 128 also goes into `moby->+0x90` from `p->+0x00`.
 *
 * ## The tail creates two mobies from two halfwords of one class
 *
 * `class->+0x04` into `+0x4a0` and `class->+0x06` into `+0x4a4`, both with the identical
 * eleven-instruction setup block, written out twice. `+0x4c4` is set to 2 by each.
 */
void playerSynchronizeEquippedWeaponMobies_Metropolis(unsigned char *p)
{
    unsigned char *entry;
    unsigned char *moby;
    int weaponId;
    int elapsed;
    int frames;

    if (*(void **)(p + P_PRIMARY_MOBY) != 0) {
        goto tail;
    }
    if (*(int *)(p + P_SPAWN_TIME) >= (int)g_obfClock) {
        goto tail;
    }

    if (decodeDiv(g_obfStoreD, 193, p + P_QUICK_HEAD) != 0) {
        if (decodeDiv(g_obfStoreD, 193, p + P_QUICK_HEAD)
            != decodeDiv(g_obfStoreD, 193, p + P_POSE_VARIANT)) {
            goto tail;
        }
    }

    weaponId = (int)decodeDiv(g_obfStoreD, 193, p + P_POSE_VARIANT);
    if (weaponId == 0) {
        weaponId = *(int *)(p + P_FALLBACK_ID) ? *(int *)(p + P_FALLBACK_ID)
                                               : 10;
    }
    *(int *)(p + P_WEAPON_ID) = weaponId;

    entry = g_weaponClasses + weaponId * 128;
    if (playerHasWeaponUpgradeBit_Metropolis(p, weaponId)) {
        entry = g_weaponClasses + *(signed char *)(entry + 33) * 128;
    }

    moby = (unsigned char *)makeWeaponMoby(p, *(short *)(entry + 4), 255);
    if (moby == 0) {
        goto tail;
    }
    *(void **)(moby + 184) = *(void **)(p + P_MOBY);
    if (p[P_IS_LOCAL] == 0) {
        moby[98] = 0;
    }

    *(void **)(p + P_PRIMARY_MOBY) = moby;
    *(int *)(p + P_SLOT_STATE) = 2;
    p[P_ANIM_FLAG] = 0;

    elapsed = g_frameCounter
              - (int)decodeStep5(g_obfStoreF, 193, p + P_SPAWN_STAMP + weaponId);
    if (elapsed >= 0) {
        entry = g_weaponClasses + weaponId * 128;
        if (playerHasWeaponUpgradeBit_Metropolis(p, weaponId)) {
            entry = g_weaponClasses + *(signed char *)(entry + 33) * 128;
        }
        frames = (int)(1.0f / *(const float *)(entry + 40) * 60.0f);

        if (frames < elapsed) {
            *(int *)(p + P_RELOAD_LEFT) = 0;
        } else {
            entry = g_weaponClasses + weaponId * 128;
            if (playerHasWeaponUpgradeBit_Metropolis(p, weaponId)) {
                entry = g_weaponClasses + *(signed char *)(entry + 33) * 128;
            }
            frames = (int)(1.0f / *(const float *)(entry + 40) * 60.0f);
            *(float *)(p + P_RELOAD_LEFT) =
                (float)(frames - elapsed) * 0.016666668f;
        }
    }

    p[P_ATTACH_LATCH] = 0;
    if (p[P_IS_LOCAL] != 0) {
        p[P_LOCAL_BLOCK] = 0;
        *(short *)(p + P_HUD_BLOCK) = 0;
    }

    entry = g_weaponClasses + weaponId * 128;
    if (playerHasWeaponUpgradeBit_Metropolis(p, weaponId)) {
        entry = g_weaponClasses + *(signed char *)(entry + 33) * 128;
    }
    if (*(short *)(entry + 30) != 0
        && (unsigned short)decodeDiv(g_obfStoreB, 209,
                                     p + P_GUARDED_AMMO + weaponId) == 0) {
        p[P_ANIM_FLAG] = 255;
    }

    if (weaponId == 10) {
        *(int *)(moby + 144) = *(int *)p;
        *(int *)(p + P_SLOT_STATE) = 2;
        *(int *)(p + P_SPAWN_MODE) = 128;
        mobyAnimBlendToSequence_Metropolis(moby, 1, 0, 1);
    } else {
        *(int *)(p + P_SPAWN_MODE) = 32;
    }

    weaponId = *(int *)(p + P_WEAPON_ID);
    entry = g_weaponClasses + weaponId * 128;
    if (playerHasWeaponUpgradeBit_Metropolis(p, weaponId)) {
        entry = g_weaponClasses + *(signed char *)(entry + 33) * 128;
    }
    encodeA3Div(p + P_LAYER_FLAGS, entry[11]);

tail:
    if (*(void **)(p + P_PENDING_KILL) != 0) {
        vaMobyDeleteFunc_Metropolis(*(void **)(p + P_PENDING_KILL));
        *(void **)(p + P_PENDING_KILL) = 0;
    }
    if (*(void **)(p + P_SECOND_MOBY) != 0) {
        return;
    }

    weaponId = *(int *)(p + P_AUX_ID);
    if (weaponId == 0) {
        return;
    }
    *(int *)(p + P_AUX_WEAPON) = weaponId;

    entry = g_weaponClasses + weaponId * 128;
    if (playerHasWeaponUpgradeBit_Metropolis(p, weaponId)) {
        entry = g_weaponClasses + *(signed char *)(entry + 33) * 128;
    }
    moby = (unsigned char *)makeWeaponMoby(p, *(short *)(entry + 4), 128);
    if (moby != 0) {
        *(int *)(moby + 100) = 0;
        *(void **)(p + P_SECOND_MOBY) = moby;
        *(int *)(p + P_AUX_STATE) = 2;
    }

    weaponId = *(int *)(p + P_AUX_WEAPON);
    entry = g_weaponClasses + weaponId * 128;
    if (playerHasWeaponUpgradeBit_Metropolis(p, weaponId)) {
        entry = g_weaponClasses + *(signed char *)(entry + 33) * 128;
    }
    moby = (unsigned char *)makeWeaponMoby(p, *(short *)(entry + 6), 128);
    if (moby != 0) {
        *(int *)(moby + 100) = 0;
        *(void **)(p + P_THIRD_MOBY) = moby;
        *(int *)(p + P_AUX_STATE) = 2;
    }
}
