/* Radial effect-strip construction and drawing
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"
#include <math.h>

extern float g_funcRadialStripPositions_Metropolis[22][3]; /* 0x25b480 */
extern unsigned int g_funcRadialStripColors_Metropolis[22]; /* 0x25b588 */
extern float g_funcRadialStripUvs_Metropolis[22][2];        /* 0x25b5e0 */
extern float g_funcRadialStripShapeX_Metropolis[11];        /* 0x242920 */
extern float g_funcRadialStripShapeY_Metropolis[11];        /* 0x242950 */
extern unsigned int g_funcRadialStripSpecialMask_Metropolis; /* 0x245d30 */

extern void vaVU0_addGSRegister_Metropolis(
    unsigned int reg, unsigned long long value);
extern unsigned long long vaGetEffectTex_Metropolis(int textureId);
extern void vaDrawStripInit_Metropolis(void);
extern float vaFastSinf_Metropolis(float angle);
extern float vaFastCosf_Metropolis(float angle);
extern unsigned int vaColorLerpFunc_Metropolis(
    float t, unsigned int first, unsigned int second);
extern void vecTransformByMatrix4_Metropolis(
    float output[4], const float input[4], const void *matrix);
extern void vaFastDrawStrip_Metropolis(
    unsigned int count, const void *positions,
    const unsigned int *colors, const void *uvs);

static void funcFillRadialStripParity(
    int parity, float sine, float cosine, float textureV,
    unsigned int color, const void *matrix)
{
    int point;

    for (point = 0; point < 11; ++point) {
        int vertex = parity + point * 2;
        float local[4] = {
            sine * g_funcRadialStripShapeX_Metropolis[point],
            sine * g_funcRadialStripShapeY_Metropolis[point],
            cosine,
            1.0f
        };
        float transformed[4];

        vecTransformByMatrix4_Metropolis(transformed, local, matrix);
        g_funcRadialStripPositions_Metropolis[vertex][0] = transformed[0];
        g_funcRadialStripPositions_Metropolis[vertex][1] = transformed[1];
        g_funcRadialStripPositions_Metropolis[vertex][2] = transformed[2];
        g_funcRadialStripColors_Metropolis[vertex] = color;
        g_funcRadialStripUvs_Metropolis[vertex][1] = textureV;
    }
}

/* func_00450B28  296 instructions
 * contract : (matrix, effect texture, color, layers, hidden-$t0 mode, phase in f12) -> drawn strips
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : shared 22-vertex scratch buffers are unguarded; matrix and shape tables are trusted; INT_MIN wraps under `negu`
 *
 * ## BUILDS UP TO TEN ALTERNATING RADIAL STRIPS IN A SHARED 22-VERTEX BUFFER
 *
 * GS state varies across modes zero, two, and other. Even vertices begin at the
 * transformed local pole; successive draws replace odd then even vertices with
 * sine-scaled shape samples while angle advances by pi/10. Positive layer counts
 * fade color across the original count; negative counts disable fading after
 * taking the absolute value. Drawing is capped at ten layers.
 */
void func_00450B28(
    void *matrix,
    int effectTexture,
    unsigned int color,
    int layerCount,
    int mode,
    float phase)
{
    unsigned int endColor;
    float originLocal[4] = {0.0f, 0.0f, 1.0f, 1.0f};
    float origin[4];
    float textureV;
    float progressStep;
    float progress = 0.0f;
    float angle = 0.31415927f;
    int remaining;
    int vertex;

    vaVU0_addGSRegister_Metropolis(8, 0);
    vaVU0_addGSRegister_Metropolis(0x14, 0x0000FF9000000260ULL);
    vaVU0_addGSRegister_Metropolis(
        6, vaGetEffectTex_Metropolis(effectTexture));
    if (mode == 0) {
        vaVU0_addGSRegister_Metropolis(0x47, 0x513F1ULL);
        vaVU0_addGSRegister_Metropolis(0x42, 0x8000000044ULL);
        endColor = color & 0x00FFFFFFu;
    } else {
        if (mode == 2) {
            vaVU0_addGSRegister_Metropolis(0x47, 0x513F1ULL);
            g_funcRadialStripSpecialMask_Metropolis |= 1;
        } else {
            vaVU0_addGSRegister_Metropolis(0x47, 0x53001ULL);
        }
        vaVU0_addGSRegister_Metropolis(0x42, 0x8000000048ULL);
        endColor = color & 0xFF000000u;
    }
    vaDrawStripInit_Metropolis();

    textureV = (phase - (float)lrintf(phase)) + 7.0f;
    vecTransformByMatrix4_Metropolis(origin, originLocal, matrix);
    for (vertex = 0; vertex < 22; ++vertex) {
        g_funcRadialStripUvs_Metropolis[vertex][0] =
            (float)((vertex / 2) & 1);
        if ((vertex & 1) == 0) {
            g_funcRadialStripPositions_Metropolis[vertex][0] = origin[0];
            g_funcRadialStripPositions_Metropolis[vertex][1] = origin[1];
            g_funcRadialStripPositions_Metropolis[vertex][2] = origin[2];
            g_funcRadialStripColors_Metropolis[vertex] = color;
            g_funcRadialStripUvs_Metropolis[vertex][1] = textureV;
        }
    }

    if (layerCount < 0) {
        progressStep = 0.0f;
        layerCount = (int)(0u - (unsigned int)layerCount);
    } else {
        progressStep = 1.0f / (float)layerCount;
    }
    remaining = layerCount < 11 ? layerCount : 10;

    while (remaining != 0) {
        unsigned int stripColor;

        progress += progressStep;
        textureV -= 1.0f;
        stripColor = vaColorLerpFunc_Metropolis(progress, color, endColor);
        funcFillRadialStripParity(
            1, vaFastSinf_Metropolis(angle), vaFastCosf_Metropolis(angle),
            textureV, stripColor, matrix);
        vaFastDrawStrip_Metropolis(
            22, g_funcRadialStripPositions_Metropolis,
            g_funcRadialStripColors_Metropolis,
            g_funcRadialStripUvs_Metropolis);
        if (remaining == 1)
            break;

        angle += 0.31415927f;
        progress += progressStep;
        textureV -= 1.0f;
        remaining -= 2;
        stripColor = vaColorLerpFunc_Metropolis(progress, color, endColor);
        funcFillRadialStripParity(
            0, vaFastSinf_Metropolis(angle), vaFastCosf_Metropolis(angle),
            textureV, stripColor, matrix);
        vaFastDrawStrip_Metropolis(
            22, g_funcRadialStripPositions_Metropolis,
            g_funcRadialStripColors_Metropolis,
            g_funcRadialStripUvs_Metropolis);
        if (remaining == 0)
            return;
        angle += 0.31415927f;
    }
}
