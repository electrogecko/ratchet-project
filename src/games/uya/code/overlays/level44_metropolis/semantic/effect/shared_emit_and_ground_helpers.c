/* Shared target-list emission, impact burst, and ground-clearance helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"
#include <string.h>

extern float vaFastArcTan_Metropolis(float x, float y);                       /* 0x452570 */
extern float vaFastCosf_Metropolis(float angle);                              /* 0x4524a8 */
extern float vaFastSinf_Metropolis(float angle);                              /* 0x4524c0 */
extern void metropolisRecoveredDirectCall_00476590(void *target, void *payload); /* 0x476590 */
extern float randomFloatRange_Metropolis(float lo, float hi);                 /* 0x474788 */
extern int randomIntMod_Metropolis(int modulus);                              /* 0x474710 */
extern int randomIntRangeInclusive_Metropolis(int lo, int hi);                /* 0x474740 */
extern void vaPartType0bSpawn_Metropolis(
    const float *position, const float *zeroVector, int colorA, int colorB,
    int rangeA, int rangeB, int zeroA, int zeroB, float intensity, float speed); /* 0x48b830 */
extern void *effectOClass0070Create_Metropolis(
    void *source, const float *position, const float *vector, int lifetime,
    int red, int green, int blue, int opacity, float scale);                  /* 0x3bc408 */
extern void *effectOClass027fCreate_Metropolis(
    const void *config, const float *position, int word20, const float *override); /* 0x3bd1c0 */
extern void vaSoundMobyPlayFunc_Metropolis(int sound, int flags, void *moby); /* 0x4b78b0 */
extern void effectMotionOffsetAlongAxis_Metropolis(
    const float *input, float *output, const float *reference, float amount); /* 0x47ed30 */
extern int vaCollLineFix_Metropolis(const float *from, const float *to,
                                    int flags, void *ignore, int mode);        /* 0x441b10 */
extern float vecDistance_Metropolis(const float *a, const float *b);          /* 0x452068 */

extern unsigned char g_impactColorTableA[24]; /* 0x2433b8 */
extern unsigned char g_impactColorTableB[24]; /* 0x2433d0 */
extern unsigned char g_impact027fConfig[];    /* 0x3b6f90 */
extern int g_effectMotionGroundMode;          /* 0x242b3c */
extern int g_effectMotionUsePointAnchor;      /* 0x242b40 */
extern float g_effectMotionGroundAnchor[4];   /* 0x2482d0 */
extern float g_vaCollLineHitPosition[4];      /* 0x25ba20 */

typedef struct Vec4 { float x, y, z, w; } Vec4;

#define MOBY_STATE  0x0020
#define MOBY_OCLASS 0x00AA

/* effectEmitTowardMobyTargetList  348 bytes / 87 instructions
 * contract : (void *source, const Vec4 *origin, void *const *targets, int count,
 *             void *skipTarget, int word, unsigned char byteA, unsigned char byteB,
 *             int trailingWord, float payloadFloat, float speed, float verticalSpeed) -> void
 * confidence: high
 * matchable: NO -- full 128-bit saved-register frame and overlapping payload writes
 * risks    : payload field meanings belong to the recovered callee
 *
 * ## TWELVE INPUTS, NOT GHIDRA'S SIX
 *
 * `$4..$11`, one stack word, and `$f12..$f14` are all live. Exactly `count` list entries are
 * consumed; a pointer equal to skipTarget suppresses emission but still consumes an iteration.
 * Yaw is `atan2(target.x-origin.x,target.y-origin.y)` and produces horizontal velocity scaled by
 * `$f13`; `$f14` supplies Z.
 *
 * ## THE PAYLOAD DELIBERATELY OVERLAPS WORD, BYTE, AND HALFWORD FIELDS
 *
 * Source pointer, source oClass, two copies of `$9`, bytes `$10/$11`, `$f12`, the caller stack
 * word, and constant `0x45afdf66` are written around the velocity. Scalar writes and offsets are
 * preserved below rather than represented as a naturally aligned struct.
 */
void effectEmitTowardMobyTargetList_Metropolis(
    void *source, const Vec4 *origin, void *const *targets, int count,
    void *skipTarget, int word, unsigned char byteA, unsigned char byteB,
    int trailingWord, float payloadFloat, float speed, float verticalSpeed)
{
    int i;
    for (i = 0; i < count; i++) {
        unsigned char payload[44] = {0};
        void *target = targets[i];
        float yaw;
        if (target == skipTarget) continue;
        yaw = vaFastArcTan_Metropolis(
            *(float *)((unsigned char *)target + 0x10) - origin->x,
            *(float *)((unsigned char *)target + 0x14) - origin->y);
        *(float *)(payload + 0x00) = vaFastCosf_Metropolis(yaw) * speed;
        *(float *)(payload + 0x04) = vaFastSinf_Metropolis(yaw) * speed;
        *(float *)(payload + 0x08) = verticalSpeed;
        *(unsigned int *)(payload + 0x0C) = 0x45AFDF66;
        *(unsigned int *)(payload + 0x10) = (unsigned int)source;
        *(int *)(payload + 0x14) = word;
        payload[0x18] = byteA;
        payload[0x19] = byteB;
        *(unsigned short *)(payload + 0x1A) = *(unsigned short *)((unsigned char *)source + MOBY_OCLASS);
        *(float *)(payload + 0x1C) = payloadFloat;
        *(int *)(payload + 0x20) = word;
        *(int *)(payload + 0x28) = trailingWord;
        metropolisRecoveredDirectCall_00476590(target, payload);
    }
}

