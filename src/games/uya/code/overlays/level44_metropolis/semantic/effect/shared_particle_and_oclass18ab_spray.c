/* Shared oClass-1A50 particle construction and oClass-18AB spray emission.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

extern Moby *vaMobyCreateFunc_Metropolis(int oClass, int pvarSize);
extern void memCopy_Metropolis(void *destination, const void *source, int size);
extern void mobySetColorRgb_Metropolis(
    Moby *moby, int red, int green, int blue);
extern float randomFloatRange_Metropolis(float minimum, float maximum);
extern int randomIntMod_Metropolis(int modulus);
extern float randomAngleRadians_Metropolis(void);
extern float randomSignedFloatRange_Metropolis(
    float minimumMagnitude, float maximumMagnitude);
extern void vecFromSphericalAngles_Metropolis(
    float radius, float azimuth, float elevation, float *out);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(Moby *moby);
extern void *vaPartType35SpawnTwoPhaseScaleFade_Metropolis(
    float heightA, float heightB, float rate,
    const float *position, short lifetime, unsigned int color,
    int seedMode, int flag, const unsigned int *extra, int scaleInt);

typedef struct SharedParticleQword {
    unsigned int word[4];
} SharedParticleQword;

#define SP_I32(base, offset) \
    (*(int *)((unsigned char *)(base) + (offset)))
#define SP_U32(base, offset) \
    (*(unsigned int *)((unsigned char *)(base) + (offset)))
#define SP_F32(base, offset) \
    (*(float *)((unsigned char *)(base) + (offset)))
#define SP_I16(base, offset) \
    (*(short *)((unsigned char *)(base) + (offset)))
#define SP_U16(base, offset) \
    (*(unsigned short *)((unsigned char *)(base) + (offset)))
#define SP_U8(base, offset) \
    (*(unsigned char *)((unsigned char *)(base) + (offset)))

static void sharedParticleCopyQword(void *destination, const void *source)
{
    *(SharedParticleQword *)destination =
        *(const SharedParticleQword *)source;
}

/* sharedParticle1a50Create_Metropolis  130 instructions
 * contract : allocate and initialize an oClass-1a50 moving visual particle
 *            from scale, pose, lifetime, palette, mode, and age parameters
 * confidence: high
 * matchable: NO -- mechanical retail classes: sq-lq-callee-saved-frame; evidence: `lq` and `sq` — YES for data movement, NO for the register frame
 * risks    : twelve effective inputs span f12/f13, a0-a3, t0-t3, and two
 *            caller-stack halfwords; allocation is the only null guard
 *
 * ## THE FULL INPUT ORDER IS NOW RECOVERED
 * `(scale, sharedScale, position, velocity, lifetime, variant, enabled, color,
 * parameterQuad, zeroMode, age, maxAge)`. Position becomes moby +0x10 and
 * velocity pVar +0x00. Lifetime is duplicated at +0x18/+0x1a; age/maxAge are
 * truncated into +0x3c/+0x3e. enabled/zeroMode occupy +0x34/+0x38.
 *
 * ## A NULL PARAMETER QUAD SELECTS FOUR BUILT-IN COLORS
 * Defaults at +0x20..+0x2c are 2fffffff/2f808080/2fc0c0c0/2f404040;
 * otherwise exactly 16 bytes are copied. Variant +0x30 is randomized modulo
 * three only when input variant equals three.
 *
 * Moby scale is multiplied by input scale. PVar shorts +0x1c/+0x1e receive
 * unconditional truncations of `moby.scale*128` and `sharedScale*128` (Ghidra's
 * FCSR-selected ROUND/FLOOR is false). Rotation speeds +0x10/+0x14 are sampled
 * independently from 6 to 12 degrees, and moby +0x78 receives the color word.
 */
