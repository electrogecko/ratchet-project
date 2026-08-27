/* Standalone effect creators whose update partners require VU/COP2
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"
#include <string.h>

extern void *vaMobyCreateFunc_Metropolis(int oClass, int pvarBytes);       /* 0x46a400 */
extern void mobySetColorRgb_Metropolis(void *moby, int r, int g, int b);   /* 0x46c8c0 */
extern float randomFloatRange_Metropolis(float lo, float hi);              /* 0x474788 */
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(void *moby);      /* 0x46d628 */
extern void mobyCopyCurrentPlayerMobyLightState_Metropolis(void *moby);    /* 0x47a278 */

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

#define MOBY_POSITION       0x0010
#define MOBY_STATE          0x0020
#define MOBY_OPACITY        0x0023
#define MOBY_SCALE          0x002C
#define MOBY_UPDATE_DIST    0x0030
#define MOBY_DRAWN          0x0031
#define MOBY_DRAW_DIST      0x0032
#define MOBY_MODE_BITS      0x0034
#define MOBY_PVAR           0x0068
#define MOBY_SUBSTATE       0x00BC

/* effectOClass007aCreate  376 bytes / 94 instructions
 * contract : (const Vec4 *position, const Vec4 *vector, short lifetime, int mode,
 *             int substateFlag, int pvarWord24) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : pvar `+0x20` is initialized only for input mode 2; other modes retain whatever
 *            allocator/template state was present there
 *
 * ## SIX INTEGER ARGUMENTS, NOT FOUR
 *
 * Ghidra exposes `$4..$7` but loses `$8` (shifted left into substate bit 1) and `$9` (stored at
 * pvar `+0x24`).  The common epilogue returns the created moby or null in `$2`, another return
 * that the export types void.
 *
 * ## INPUT MODE 2 IS COLLAPSED TO MODE 1 WITH A SEPARATE LATCH
 *
 * Mode 2 writes one to pvar `+0x20`, then becomes mode 1 for the stored substate.  Mode zero is
 * the only arm that randomizes scale by `[0.5,0.75]`; modes one and two preserve allocator scale.
 * The final scale is copied to pvar `+0x1c` in all cases.
 *
 * ## BOTH RANDOM PHASE STEPS USE THE SAME SIX-TO-TWELVE-DEGREE RANGE
 *
 * Pvar floats `+0x10/+0x14` independently sample pi/30 through pi/15.  The caller lifetime is
 * truncated into both shorts `+0x18/+0x1a`, while the full `$9` word is stored separately.
 */
void *effectOClass007aCreate_Metropolis(
    const Vec4 *position, const Vec4 *vector, short lifetime, int mode,
    int substateFlag, int pvarWord24)
{
    unsigned char *moby = (unsigned char *)vaMobyCreateFunc_Metropolis(0x007A, 0x80);
    unsigned char *pvars;

    if (moby == 0) {
        return 0;
    }

    pvars = *(unsigned char **)(moby + MOBY_PVAR);
    moby[MOBY_UPDATE_DIST] = 0xFF;
    *(unsigned short *)(moby + MOBY_DRAW_DIST) = 0x00FF;
    moby[MOBY_DRAWN] = 1;
    moby[MOBY_OPACITY] = 0x80;
    *(int *)(pvars + 0x24) = pvarWord24;
    mobySetColorRgb_Metropolis(moby, 0x7F, 0x7F, 0x7F);

    *(Vec4 *)(moby + MOBY_POSITION) = *position;
    *(Vec4 *)(pvars + 0x00) = *vector;
    *(float *)(pvars + 0x10) = randomFloatRange_Metropolis(0.104719765f, 0.20943953f);
    *(float *)(pvars + 0x14) = randomFloatRange_Metropolis(0.104719765f, 0.20943953f);
    *(short *)(pvars + 0x1A) = lifetime;
    *(short *)(pvars + 0x18) = lifetime;

    if (mode == 2) {
        mode = 1;
        *(int *)(pvars + 0x20) = 1;
    }
    if (mode == 0) {
        *(float *)(moby + MOBY_SCALE) *= randomFloatRange_Metropolis(0.5f, 0.75f);
    }

    *(float *)(pvars + 0x1C) = *(float *)(moby + MOBY_SCALE);
    moby[MOBY_SUBSTATE] = (unsigned char)(mode | (substateFlag << 1));
    mobyRefreshTransformBoundsAndGrid_Metropolis(moby);
    return moby;
}

