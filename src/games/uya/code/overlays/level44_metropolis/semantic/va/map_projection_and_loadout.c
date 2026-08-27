/* World-to-minimap projection, random loadout, and two distinctive particle functions
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void *vaAllocPart_Metropolis(int type);
extern void vaDeletePart_Metropolis(void *part);
extern int vaFastDecTimeShort_Metropolis(short *timer);
extern int randomNext_Metropolis(void);
extern int randomIntMod_Metropolis(int modulus);
extern int weaponAvailabilityIsWeaponEnabled_Metropolis(int weaponId);
extern int weaponSelectFirstEnabledRespawnFallback_Metropolis(void);
extern void vaGiveWeaponFunc_Metropolis(void *playerField, int weaponId, int flags);
extern int vaEquipWeaponFunc_Metropolis(void *context, unsigned int weaponBit);

extern int g_mapBoundsSelector;      /* 0x24145c */
extern float g_mapBounds[];          /* 0x3b7820, 0x20 bytes per entry */
extern int g_loadoutWeaponList[8];   /* 0x246230 */
extern float g_particleLoadFactor;   /* 0x2481c8 */
extern unsigned char *g_partType10TexTable;  /* 0x293018 */

#define PART_FLAGS1   0x01
#define PART_TEXFRAME 0x02
#define PART_BLEND    0x03
#define PART_COLOR    0x04
#define PART_SEED     0x08
#define PART_RENDER   0x09
#define PART_LIFETIME 0x0A
#define PART_HEIGHT   0x0C

/* vaWorldSpaceToMapSpaceFromPosition  76 instructions
 * contract : (const float *world, float *outU, float *outV) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE BOUNDS TABLE IS SELECTED BY `clock % 10` CLAMPED TO 6 -- SO ENTRY 0 IS FOUR TIMES
 * ## AS LIKELY
 *
 *     i = g_mapBoundsSelector % 10;
 *     if (i > 6) i = 0;
 *
 * Ten possible values folded onto seven entries, with 7, 8 and 9 all landing on 0. If the
 * selector is a frame counter the map would jitter between regions; more likely it is a level
 * or region id and the modulus is defensive. Either way the fold is not uniform and must be
 * reproduced.
 *
 * ## The two bounds vectors are 16 bytes apart within a 32-byte entry
 *
 * `entry + 0x00` holds the minimum corner and `entry + 0x10` the maximum, each read as a
 * quad but only `x` and `y` used.
 *
 * ## THE V AXIS IS FLIPPED, WRITTEN AS TWO 0.35 TERMS
 *
 *     v = (0.35 - v * 0.7) + 0.35;
 *
 * That is `0.7 * (1 - v)`, but the constant is materialised twice and the expression is left
 * unfolded. Collapsing it changes the emitted code. The U axis gets a plain `* 0.8`.
 *
 * ## The offsets are not round numbers
 *
 * `+0.099999994` and `+0.16999999` -- the nearest floats to 0.1 and 0.17. Together with the
 * 0.8 and 0.7 scales these map the world rectangle into a smaller inset region of the minimap
 * quad.
 *
 * ## Both outputs are clamped high-then-low
 *
 * `if (v > 1) v = 1; if (v < 0) v = 0;` in that order for each. A NaN would pass both tests
 * unchanged.
 */
void vaWorldSpaceToMapSpaceFromPosition_Metropolis(const float *world, float *outU,
                                                   float *outV)
{
    const float *lo;
    const float *hi;
    int i;

    i = g_mapBoundsSelector % 10;
    if (i > 6) {
        i = 0;
    }
    lo = &g_mapBounds[i * 8];
    hi = &g_mapBounds[i * 8 + 4];

    *outU = (world[0] - lo[0]) / (hi[0] - lo[0]);
    *outV = (world[1] - lo[1]) / (hi[1] - lo[1]);

    *outU = *outU * 0.8f;
    *outV = (0.35f - *outV * 0.7f) + 0.35f;
    *outU = *outU + 0.099999994f;
    *outV = *outV + 0.16999999f;

    if (*outU > 1.0f) {
        *outU = 1.0f;
    }
    if (*outU < 0.0f) {
        *outU = 0.0f;
    }
    if (*outV > 1.0f) {
        *outV = 1.0f;
    }
    if (*outV < 0.0f) {
        *outV = 0.0f;
    }
}

