/* The 0x1af3 linked pickup visual, its orbit vectors, and the respawn fallback
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int playerProbeNearestActiveCollisionVolume_Metropolis(const float *point, int mask);
extern void vecRotateAroundAxis_Metropolis(float radians, float *dst, const float *src,
                                           const float *axis);
extern void vecNormalizeToLength_Metropolis(float length, float *dst, const float *src);
extern void vaDeletePart_Metropolis(void *part);
extern void vaMobyDeleteFunc_Metropolis(void *moby);
extern void *vaMobyCreateFunc_Metropolis(int oClass, int pvarBytes);
extern int weaponAvailabilityIsWeaponEnabled_Metropolis(int weaponId);

extern float g_orbitVectors[4][4];      /* 0x249790 */
extern float g_orbitAxes[4][4];         /* 0x2497d0 */
extern void *g_activePickupVisual;      /* 0x249780 */
extern int g_respawnWeaponOrder[8];     /* 0x246210 */

#define MOBY_POSITION   0x0010
#define MOBY_STATE      0x0020
#define MOBY_UPDATE_DIST 0x0030
#define MOBY_MODE_BITS  0x0034
#define MOBY_PVAR       0x0068
#define MOBY_COLL_DATA  0x0090
#define MOBY_PPARENT    0x00B8

#define PVAR_PARTS      0x0030   /* four particle handles */
#define PVAR_VARIANT    0x0043

/* weaponPickup1af3PlayerAnchorPassesProbe  15 instructions
 * contract : (const float *anchor) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE RETURN VALUE IS A SIGN TEST SPELLED `nor` THEN `slti`
 *
 *     nor  $2, $0, $2      -- $2 = ~probeResult
 *     slti $2, $2, 0       -- $2 = (~probeResult < 0)
 *
 * `~x < 0` is `x >= 0`, so the function returns whether the probe found nothing blocking.
 * Two instructions for a non-negativity test that `slt $2, $2, $0` plus `xori` would also
 * express -- and Ghidra drops the return entirely, typing the function `void`. The tail is
 * unambiguous in the disassembly.
 *
 * ## The anchor is copied as a full quad and then partly overwritten
 *
 * `lq`/`sq` moves all sixteen bytes, then `swc1 $f0, 12($29)` replaces the w component with
 * 1.0. Copying twelve bytes and writing the fourth separately would be fewer bytes; the
 * emitted form copies sixteen.
 */
int weaponPickup1af3PlayerAnchorPassesProbe_Metropolis(const float *anchor)
{
    float point[4];

    *(long long *)&point[0] = *(long long *)&anchor[0];
    *(long long *)&point[2] = *(long long *)&anchor[2];
    point[3] = 1.0f;

    return playerProbeNearestActiveCollisionVolume_Metropolis(point, 0) >= 0;
}

/* weaponPickup1af3RefreshGlobalOrbitVectors  32 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Advances four orbit vectors by a fixed angle each frame, each around its own axis.
 *
 * ## THE ANGLE ARRIVES IN AN INTEGER REGISTER
 *
 * `0x3d8efa35` -- 0.0698 radians, four degrees -- is passed as a raw word, not through
 * `$f12`. Independent confirmation of the ABI finding from batch 65: past the leading float
 * arguments, floats travel in the integer registers as bit patterns.
 *
 * ## The loop counts down from 3 and the guard is `-1 <`, so it runs four times
 *
 * `iVar1 = 3` then `while (-1 < iVar1)` after the decrement: 3, 2, 1, 0. Reading it as a
 * three-iteration loop drops the last orbit vector.
 *
 * ## Each vector is renormalised to 0.25, not to 1
 *
 * So the orbit radius is baked into the vector rather than applied at draw time, and the
 * rotate-then-normalise pair keeps it from drifting.
 */
void weaponPickup1af3RefreshGlobalOrbitVectors_Metropolis(void)
{
    float *out = &g_orbitVectors[0][0];
    const float *axis = &g_orbitAxes[0][0];
    int i = 3;

    do {
        vecRotateAroundAxis_Metropolis(0.069813170f, out, out, axis);
        axis += 4;
        i--;
        vecNormalizeToLength_Metropolis(0.25f, out, out);
        out += 4;
    } while (i > -1);
}

