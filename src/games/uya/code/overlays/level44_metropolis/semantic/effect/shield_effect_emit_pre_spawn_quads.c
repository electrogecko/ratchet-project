/* Shield pre-spawn moving-quad emitter.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

extern float g_shieldPreSpawnVelocityScale; /* 0x2479e4 */
extern float g_shieldParticleScaleMin;      /* 0x2479e8 */
extern float g_shieldParticleScaleMax;      /* 0x2479ec */
extern int g_shieldBaseBlue;                /* 0x2479f0 */
extern int g_shieldBaseGreen;               /* 0x2479f4 */
extern int g_shieldBaseRed;                 /* 0x2479f8 */
extern int g_shieldBaseAlpha;               /* 0x2479fc */
extern float g_effectLoadFraction;           /* 0x2481cc */

extern float randomFloatRange_Metropolis(float minimum, float maximum);
extern float randomAngleRadians_Metropolis(void);
extern int randomIntMod_Metropolis(int modulus);
extern int randomIntRangeInclusive_Metropolis(int minimum, int maximum);
extern void vecFromSphericalAngles_Metropolis(
    float radius, float azimuth, float elevation, float *out);
extern Moby *sharedParticle1a50Create_Metropolis(
    float scale, float sharedScale,
    const float *position, const float *velocity,
    int lifetime, int variant, int enabled, unsigned int color,
    const unsigned int *parameters, int zeroMode, int age, int maxAge);

#define SEP_I32(base, offset) \
    (*(int *)((unsigned char *)(base) + (offset)))
#define SEP_F32(base, offset) \
    (*(float *)((unsigned char *)(base) + (offset)))
#define SEP_PTR(base, offset) \
    (*(unsigned char **)((unsigned char *)(base) + (offset)))

static unsigned int shieldPackScaledColor(
    int alpha, int red, int green, int blue, float scale)
{
    return ((unsigned int)(int)((float)alpha * scale) << 24) |
           ((unsigned int)(int)((float)red * scale) << 16) |
           ((unsigned int)(int)((float)green * scale) << 8) |
           (unsigned int)(int)((float)blue * scale);
}

/* shieldEffectEmitPreSpawnQuads_Metropolis  333 instructions
 * contract : emit one randomized oClass-1a50 shield quad with a four-step
 *            palette and optionally replace its RGB from the owner palette
 * confidence: high
 *                    ldl/ldr/sdl/sdr doubleword transfers
 * matchable: NO -- retail repacks the four color words with unaligned
 *                    ldl/ldr/sdl/sdr doubleword transfers
 * risks    : the state pointer at source +0x68 and optional palette count/base
 *            at +0x38/+0x3c are trusted; a non-null palette base implies count
 */
void shieldEffectEmitPreSpawnQuads_Metropolis(void *source)
{
    unsigned char *state = SEP_PTR(source, 0x68);
    unsigned int colors[4];
    float velocity[4];
    float radius;
    float azimuth;
    float elevation;
    int variant = 0;
    int enabled = 0;
    int lifetime;
    Moby *particle;

    radius = randomFloatRange_Metropolis(10.0f, 20.0f) *
             (1.0f / 60.0f) * g_shieldPreSpawnVelocityScale;
    azimuth = randomAngleRadians_Metropolis();
    elevation = randomFloatRange_Metropolis(0.43633232f, 0.78539819f);
    vecFromSphericalAngles_Metropolis(radius, azimuth, elevation, velocity);

    colors[0] = shieldPackScaledColor(
        g_shieldBaseAlpha, g_shieldBaseRed,
        g_shieldBaseGreen, g_shieldBaseBlue, 1.0f);
    colors[1] = shieldPackScaledColor(
        g_shieldBaseAlpha, g_shieldBaseRed,
        g_shieldBaseGreen, g_shieldBaseBlue, 0.75f);
    colors[2] = shieldPackScaledColor(
        g_shieldBaseAlpha, g_shieldBaseRed,
        g_shieldBaseGreen, g_shieldBaseBlue, 0.5f);
    colors[3] = shieldPackScaledColor(
        g_shieldBaseAlpha, g_shieldBaseRed,
        g_shieldBaseGreen, g_shieldBaseBlue, 0.25f);

    if (SEP_PTR(state, 0x3C) != 0) {
        unsigned char *rgb = SEP_PTR(state, 0x3C) +
            randomIntMod_Metropolis(SEP_I32(state, 0x38)) * 4;
        int blue = rgb[0];
        int green = rgb[1];
        int red = rgb[2];

        colors[0] = shieldPackScaledColor(
            g_shieldBaseAlpha, red, green, blue, 1.0f);
        colors[1] = shieldPackScaledColor(
            g_shieldBaseAlpha, red, green, blue, 0.75f);
        colors[2] = shieldPackScaledColor(
            g_shieldBaseAlpha, red, green, blue, 0.5f);
        colors[3] = shieldPackScaledColor(
            g_shieldBaseAlpha, red, green, blue, 0.25f);
    }

    if (randomIntMod_Metropolis(3) != 0 && g_effectLoadFraction < 0.8f) {
        variant = 2;
        enabled = 1;
    }
    lifetime = randomIntRangeInclusive_Metropolis(120, 150);
    particle = sharedParticle1a50Create_Metropolis(
        1.0f, 14.6f, (float *)(state + 0x10), velocity,
        lifetime, variant, enabled, 0, colors, 0, 50, 120);
    if (particle != 0) {
        float scale = randomFloatRange_Metropolis(
            g_shieldParticleScaleMin, g_shieldParticleScaleMax);
        unsigned char *pvars = SEP_PTR(particle, 0x24);

        SEP_F32(particle, 0x2C) = SEP_F32(pvars, 0x24) * scale;
    }
}
