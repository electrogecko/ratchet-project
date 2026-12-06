/* OClass 0ea7 effect creation and fade-overlay callback
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void *vaMobyCreateFunc_Metropolis(int oClass, int pvarBytes);               /* 0x46a400 */
extern float vecLength_Metropolis(const float *v);                                 /* 0x451ff0 */
extern float vecLength3_Metropolis(const float *v);                                /* 0x452020 */
extern float vaFastArcTan_Metropolis(float x, float y);                            /* 0x452570 */
extern float angleAddWrapPi_Metropolis(float angle, float delta);                  /* 0x452f08 */
extern void matrixFromEuler3x3_Metropolis(void *matrix, const float *rotation);    /* 0x452718 */
extern float randomFloatRange_Metropolis(float lo, float hi);                     /* 0x474788 */
extern void vaPartType35SpawnTwoPhaseScaleFade_Metropolis(
    const float *position, int kind, int color, int mode, int life,
    const float *anchor, int zero, float scaleA, float scaleB, float scaleC);       /* 0x491de8 */
extern void vaSoundMobyPlayFunc_Metropolis(int sound, int flags, void *moby);      /* 0x4b78b0 */
extern void vaVU0_addGSRegister_Metropolis(int reg, int value);                    /* 0x4c1548 */
extern void renderDrawSolidRect_Metropolis(int x0, int y0, int x1, int y1,
                                            unsigned int color);                   /* 0x44c990 */
extern void effectOClass0ea7DrawEffectTexVariant_Metropolis(
    const float *position, int texture, int mode,
    float scale, float alpha, float f14, float f15, float f16);                    /* 0x3efca0 */

extern float g_effectDefaultAnchor[4]; /* 0x242ab0 */
extern float g_effect0ea7ColorA0;      /* 0x24710c */
extern float g_effect0ea7ColorA1;      /* 0x247110 */
extern float g_effect0ea7ColorB0;      /* 0x247114 */
extern float g_effect0ea7ColorB1;      /* 0x247118 */
extern short g_effectFadeRectY1;       /* 0x228850 */
extern short g_effectFadeRectY0;       /* 0x228852 */

typedef struct Vec4 { float x, y, z, w; } Vec4;

#define MOBY_POSITION    0x0010
#define MOBY_STATE       0x0020
#define MOBY_OPACITY     0x0023
#define MOBY_SCALE       0x002C
#define MOBY_UPDATE_DIST 0x0030
#define MOBY_DRAWN       0x0031
#define MOBY_DRAW_DIST   0x0032
#define MOBY_MODE_BITS   0x0034
#define MOBY_LIGHTS      0x0038
#define MOBY_PVAR        0x0068
#define MOBY_ROT_MATRIX  0x00C0
#define MOBY_ROTATION    0x00F0

/* effectOClass0ea7Create  680 bytes / 170 instructions
 * contract : (void *parent, const Vec4 *direction, const Vec4 *position,
 *             int word2c, int word30, unsigned char byte34, int variant,
 *             float pvarFloat14) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : pvar color words are stored through float-typed export fields but used as raw words
 *
 * ## EIGHT INPUTS AND A RETURN, NOT GHIDRA'S FIVE-ARGUMENT VOID
 *
 * Integer lanes `$4..$10` carry parent, direction, position, two words, one byte and variant;
 * `$f12` supplies pvar `+0x14`. The new moby/null is explicitly returned in `$2`.
 *
 * ## ORIENTATION USES TWO ATAN2 CALLS
 *
 * Z rotation is `atan2(direction.x,direction.y) + pi/2`. X rotation is
 * `-atan2(vecLength3(direction),direction.z)`. Ghidra drops both second arguments and the pi/2
 * delta. Pvar `+0x38/+0x3c` receive negative/positive 0.8 times full vector length.
 *
 * ## VARIANT ONE SELECTS A DISTINCT COLOR TRIPLE
 *
 * Variant 1 stores globals B0/B1/B0 at pvar `+0x40/+0x44/+0x48`; every other integer, including
 * zero and values above one, stores A0/A1/`0x80803010`. The variant itself remains at `+0x4c`.
 */
