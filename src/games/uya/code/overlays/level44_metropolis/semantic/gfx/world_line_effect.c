/* Two-pass world-space line effect assembly (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct GfxLineDrawData {
    float vertices[4][4];
    unsigned int colors[4];
    float texcoords[8];
    unsigned long long unused;
    unsigned long long texture;
    unsigned long long giftag0;
    unsigned long long giftag1;
} GfxLineDrawData;

extern int g_gfxLineEffectDisableMode_Metropolis;                        /* 0x2412a8 */
extern int g_gfxLineEffectSpinDegrees_Metropolis;                       /* 0x2412ac */
extern unsigned int g_gfxLineEffectDefaultColors_Metropolis[2];         /* 0x2451b8 */
extern float vaFastArcTan_Metropolis(float y, float x);                 /* 0x452570 */
extern float angleAddWrapPi_Metropolis(float angle, float add);         /* 0x452f08 */
extern float angleWrapPi_Metropolis(float angle);                       /* 0x452f98 */
extern void matrixFromEuler4x4_Metropolis(float *out, const float *angles); /* 0x452738 */
extern void matrixMultiply4x4_Metropolis(float *out, const float *a, const float *b); /* 0x452a90 */
extern unsigned long long vaGetEffectTex_Metropolis(int textureId);     /* 0x44afb8 */
extern void vecScale_Metropolis(float scale, float *out, const float *in); /* 0x451f48 */
extern void vaFastDrawQuadReal_Metropolis(void *drawData, float *matrix, int count); /* 0x44e808 */

/* gfxDrawWorldSpaceLineEffect  207 instructions
 * contract : (scale,start,direction,colors?,flags) -> void; draws two oppositely rolled textured quads along a world-space direction
 * confidence: high -- mode gate, atan2 ABIs, wrapped angles, matrix order/translation, color selection, textures, vertices, state, and two-pass loop are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : zero/NaN direction follows helper behavior; style pointer and draw backend are unchecked
 */
void gfxDrawWorldSpaceLineEffect_Metropolis(
    float scale, const float *start, const float *direction,
    const unsigned int *colors, int flags)
{
    int pass;

    if (g_gfxLineEffectDisableMode_Metropolis == 2) return;
    for (pass = 0; pass < 2; ++pass) {
        GfxLineDrawData draw;
        float baseAngles[4];
        float rollAngles[4];
        float matrix[16];
        float rollMatrix[16];
        float horizontal = __builtin_sqrtf(direction[0] * direction[0] +
                                            direction[2] * direction[2]);
        float spin = angleWrapPi_Metropolis(
            ((float)(g_gfxLineEffectSpinDegrees_Metropolis % 180) *
             6.2831855f) / 180.0f);
        unsigned int color = colors ? colors[pass] :
                                      g_gfxLineEffectDefaultColors_Metropolis[pass];
        int textureId;
        int i;

        baseAngles[0] = angleAddWrapPi_Metropolis(
            -vaFastArcTan_Metropolis(horizontal, direction[1]), 1.5707964f);
        baseAngles[1] = vaFastArcTan_Metropolis(direction[2], direction[0]);
        baseAngles[2] = 0;
        baseAngles[3] = 0;
        rollAngles[0] = 0;
        rollAngles[1] = (pass & 1) ? -spin : spin;
        rollAngles[2] = 0;
        rollAngles[3] = 0;
        matrixFromEuler4x4_Metropolis(rollMatrix, rollAngles);
        matrixFromEuler4x4_Metropolis(matrix, baseAngles);
        matrixMultiply4x4_Metropolis(matrix, matrix, rollMatrix);
        matrix[12] = start[0]; matrix[13] = start[1];
        matrix[14] = start[2]; matrix[15] = start[3];

        for (i = 0; i < 4; ++i) draw.colors[i] = color;
        textureId = flags ? ((pass & 1) ? 0x57 : 0x58)
                          : ((pass & 1) ? 0x12 : 0x11);
        draw.unused = 0;
        draw.texture = vaGetEffectTex_Metropolis(textureId);
        draw.giftag0 = 0x0000FF9000000260ULL;
        draw.giftag1 = 0x0000008000000044ULL;

        draw.vertices[0][0] = -1; draw.vertices[0][1] = 0;
        draw.vertices[0][2] = 1;  draw.vertices[0][3] = 1;
        draw.vertices[1][0] = 1;  draw.vertices[1][1] = 0;
        draw.vertices[1][2] = 1;  draw.vertices[1][3] = 1;
        draw.vertices[2][0] = -1; draw.vertices[2][1] = 0;
        draw.vertices[2][2] = -1; draw.vertices[2][3] = 1;
        draw.vertices[3][0] = 1;  draw.vertices[3][1] = 0;
        draw.vertices[3][2] = -1; draw.vertices[3][3] = 1;
        for (i = 0; i < 4; ++i)
            vecScale_Metropolis(scale, draw.vertices[i], draw.vertices[i]);

        draw.texcoords[0] = 0; draw.texcoords[1] = 1;
        draw.texcoords[2] = 1; draw.texcoords[3] = 1;
        draw.texcoords[4] = 0; draw.texcoords[5] = 0;
        draw.texcoords[6] = 1; draw.texcoords[7] = 0;
        vaFastDrawQuadReal_Metropolis(&draw, matrix, 1);
    }
}