/* vaGiveMeRandomWeaponsFunc  94 instructions
 * contract : (unsigned char *player, int wanted) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Shuffles a fixed eight-weapon list and grants the first `wanted` enabled entries.
 *
 * ## THE SHUFFLE IS BIASED ON PURPOSE: THE FIRST THREE SWAPS EXCLUDE THE FRONT
 *
 *     for (i = 0; i < 3 + randomIntMod(4); i++) {
 *         r = (i < 3) ? randomIntMod(5) + 3 : randomIntMod(8);
 *         swap(list[i], list[r]);
 *     }
 *
 * The first three iterations draw only from indices 3..7, so the three weapons that start at
 * the front cannot swap among themselves -- they are guaranteed to be replaced by something
 * from the back half. Later iterations draw from the whole list.
 *
 * The loop count is 3 to 6, so indices 6 and 7 are often never used as a swap *source*.
 *
 * ## WEAPON 1 IS ALWAYS EQUIPPED IF IT IS GRANTED
 *
 *     if (granted == 0)      equip(w);        -- the first one, whatever it is
 *     else if (w == 1)       equip(w);        -- and weapon 1, wherever it lands
 *
 * So the equipped weapon is the first granted *unless* weapon 1 appears later in the list, in
 * which case it wins. A special case for one id, written as a second arm of the same `if`.
 *
 * ## The disabled-weapon scan and the grant counter advance independently
 *
 * `iVar1` walks all eight list slots; `iVar5` counts only successful grants and is what stops
 * the loop at `wanted`. A list where fewer than `wanted` weapons are enabled simply runs out.
 *
 * ## The fallback grants exactly one weapon and equips it
 *
 * `if (granted == 0)` after the loop calls `weaponSelectFirstEnabledRespawnFallback`, which
 * returns 10 -- the wrench -- when nothing at all is enabled.
 */
void vaGiveMeRandomWeaponsFunc_Metropolis(unsigned char *player, int wanted)
{
    int *list = g_loadoutWeaponList;
    int swaps;
    int granted = 0;
    int i;

    swaps = randomIntMod_Metropolis(4) + 3;
    for (i = 0; i < swaps; i++) {
        int saved = list[i];
        int r;

        if (i < 3) {
            r = randomIntMod_Metropolis(5) + 3;
        } else {
            r = randomIntMod_Metropolis(8);
        }
        list[i] = list[r];
        list[r] = saved;
    }

    for (i = 0; i < 8; i++) {
        if (weaponAvailabilityIsWeaponEnabled_Metropolis(list[i])) {
            vaGiveWeaponFunc_Metropolis(player + 0x1A40, list[i], 1);
            if (granted == 0) {
                vaEquipWeaponFunc_Metropolis(player + 0x1A40, list[i]);
            } else if (list[i] == 1) {
                vaEquipWeaponFunc_Metropolis(player + 0x1A40, list[i]);
            }
            granted++;
            if (granted == wanted) {
                break;
            }
        }
    }

    if (granted == 0) {
        int fallback = weaponSelectFirstEnabledRespawnFallback_Metropolis();

        vaGiveWeaponFunc_Metropolis(player + 0x1A40, fallback, 1);
        vaEquipWeaponFunc_Metropolis(player + 0x1A40, fallback);
    }
}

/* vaPartType12UpdatePulsingAlphaScroll  90 instructions
 * contract : (unsigned char *part) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE ALPHA PING-PONGS: THE RATE IS NEGATED AT THE TOP OF THE RANGE
 *
 *     alpha += rate * 0.013;
 *     ... if (alpha >= 0.22) { rate = -rate; alpha += -rate * 0.013; }
 *
 * The second addition uses the **already negated** rate, so it applies the same step twice in
 * the same frame at the turning point -- once up, once down. The particle dies when the alpha
 * comes back down through zero, so the ceiling is a bounce and the floor is fatal.
 *
 * The ceiling of 0.22 means the alpha never exceeds about 56 of 255.
 *
 * ## THE TEXTURE SCROLL WRAPS BY SUBTRACTION, NOT BY MODULO
 *
 *     u += 0.012; if (u > 1.0) u -= 1.0;
 *
 * One subtraction, so a step that overshoots by more than 1.0 would not wrap -- safe only
 * because the step is fixed and small.
 *
 * ## The height climbs by 8190 per frame
 *
 * Against the particle world scale of 210000 that is about a twenty-fifth of the range each
 * frame, so these rise out of the scene in roughly 25 frames regardless of their timer.
 *
 * ## The z position drifts down by a constant while the height climbs
 *
 * `+0x18 -= 0.02` -- in the *world* scale, where the cube is 1024 wide. Two different axes in
 * two different units in one function.
 */
