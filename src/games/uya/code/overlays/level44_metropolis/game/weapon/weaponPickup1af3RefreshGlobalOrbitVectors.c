/* shelf-compile-profile: opt_stack_nosplit */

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