void *effectOClass0ea7Create_Metropolis(
    void *parentPtr, const Vec4 *direction, const Vec4 *position,
    int word2c, int word30, unsigned char byte34, int variant, float pvarFloat14)
{
    unsigned char *parent = (unsigned char *)parentPtr;
    unsigned char *moby = (unsigned char *)vaMobyCreateFunc_Metropolis(0x0EA7, 0x80);
    unsigned char *pvars;
    float length, randomScale;

    if (moby == 0) return 0;
    moby[MOBY_DRAWN] = 1;
    moby[MOBY_UPDATE_DIST] = 0xFF;
    *(unsigned short *)(moby + MOBY_DRAW_DIST) = 0x00FF;
    moby[MOBY_STATE] = 0;
    pvars = *(unsigned char **)(moby + MOBY_PVAR);
    *(unsigned long long *)(moby + MOBY_LIGHTS) = *(unsigned long long *)(parent + MOBY_LIGHTS);
    *(Vec4 *)(moby + MOBY_POSITION) = *position;
    *(Vec4 *)(pvars + 0x00) = *direction;
    *(void **)(pvars + 0x10) = parent;
    *(float *)(pvars + 0x14) = pvarFloat14;
    *(float *)(pvars + 0x20) = 0.15f;
    *(unsigned short *)(moby + MOBY_MODE_BITS) |= 0x0208;
    *(int *)(pvars + 0x2C) = word2c;
    *(int *)(pvars + 0x30) = word30;
    pvars[0x34] = byte34;

    length = vecLength_Metropolis((const float *)direction);
    *(float *)(pvars + 0x38) = -(length * 0.8f);
    *(float *)(pvars + 0x3C) = length * 0.8f;
    *(float *)(moby + MOBY_ROTATION + 8) = angleAddWrapPi_Metropolis(
        vaFastArcTan_Metropolis(direction->x, direction->y), 1.5707964f);
    *(float *)(moby + MOBY_ROTATION) = -vaFastArcTan_Metropolis(
        vecLength3_Metropolis((const float *)direction), direction->z);
    matrixFromEuler3x3_Metropolis(moby + MOBY_ROT_MATRIX, (float *)(moby + MOBY_ROTATION));

    moby[MOBY_OPACITY] = 0x80;
    *(unsigned short *)(moby + MOBY_MODE_BITS) |= 0x0100;
    *(float *)(moby + MOBY_SCALE) = 0.0725f;
    *(float *)(pvars + 0x24) = 0.0f;
    randomScale = randomFloatRange_Metropolis(1.5f, 3.0f);
    if (variant == 1) {
        *(float *)(pvars + 0x40) = g_effect0ea7ColorB0;
        *(float *)(pvars + 0x44) = g_effect0ea7ColorB1;
        *(float *)(pvars + 0x48) = g_effect0ea7ColorB0;
    } else {
        *(float *)(pvars + 0x40) = g_effect0ea7ColorA0;
        *(float *)(pvars + 0x44) = g_effect0ea7ColorA1;
        *(unsigned int *)(pvars + 0x48) = 0x80803010;
    }
    *(int *)(pvars + 0x4C) = variant;

    vaPartType35SpawnTwoPhaseScaleFade_Metropolis((float *)(moby + MOBY_POSITION),
        15, *(int *)(pvars + 0x48), 0, 10, g_effectDefaultAnchor, 0,
        randomScale * 0.3f, randomScale, 0.0f);
    vaPartType35SpawnTwoPhaseScaleFade_Metropolis((float *)(moby + MOBY_POSITION),
        15, -1, 1, -10, g_effectDefaultAnchor, 0,
        randomScale * 0.04f, randomScale * 0.4f, 0.0f);
    vaSoundMobyPlayFunc_Metropolis(0, 0, moby);
    return moby;
}

/* effectOClass0ea7DrawFadeOverlayCallback  380 bytes / 95 instructions
 * contract : (void *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * A solid overlay appears only during the final two ticks, when short `+0x04` is nonzero and
 * word `+0x1c` is enabled. Effect texture scale interpolates during remaining-time values below
 * ten, or during current-timer values 46..49. The latter factors are 0.1..0.4, not a fade to one.
 * All five float lanes of the VU variant call are preserved; Ghidra prints only two.
 */
void effectOClass0ea7DrawFadeOverlayCallback_Metropolis(void *mobyPtr)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *pvars = *(unsigned char **)(moby + MOBY_PVAR);
    short current = *(short *)(pvars + 0x00);
    short end = *(short *)(pvars + 0x02);
    int remaining = (int)end - (int)current;
    float lo = *(float *)(pvars + 0x08);
    float hi = *(float *)(pvars + 0x0C);
    float scale;

    if (remaining < 2 && *(short *)(pvars + 0x04) != 0
        && *(int *)(pvars + 0x1C) != 0) {
        vaVU0_addGSRegister_Metropolis(0x42, 0x48);
        renderDrawSolidRect_Metropolis(0, g_effectFadeRectY0, 0,
                                       g_effectFadeRectY1, 0x80808080);
    }
    if (*(int *)(pvars + 0x18) == 0) return;

    if (remaining < 10) {
        scale = lo + (hi - lo) * ((float)remaining / 10.0f);
    } else if ((unsigned short)(current - 46) < 4) {
        scale = lo + (hi - lo) * ((float)(current - 45) / 10.0f);
    } else {
        return;
    }
    effectOClass0ea7DrawEffectTexVariant_Metropolis(
        (float *)(moby + MOBY_POSITION), 0x3B, 0,
        scale, 0.5f, 0.0f, 0.0f, 0.0f);
}