/* effectOClass027fCreate  460 bytes / 115 instructions
 * contract : (const unsigned char *config, const Vec4 *position, int pvarWord20,
 *             const Vec4 *vectorOverride) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : config fields are copied as an opaque 74-byte format because its VU update owns
 *            their meanings; offsets and widths below are exact
 *
 * ## NULL OVERRIDE SELECTS CONFIG VECTOR ZERO
 *
 * Pvar `+0x00` receives the optional vector override, or config `+0x00` when null.  Position is
 * independent and always comes from `$5`.  The created moby/null is explicitly maintained in
 * `$2` at the common epilogue despite Ghidra's void return.
 *
 * ## THE CONFIG COPY IS DELIBERATELY NONCONTIGUOUS
 *
 * Config `+0x10..+0x3b` maps contiguously to pvar `+0x24..+0x4f`, but later bytes are transposed:
 * config `+0x3d..+0x3f,+0x48` become pvar `+0x68..+0x6b`; four halfwords at `+0x40..+0x46`
 * become `+0x6c..+0x72`; byte `+0x49` goes backward to pvar `+0x1c`.  Pvar `+0x64` is set to -1.
 * Retail performs scalar byte/word loads; `memcpy` here only groups the two contiguous regions.
 */
void *effectOClass027fCreate_Metropolis(
    const unsigned char *config, const Vec4 *position, int pvarWord20,
    const Vec4 *vectorOverride)
{
    unsigned char *moby = (unsigned char *)vaMobyCreateFunc_Metropolis(0x027F, 0x80);
    unsigned char *pvars;

    if (moby == 0) {
        return 0;
    }

    moby[MOBY_UPDATE_DIST] = 0xFF;
    moby[MOBY_DRAWN] = 1;
    *(unsigned short *)(moby + MOBY_MODE_BITS) |= 0x0001;
    moby[MOBY_STATE] = 0;
    moby[MOBY_SUBSTATE] = 0;
    pvars = *(unsigned char **)(moby + MOBY_PVAR);
    *(Vec4 *)(moby + MOBY_POSITION) = *position;
    *(Vec4 *)(pvars + 0x00) = vectorOverride != 0 ? *vectorOverride : *(const Vec4 *)config;
    *(int *)(pvars + 0x20) = pvarWord20;
    *(unsigned short *)(moby + MOBY_DRAW_DIST) = config[0x3C];

    memcpy(pvars + 0x24, config + 0x10, 0x2C); /* through config +0x3b */
    pvars[0x68] = config[0x3D];
    pvars[0x69] = config[0x3E];
    pvars[0x6A] = config[0x3F];
    pvars[0x6B] = config[0x48];
    *(unsigned short *)(pvars + 0x6C) = *(const unsigned short *)(config + 0x40);
    *(unsigned short *)(pvars + 0x6E) = *(const unsigned short *)(config + 0x42);
    *(unsigned short *)(pvars + 0x70) = *(const unsigned short *)(config + 0x44);
    *(unsigned short *)(pvars + 0x72) = *(const unsigned short *)(config + 0x46);
    *(int *)(pvars + 0x64) = -1;
    pvars[0x1C] = config[0x49];

    mobyRefreshTransformBoundsAndGrid_Metropolis(moby);
    mobyCopyCurrentPlayerMobyLightState_Metropolis(moby);
    return moby;
}

/* effectOClass03efCreate  256 bytes / 64 instructions
 * contract : (const Vec4 *position, unsigned char substate) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## EACH XYZ COMPONENT MUST BE IN THE CLOSED RANGE 2..1021
 *
 * Any ordinary component below 2 or above 1021 replaces the entire position with
 * `(10,10,10,0)`.  Equality at either boundary is accepted.  IEEE unordered comparisons are
 * false, so a NaN component also passes the gate and the caller vector is copied unchanged.
 *
 * ## THE BRANCH-LIKELY COPY RUNS ONLY FOR A VALID VECTOR
 *
 * The final Z upper-bound test uses `bc1fl`; its 128-bit load is annulled on failure.  This is
 * why the default arm never speculatively reads the caller vector.  The common epilogue returns
 * the new moby or null, and both visible callers consume that return.
 */
void *effectOClass03efCreate_Metropolis(const Vec4 *position, unsigned char substate)
{
    unsigned char *moby = (unsigned char *)vaMobyCreateFunc_Metropolis(0x03EF, 0x80);

    if (moby == 0) {
        return 0;
    }

    moby[MOBY_UPDATE_DIST] = 0xFF;
    *(unsigned short *)(moby + MOBY_MODE_BITS) |= 0x0041;
    if (position->x < 2.0f || position->x > 1021.0f
        || position->y < 2.0f || position->y > 1021.0f
        || position->z < 2.0f || position->z > 1021.0f) {
        *(Vec4 *)(moby + MOBY_POSITION) = (Vec4){10.0f, 10.0f, 10.0f, 0.0f};
    } else {
        *(Vec4 *)(moby + MOBY_POSITION) = *position;
    }
    moby[MOBY_SUBSTATE] = substate;
    return moby;
}