void vaPartType12UpdatePulsingAlphaScroll_Metropolis(unsigned char *part)
{
    float alpha;
    float scroll;

    alpha = *(float *)(part + 0x24) + *(float *)(part + 0x2C) * 0.013f;
    *(float *)(part + 0x24) = alpha;

    if (alpha <= 0.0f
        || vaFastDecTimeShort_Metropolis((short *)(part + PART_LIFETIME)) != 0) {
        vaDeletePart_Metropolis(part);
        return;
    }

    if (*(float *)(part + 0x24) >= 0.22f) {
        float rate = *(float *)(part + 0x2C);

        *(float *)(part + 0x2C) = -rate;
        *(float *)(part + 0x24) = *(float *)(part + 0x24) + -rate * 0.013f;
    }
    *(float *)(part + PART_HEIGHT) = *(float *)(part + PART_HEIGHT) + 8190.0f;

    *(unsigned int *)(part + PART_COLOR) =
        (*(unsigned int *)(part + PART_COLOR) & 0xFFFFFF)
        | (unsigned int)((int)(*(float *)(part + 0x24) * 255.0f) << 24);

    scroll = *(float *)(part + 0x28) + 0.012f;
    *(float *)(part + 0x28) = scroll;
    if (scroll > 1.0f) {
        *(float *)(part + 0x28) = scroll - 1.0f;
    }

    *(float *)(part + 0x18) = *(float *)(part + 0x18) - 0.02f;
    part[PART_SEED] = (unsigned char)(int)(*(float *)(part + 0x28) * 255.0f);
}

/* vaPartType10TrySpawnDistanceFadeMove  104 instructions
 * contract : (float height, const float *from, const float *to, unsigned int color,
 *             unsigned int endColor, int lifetime, int texIndex) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the lifetime and texture index arrive in `$t0`/`$t1`
 *
 * ## A THREE-STEP PROBABILISTIC DECLINE LADDER ON A GLOBAL LOAD FACTOR
 *
 *     load > 0.90 && randomIntMod(3) == 0  -> decline   (1 in 3)
 *     load > 0.95 && randomIntMod(2) == 0  -> decline   (1 in 2)
 *     load > 1.00 && randomIntMod(1) == 0  -> decline   (always)
 *
 * The three tests are cumulative, so at a load just over 0.95 a particle survives with
 * probability `2/3 * 1/2 = 1/3`. **Above 1.0 it never spawns**: `randomIntMod(1)` can only
 * return 0, so the third arm is an unconditional decline dressed as a coin flip.
 *
 * This is the counterpart to the moby-slot ladder in `weapon/hit_feedback_and_burst.c` --
 * that one steps the *count* down, this one drops particles stochastically.
 *
 * ## The texture index has a wrap-to-zero at exactly 3
 *
 * `frame = (texIndex == 3) ? table[0] : table[texIndex]` -- only 3 wraps, so the table has
 * three entries and the caller may pass one past the end.
 *
 * ## `+0x2c` is the source z minus a half
 *
 * `*(float *)(from + 8) - 0.5` -- the only field derived from the position rather than copied,
 * and it reads through the *quad* that was already stored, not the parameter.
 */
void vaPartType10TrySpawnDistanceFadeMove_Metropolis(float height, const float *from,
                                                     const float *to, unsigned int color,
                                                     unsigned int endColor, int lifetime,
                                                     int texIndex)
{
    unsigned char *part;
    unsigned char *frame;

    if (lifetime == 0) {
        return;
    }
    if (g_particleLoadFactor > 0.9f && randomIntMod_Metropolis(3) == 0) {
        return;
    }
    if (g_particleLoadFactor > 0.95f && randomIntMod_Metropolis(2) == 0) {
        return;
    }
    if (g_particleLoadFactor > 1.0f && randomIntMod_Metropolis(1) == 0) {
        return;
    }

    part = (unsigned char *)vaAllocPart_Metropolis(0x10);
    if (part == 0) {
        return;
    }

    *(unsigned int *)(part + PART_COLOR) = color;
    part[PART_FLAGS1] = 0;
    *(float *)(part + PART_HEIGHT) = height;
    part[PART_BLEND] = 0x44;
    part[PART_RENDER] = 0x44;
    *(long long *)(part + 0x10) = *(long long *)&from[0];
    *(long long *)(part + 0x18) = *(long long *)&from[2];
    part[PART_SEED] = (unsigned char)randomNext_Metropolis();

    frame = g_partType10TexTable + texIndex;
    if (texIndex == 3) {
        frame = g_partType10TexTable;
    }
    *(short *)(part + PART_LIFETIME) = (short)lifetime;
    part[PART_TEXFRAME] = *frame;

    *(short *)(part + 0x38) = (short)lifetime;
    *(float *)(part + 0x3C) = height;
    *(unsigned int *)(part + 0x30) = color;
    *(unsigned int *)(part + 0x34) = endColor;
    *(short *)(part + 0x3A) = (short)texIndex;
    *(long long *)(part + 0x20) = *(long long *)&to[0];
    *(long long *)(part + 0x28) = *(long long *)&to[2];
    *(float *)(part + 0x2C) = *(float *)(part + 0x18) - 0.5f;
}