/* effectEmitImpactParticleAndDecalBurst  704 bytes / 176 instructions
 * contract : (void *moby, const Vec4 *position, int sound, float intensity,
 *             float decalSize) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : two unaligned 24-byte global color tables are copied to stack every iteration
 *
 * ## THREE PARTICLES, TWO 0070 CHILDREN, AND AN OPTIONAL 027f DECAL
 *
 * The loop runs exactly three times. Each type-0b spawn gets intensity*400000, random speed
 * `random(8,10)/60`, independently selected words from two six-entry tables, and two independent
 * inclusive integer ranges. If moby is nonnull, two nine-argument 0070 creators use distinct
 * scale/lifetime/color presets; sound requires a live moby state and sound != -1.
 *
 * Nonzero decalSize creates 027f. Positive values become XYZ config size directly; zero skips;
 * negative and NaN values select 13 because retail tests `0 < decalSize` after `!= 0`.
 */
void effectEmitImpactParticleAndDecalBurst_Metropolis(
    void *mobyPtr, const Vec4 *position, int sound, float intensity, float decalSize)
{
    Vec4 zero = {0.0f, 0.0f, 0.0f, 0.0f};
    unsigned int colorsA[6], colorsB[6];
    int i;
    for (i = 0; i < 3; i++) {
        float speed = randomFloatRange_Metropolis(8.0f, 10.0f) * 0.016666668f;
        int colorA, colorB, rangeA, rangeB;
        memcpy(colorsA, g_impactColorTableA, 24);
        memcpy(colorsB, g_impactColorTableB, 24);
        colorA = colorsA[randomIntMod_Metropolis(6)];
        colorB = colorsB[randomIntMod_Metropolis(6)];
        rangeA = randomIntRangeInclusive_Metropolis(15, 20);
        rangeB = randomIntRangeInclusive_Metropolis(25, 30);
        vaPartType0bSpawn_Metropolis((const float *)position, (float *)&zero,
            colorA, colorB, rangeA, rangeB, 0, 0,
            intensity * 400000.0f, speed);
    }
    if (mobyPtr != 0) {
        unsigned char *moby = (unsigned char *)mobyPtr;
        effectOClass0070Create_Metropolis(moby, (const float *)position, (float *)&zero,
                                           20, 127, 64, 0, 48, intensity * 4.0f);
        effectOClass0070Create_Metropolis(moby, (const float *)position, (float *)&zero,
                                           29, 96, 32, 0, 32, intensity * 3.0f);
        if (moby[MOBY_STATE] != 0xFE && moby[MOBY_STATE] != 0xFD && sound != -1)
            vaSoundMobyPlayFunc_Metropolis(sound, 0, moby);
    }
    if (decalSize != 0.0f) {
        float size = 0.0f < decalSize ? decalSize : 13.0f;
        *(float *)(g_impact027fConfig + 0x20) = size;
        *(float *)(g_impact027fConfig + 0x24) = size;
        *(float *)(g_impact027fConfig + 0x28) = size;
        effectOClass027fCreate_Metropolis(g_impact027fConfig, (const float *)position, 0, 0);
    }
}

/* effectMotionMeasureGroundClearanceAtPoint  464 bytes / 116 instructions
 * contract : (const Vec4 *point, void *ignoreMoby, Vec4 *outHit) -> float
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : return meaning changes between the two global modes
 *
 * ## NORMAL MODE RETURNS VERTICAL CLEARANCE
 *
 * It traces from point Z+0.5 to the same XY with Z=0.01. Hit returns point.z-hit.z and optional
 * hit position; miss returns point.z and copies the input point.
 *
 * ## ALTERNATE MODE RETURNS A SIGNED PATH DISTANCE
 *
 * The anchor starts at global 0x2482d0, or from point offset -10 along the configured axis. The
 * line starts at point offset -0.5 and ends at the anchor. Miss returns point-to-anchor distance.
 * Hit returns point-to-hit distance, negated when point-to-anchor is shorter than hit-to-anchor.
 */
float effectMotionMeasureGroundClearanceAtPoint_Metropolis(
    const Vec4 *point, void *ignoreMoby, Vec4 *outHit)
{
    Vec4 start, end, anchor;
    float distance;
    if (g_effectMotionGroundMode == 0) {
        start = *point; start.z += 0.5f;
        end = *point; end.z = 0.01f;
        if (vaCollLineFix_Metropolis((float *)&start, (float *)&end, 2, ignoreMoby, 0) != 0) {
            if (outHit != 0) *outHit = *(Vec4 *)g_vaCollLineHitPosition;
            return point->z - g_vaCollLineHitPosition[2];
        }
        if (outHit != 0) *outHit = *point;
        return point->z;
    }

    anchor = *(Vec4 *)g_effectMotionGroundAnchor;
    if (g_effectMotionUsePointAnchor != 0) {
        anchor = *point;
        effectMotionOffsetAlongAxis_Metropolis((float *)&anchor, (float *)&anchor,
                                                (float *)&anchor, -10.0f);
    }
    effectMotionOffsetAlongAxis_Metropolis((const float *)point, (float *)&start,
                                            (const float *)point, -0.5f);
    distance = vecDistance_Metropolis((const float *)point, (float *)&anchor);
    if (vaCollLineFix_Metropolis((float *)&start, (float *)&anchor, 2, ignoreMoby, 0) == 0) {
        if (outHit != 0) *outHit = *point;
        return distance;
    }
    if (outHit != 0) *outHit = *(Vec4 *)g_vaCollLineHitPosition;
    {
        float toHit = vecDistance_Metropolis((const float *)point, g_vaCollLineHitPosition);
        float hitToAnchor = vecDistance_Metropolis(g_vaCollLineHitPosition, (float *)&anchor);
        return distance < hitToAnchor ? -toHit : toHit;
    }
}
