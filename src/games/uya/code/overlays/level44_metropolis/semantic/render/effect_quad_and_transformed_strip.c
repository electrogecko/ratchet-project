/* Render effect quad packet and transformed-strip passes (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct RenderEffectQuadQword {
    unsigned long long lo;
    unsigned long long hi;
} RenderEffectQuadQword;

extern unsigned int *g_renderGifPacketCursor_Metropolis;                 /* 0x249150 */
extern RenderEffectQuadQword g_renderEffectQuadTemplate_Metropolis;      /* 0x2445c0 */
extern int g_renderScreenXOffset_Metropolis;                             /* 0x240490 */
extern int g_renderScreenYOffset_Metropolis;                             /* 0x240494 */
extern void vecTransformByMatrix3_Metropolis(
    float *dst, const float *src, const float *matrix);                   /* 0x452380 */
extern void matrixMultiply3x3_Metropolis(
    float *out, const float *left, const float *right);                   /* 0x452a40 */
extern void vaFastDrawQuadReal_Metropolis(
    const void *packet, unsigned long long drawArg, int mode);            /* 0x44e808 */

#define EFFECT_XYZ_DEPTH 0x00FFFFF000000000ULL

/* renderDrawEffectQuad  396 bytes / 99 instructions
 * contract : (x,y,width,height,u,v,uWidth,vHeight,primState,texture) -> void; emits one textured effect quad
 * confidence: high -- ten-argument ABI, two stack lanes, tag/template/payload layout, coordinate/UV math, and cursor publications are proven
 * matchable: NO -- mechanical retail classes: sq-lq-callee-saved-frame; evidence: `lq` and `sq` — YES for data movement, NO for the register frame
 * risks    : Ghidra exposed only four arguments; packed fields are unmasked and semantic roles of primState/texture are callsite-derived
 *
 * ## SIX ARGUMENTS WERE MISSING FROM THE DECOMPILER SIGNATURE
 *
 * `$t0..$t3` carry U, V, U width, and V height. Caller stack slots 0 and 8 carry prim state and
 * texture; the callee loads them into `$s1/$s0` and stores texture first. The payload after the
 * 16-byte template is `{texture,0x154,prim,uv0,xyz0,...,uv3,xyz3,0}`. Coordinates use screen
 * offsets and -8, UV lanes use shifts 4 and 20, and no input is masked before OR packing.
 */
void renderDrawEffectQuad_Metropolis(
    int x, int y, int width, int height,
    int u, int v, int uWidth, int vHeight,
    unsigned long long primState, unsigned long long texture)
{
    unsigned int *packet = g_renderGifPacketCursor_Metropolis;
    unsigned long long *payload;
    long long x0 = x * 16 + g_renderScreenXOffset_Metropolis - 8;
    long long y0 = y * 16 + g_renderScreenYOffset_Metropolis - 8;
    long long x1 = (x + width) * 16 + g_renderScreenXOffset_Metropolis - 8;
    long long y1 = (y + height) * 16 + g_renderScreenYOffset_Metropolis - 8;
    long long u0 = u * 16;
    long long v0 = v * 0x100000;
    long long u1 = (u + uWidth) * 16;
    long long v1 = (v + vHeight) * 0x100000;

    packet[0] = 0x10000007;
    packet[1] = 0;
    packet[2] = 0;
    packet[3] = 0x50000007;
    *(RenderEffectQuadQword *)(packet + 4) = g_renderEffectQuadTemplate_Metropolis;
    payload = (unsigned long long *)(packet + 8);
    payload[0] = texture;
    payload[1] = 0x154;
    payload[2] = primState;
    payload[3] = u0 + v0;
    payload[4] = x0 | (y0 << 16) | EFFECT_XYZ_DEPTH;
    payload[5] = u1 + v0;
    payload[6] = x1 | (y0 << 16) | EFFECT_XYZ_DEPTH;
    payload[7] = u0 + v1;
    payload[8] = x0 | (y1 << 16) | EFFECT_XYZ_DEPTH;
    payload[9] = u1 + v1;
    payload[10] = x1 | (y1 << 16) | EFFECT_XYZ_DEPTH;
    payload[11] = 0;
    g_renderGifPacketCursor_Metropolis = packet + 32;
}

/* renderDrawEffectTexTransformedStrip  348 bytes / 87 instructions
 * contract : (records,recordCount,matrix,passCount,drawArg) -> void; transforms 0x90-byte quad records and draws alternating vector pairs
 * confidence: high -- five-register ABI, record stride/offsets, in-place transforms, squared matrix, parity selection, and nested loop gates are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : record storage/matrix are unchecked; repeated passes intentionally compound in-place transforms
 *
 * Before any pass, every positive-count record transforms vectors +0x20 and +0x30 by the supplied
 * matrix. The function then computes `matrix * matrix` once. Even passes transform vectors +0/+0x10
 * by that squared matrix; odd passes transform +0x20/+0x30. Each pair is transformed in place before
 * drawing the record with hidden `$t0` drawArg and mode one. Passes beyond two revisit the same pair
 * and compound the transform. Nonpositive recordCount still permits pass iteration but no draws;
 * nonpositive passCount still leaves the initial transforms and matrix square performed.
 */
void renderDrawEffectTexTransformedStrip_Metropolis(
    unsigned char *records, int recordCount, const float *matrix,
    int passCount, unsigned long long drawArg)
{
    float squared[12];
    int record;
    int pass;

    for (record = 0; record < recordCount; ++record) {
        unsigned char *entry = records + record * 0x90;
        vecTransformByMatrix3_Metropolis(
            (float *)(entry + 0x20), (float *)(entry + 0x20), matrix);
        vecTransformByMatrix3_Metropolis(
            (float *)(entry + 0x30), (float *)(entry + 0x30), matrix);
    }

    matrixMultiply3x3_Metropolis(squared, matrix, matrix);
    for (pass = 0; pass < passCount; ++pass) {
        int vectorOffset = (pass & 1) != 0 ? 0x20 : 0;

        for (record = 0; record < recordCount; ++record) {
            unsigned char *entry = records + record * 0x90;
            float *first = (float *)(entry + vectorOffset);
            float *second = (float *)(entry + vectorOffset + 0x10);

            vecTransformByMatrix3_Metropolis(first, first, squared);
            vecTransformByMatrix3_Metropolis(second, second, squared);
            vaFastDrawQuadReal_Metropolis(entry, drawArg, 1);
        }
    }
}