/* weaponPickup1af3CleanupOrDelete  32 instructions
 * contract : (unsigned char *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Frees the visual's four particles, then either parks or deletes the moby.
 *
 * ## THE SINGLETON CHECK DECIDES BETWEEN PARK AND DELETE
 *
 * If this moby is the one `0x249780` points at, it is put into state 4 and kept. Anything
 * else is deleted outright. So one 0x1af3 visual is privileged -- presumably the one the
 * local player is looking at -- and the global is never cleared here, so the parked moby
 * stays claimed.
 *
 * ## Same countdown shape as the orbit refresh, same four iterations
 *
 * `iVar2 = 3`, decrement, `while (-1 < iVar2)`. The two functions in this file that walk
 * four-element arrays both use it.
 *
 * ## Each handle is null-checked before the free and cleared after
 *
 * Not a blind loop over four slots -- a partially populated array is expected.
 */
void weaponPickup1af3CleanupOrDelete_Metropolis(unsigned char *moby)
{
    void **parts = (void **)(*(unsigned char **)(moby + MOBY_PVAR) + PVAR_PARTS);
    int i = 3;

    do {
        i--;
        if (*parts != 0) {
            vaDeletePart_Metropolis(*parts);
            *parts = 0;
        }
        parts++;
    } while (i > -1);

    if (g_activePickupVisual == moby) {
        moby[MOBY_STATE] = 4;
    } else {
        vaMobyDeleteFunc_Metropolis(moby);
    }
}

/* weaponPickupCreateLinkedOClass1af3Visual  33 instructions
 * contract : (unsigned char *pickupMoby, int variant) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE GUARD IS A SIGNED TEST ON AN UNSIGNED FIELD
 *
 * `(char)pickupMoby->state < 0` -- the state byte is compared as *signed*, so states
 * `0x80..0xff` decline. That is the same range the pickup teardown code treats as
 * `STATE_DELETED` (0xfe) and `STATE_INACTIVE` (0xfd), reached here by a sign test rather
 * than two equality checks. Cheaper, and it also covers every other high state.
 *
 * ## Collision data is explicitly nulled on a freshly created moby
 *
 * `visualMoby->collData = 0` right after creation, so `vaMobyCreateFunc` leaves it set --
 * presumably from the class. The visual is decorative and must not collide.
 */
void *weaponPickupCreateLinkedOClass1af3Visual_Metropolis(unsigned char *pickupMoby,
                                                          int variant)
{
    unsigned char *visual;

    if ((signed char)pickupMoby[MOBY_STATE] < 0) {
        return 0;
    }

    visual = (unsigned char *)vaMobyCreateFunc_Metropolis(0x1AF3, 0x80);
    if (visual != 0) {
        visual[MOBY_UPDATE_DIST] = 0x40;
        visual[MOBY_STATE] = 0;
        *(void **)(visual + MOBY_PPARENT) = pickupMoby;
        (*(unsigned char **)(visual + MOBY_PVAR))[PVAR_VARIANT] = (unsigned char)variant;
        *(void **)(visual + MOBY_COLL_DATA) = 0;
        *(unsigned short *)(visual + MOBY_MODE_BITS) |= 0x41;
        *(long long *)(visual + MOBY_POSITION) =
            *(long long *)(pickupMoby + MOBY_POSITION);
        *(long long *)(visual + MOBY_POSITION + 8) =
            *(long long *)(pickupMoby + MOBY_POSITION + 8);
    }
    return visual;
}

/* weaponSelectFirstEnabledRespawnFallback  43 instructions
 * contract : (void) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Returns the first weapon in a fixed priority order that the match setup has enabled, or 10
 * -- the wrench -- if none is.
 *
 * ## THE PRIORITY TABLE IS COPIED ONTO THE STACK BEFORE BEING SCANNED
 *
 * Thirty-two bytes moved from `0x246210` into four stack doublewords, then walked by
 * pointer. Nothing writes the copy, so scanning the global directly would be equivalent.
 * The copy is emitted and must be reproduced.
 *
 * ## The bound check comes first, so an all-disabled setup returns 10 without a call
 *
 * `if (7 < i) return 10;` is at the top of the loop rather than after it, which is why the
 * fallback constant appears once in the emitted code and not twice.
 */
int weaponSelectFirstEnabledRespawnFallback_Metropolis(void)
{
    int order[8];
    int *cursor = order;
    int i = 0;

    *(long long *)&order[0] = *(long long *)&g_respawnWeaponOrder[0];
    *(long long *)&order[2] = *(long long *)&g_respawnWeaponOrder[2];
    *(long long *)&order[4] = *(long long *)&g_respawnWeaponOrder[4];
    *(long long *)&order[6] = *(long long *)&g_respawnWeaponOrder[6];

    for (;;) {
        if (i > 7) {
            return 10;
        }
        if (weaponAvailabilityIsWeaponEnabled_Metropolis(*cursor)) {
            return *cursor;
        }
        cursor++;
        i++;
    }
}