Moby *sharedParticle1a50Create_Metropolis(
    float scale, float sharedScale,
    const float *position, const float *velocity,
    int lifetime, int variant, int enabled, unsigned int color,
    const unsigned int *parameters, int zeroMode, int age, int maxAge)
{
    Moby *moby = vaMobyCreateFunc_Metropolis(0x1A50, 0x80);
    unsigned char *pvars;

    if (moby == 0) {
        return 0;
    }

    pvars = (unsigned char *)moby->pVar;
    SP_U8(moby, 0x30) = 0xFF;
    *(unsigned short *)((unsigned char *)moby + 0x32) = 0x00FF;
    moby->drawn = 1;
    moby->opacity = 0x80;
    SP_I32(pvars, 0x34) = enabled;
    SP_I32(pvars, 0x38) = zeroMode;
    moby->scale *= scale;
    SP_I16(pvars, 0x3C) = (short)age;
    SP_I16(pvars, 0x3E) = (short)maxAge;

    if (parameters == 0) {
        SP_U32(pvars, 0x20) = 0x2FFFFFFFu;
        SP_U32(pvars, 0x24) = 0x2F808080u;
        SP_U32(pvars, 0x28) = 0x2FC0C0C0u;
        SP_U32(pvars, 0x2C) = 0x2F404040u;
    } else {
        memCopy_Metropolis(pvars + 0x20, parameters, 0x10);
    }

    mobySetColorRgb_Metropolis(moby, 0x7F, 0x7F, 0x7F);
    sharedParticleCopyQword(moby->position, position);
    sharedParticleCopyQword(pvars + 0x00, velocity);
    SP_F32(pvars, 0x10) = randomFloatRange_Metropolis(
        0.104719765f, 0.20943953f);
    SP_F32(pvars, 0x14) = randomFloatRange_Metropolis(
        0.104719765f, 0.20943953f);
    SP_I16(pvars, 0x18) = (short)lifetime;
    SP_I16(pvars, 0x1A) = (short)lifetime;
    SP_I32(pvars, 0x30) = variant;
    if (variant == 3) {
        SP_I32(pvars, 0x30) = randomIntMod_Metropolis(3);
    }
    SP_I16(pvars, 0x1C) = (short)(int)(moby->scale * 128.0f);
    SP_I16(pvars, 0x1E) = (short)(int)(sharedScale * 128.0f);
    SP_U32(moby, 0x78) = color;
    mobyRefreshTransformBoundsAndGrid_Metropolis(moby);
    return moby;
}

/* oClass18abEmitParticleSpray_Metropolis  123 instructions
 * contract : for each requested emission, mutate source xyz by random jitter
 *            and spawn paired type-35 scale/fade particles
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the type-35 spawner uses f12-f14/a0-a3/t0-t2; the source position
 *            is intentionally modified in place and accumulates across iterations
 *
 * ## GHIDRA INVENTED TWO EXTRA PARAMETERS
 * The real signature is `(float *position, int count)`. Each iteration samples
 * base scale 0.1..2, sign +/-1 from random `%2`, random azimuth, elevation
 * 20..88 degrees, and radius 0.05..0.1. It then adds three independent signed
 * jitters of magnitude 0..0.15 directly to caller xyz. The pre-jitter stack copy
 * shown by Ghidra is dead; only the spherical vector at stack +0 feeds `extra`.
 *
 * The first particle uses heights `base*0.1/base`, color 7f207f7f, seed zero,
 * and sign flag. The second uses `base*0.07/base*0.7`, color 7f7f7f7f, seed one,
 * and the negated sign. Both use lifetime 30, rate 0.003, and scaleInt zero.
 */
void oClass18abEmitParticleSpray_Metropolis(float *position, int count)
{
    while (count > 0) {
        float extra[4];
        float baseScale = randomFloatRange_Metropolis(0.1f, 2.0f);
        int sign = randomIntMod_Metropolis(2) != 0 ? 1 : -1;
        float azimuth = randomAngleRadians_Metropolis();
        float elevation = randomFloatRange_Metropolis(
            0.34906584f, 1.5358897f);
        float radius = randomFloatRange_Metropolis(0.05f, 0.1f);

        --count;
        vecFromSphericalAngles_Metropolis(
            radius, azimuth, elevation, extra);
        position[0] += randomSignedFloatRange_Metropolis(0.0f, 0.15f);
        position[1] += randomSignedFloatRange_Metropolis(0.0f, 0.15f);
        position[2] += randomSignedFloatRange_Metropolis(0.0f, 0.15f);

        vaPartType35SpawnTwoPhaseScaleFade_Metropolis(
            baseScale * 0.1f, baseScale, 0.003f,
            position, 30, 0x7F207F7Fu, 0, sign, (unsigned int *)extra, 0);
        vaPartType35SpawnTwoPhaseScaleFade_Metropolis(
            baseScale * 0.07f, baseScale * 0.7f, 0.003f,
            position, 30, 0x7F7F7F7Fu, 1, -sign, (unsigned int *)extra, 0);
    }
}
