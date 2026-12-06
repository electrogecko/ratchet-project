/* Moby effect motion dispatch (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void mobySpawnCollisionProbeA_Metropolis(Moby *m, void *pts, int count);
extern void mobySpawnCollisionProbeB_Metropolis(Moby *m, void *pts);
extern void mobySpawnRandomScatterProbe_Metropolis(Moby *m, void *pts, int count,
                                                   unsigned int seed, int a, int b);
extern void mobyEmitType47ParticlesFromSurfaceSamples_Metropolis(
        Moby *m, void *pts, int count, unsigned int seed,
        int a, int b, int c, int d, float scale, int stack0);
extern int mobyUpdateEffectMotionStandard_Metropolis(Moby *m, void *fx);
extern int mobyUpdateEffectMotionAlternate_Metropolis(Moby *m, void *fx);

/* The same global mobyAttitudeShouldEmitLimitEffect consults to choose between a
 * distance and a height test. Here it picks between two motion updaters, so it is a
 * mode switch read by at least two unrelated subsystems. Still unnamed. */
extern int g_mobyEffectAlternateMode;   /* %gp_rel 0x1d72ac */

#define FX_KIND      0x18   /* 1..4, cleared when the result carries bit 1 */
#define FX_COUNT     0x19
#define FX_MOTION    0x1A
#define FX_POINTS    0x80

/* mobyUpdateEffectMotionAndDamagePulse  85 instructions
 * contract : (Moby *m, void *fx) -> int, the motion updater's result
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the four spawn helpers are all declined (VU/COP2), so they are called
 *            as externs and their arguments are reproduced positionally without
 *            types. The constant 0x4F804020 is passed to two of them and is left
 *            bare -- as a float it is about 4.3e9, which is not a plausible scale,
 *            so it is more likely a packed seed or mask.
 *
 * A four-way dispatch on the effect kind at +0x18, followed by a motion update.
 *
 * ## The kind byte is re-read after every spawn
 *
 * Each arm reloads +0x18 before the next comparison rather than testing a cached
 * value, so a spawn helper that changes the kind redirects the remaining arms.
 * Written as sequential `if`s rather than a switch for exactly that reason -- a
 * switch would read the byte once and is not equivalent.
 *
 * ## Bit 1 of the result clears the kind
 *
 * The motion updater's return value is tested for bit 1, and if set the kind byte
 * is zeroed -- so the updater can retire the effect by its return value alone. The
 * store sits in a branch-likely delay slot, so it happens only on that path.
 *
 * The motion update itself only runs when +0x1a is in 0..2; anything else, including
 * negative, skips it and returns zero.
 */
int mobyUpdateEffectMotionAndDamagePulse_Metropolis(Moby *m, void *fx)
{
    unsigned char *f = (unsigned char *)fx;
    int result = 0;

    if (f[FX_KIND] == 1 && f[FX_COUNT] != 0) {
        mobySpawnCollisionProbeA_Metropolis(m, f + FX_POINTS, f[FX_COUNT]);
    }
    if (f[FX_KIND] == 2 && f[FX_COUNT] != 0) {
        mobyEmitType47ParticlesFromSurfaceSamples_Metropolis(
            m, f + FX_POINTS, f[FX_COUNT], 0x4F804020u, 0xA, 0x10, 0x5E, 0,
            1.2f, 0);
    }
    if (f[FX_KIND] == 3 && f[FX_COUNT] != 0) {
        mobySpawnRandomScatterProbe_Metropolis(m, f + FX_POINTS, f[FX_COUNT],
                                               0x4F804020u, 2, 3);
    }
    if (f[FX_KIND] == 4) {
        mobySpawnCollisionProbeB_Metropolis(m, f + FX_POINTS);
    }

    if ((signed char)f[FX_MOTION] >= 0 && f[FX_MOTION] < 3) {
        result = (g_mobyEffectAlternateMode != 0)
               ? mobyUpdateEffectMotionAlternate_Metropolis(m, fx)
               : mobyUpdateEffectMotionStandard_Metropolis(m, fx);
    }

    if (result & 2) {
        f[FX_KIND] = 0;
    }
    return result;
}

extern int terrainInstanceFindNearestInGroup_Metropolis(Moby *m, int group);
extern int terrainInstanceFindNearestFallbackAnyGroup_Metropolis(Moby *m, int group);
extern unsigned char *g_terrainInstanceStates;   /* 0x249064, stride 0x20 */
extern unsigned char *g_terrainGroupStates[];    /* 0x2490b8 */
extern int *g_terrainGroupCount;                 /* 0x2412a0 */

#define TERRAIN_STRIDE   0x20
#define TERRAIN_FLAGS    0x1E
#define TERRAIN_VALUE    0x10
#define TERRAIN_DIRTY    0x04

/* mobyTerrainInstanceMarkNearestDirty  62 instructions
 * contract : (Moby *m, int group) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Marks the terrain instance nearest this moby dirty, preferring the caller's group
 * and falling back to any group. Both the dirty bit and the 0x7f80 value are then
 * mirrored into every other group's copy of the same instance.
 *
 * ## The two mirrors are separate passes, not one
 *
 * The flags byte is propagated in its own loop, then the value word is written to
 * group 0 and propagated in a second loop, with the group count **re-read from
 * memory** between them. Merging the two into a single pass would be the obvious
 * simplification and would change what a concurrent group-count change observes.
 *
 * The flags mirror copies group 0's byte wholesale rather than OR-ing the dirty
 * bit, so any other bits set on group 0 are propagated too. That is why the OR
 * happens once, before the loop.
 *
 * 0x7f80 is the same halfword mobyTerrainInstancePlaceOnce writes to the same
 * offset, so placing and dirtying share the value. It is left bare in both.
 */
void mobyTerrainInstanceMarkNearestDirty_Metropolis(Moby *m, int group)
{
    int index = terrainInstanceFindNearestInGroup_Metropolis(m, group);
    unsigned int off;
    int g;

    if (index == -1) {
        index = terrainInstanceFindNearestFallbackAnyGroup_Metropolis(m, group);
    }
    if (index < 0) {
        return;
    }
    off = (unsigned int)index * TERRAIN_STRIDE;

    g_terrainInstanceStates[off + TERRAIN_FLAGS] |= TERRAIN_DIRTY;

    for (g = 1; g < *g_terrainGroupCount; g++) {
        g_terrainGroupStates[g][off + TERRAIN_FLAGS] =
            g_terrainInstanceStates[off + TERRAIN_FLAGS];
    }

    *(unsigned short *)(g_terrainInstanceStates + off + TERRAIN_VALUE) = 0x7F80;

    for (g = 1; g < *g_terrainGroupCount; g++) {
        *(unsigned short *)(g_terrainGroupStates[g] + off + TERRAIN_VALUE) = 0x7F80;
    }
}
