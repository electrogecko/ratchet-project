/* Projection scalar, matrix, and upload-block refresh (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char g_renderProjectionState_Metropolis[];               /* 0x259980 */
extern int g_renderFovCalibrationMode_Metropolis;                         /* 0x1a5990 */
extern unsigned char g_renderWideLayoutEnabled_Metropolis;               /* 0x1a5a3d */
extern int g_renderViewportMode_Metropolis;                               /* 0x242a94 */
extern int g_renderGameMode_Metropolis;                                   /* 0x2412a8 */
extern float vaViewContext_Metropolis;
extern float vaFastArcTan_Metropolis(float y, float x);                  /* 0x452570 */
extern float vaFastCosf_Metropolis(float angle);                         /* 0x4524a8 */
extern void gfxRebuildTerrainLodCurve_Metropolis(void);
extern void memCopy_Metropolis(void *dst, const void *src, int bytes);    /* 0x451da0 */

#define PF(offset) (*(float *)(g_renderProjectionState_Metropolis + (offset)))
#define PW(offset) (*(unsigned int *)(g_renderProjectionState_Metropolis + (offset)))
#define ABS_F(address) (*(float *)(address))
#define ABS_W(address) (*(unsigned int *)(address))

typedef struct ProjectionQword {
    unsigned long long lo;
    unsigned long long hi;
} ProjectionQword;

/* renderRefreshProjectionScalars  1876 bytes / 469 instructions
 * contract : () -> void; rebuilds FOV factors, depth/LOD curves, projection matrices, and GS/VU upload blocks
 * confidence: high -- hidden atan second operands, conditional aspect correction, near/far clamp, matrix copies, constants, and mirrors are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : divisions are intentionally unguarded; near/far and viewport inputs can produce infinities or NaNs
 *
 * ## ALL FOUR ARCTANGENTS HAVE A LIVE SECOND ARGUMENT
 *
 * Ghidra displayed four calls as `atan(1.0)`. Assembly proves `$f13` is respectively base X scale,
 * corrected Y scale, base X times viewport aspect X, and corrected Y times viewport aspect Y. The
 * four atan/cos sequences are independently evaluated; none is folded or reused.
 *
 * Far depth is raised to at least near+1024, modifying the stored far value. The function then
 * mirrors the resulting curve across terrain, GS, and VU blocks. Raw command words are kept as bit
 * patterns below; they are not floating-point values despite sharing float-backed storage.
 */
void renderRefreshProjectionScalars_Metropolis(void)
{
    float diagonalX;
    float diagonalY;
    float depthSpan;
    float projectionDenominator;

    PF(0xB4) = PF(0xB0) * (g_renderFovCalibrationMode_Metropolis == 0 ? 0.775f : 0.756f);
    if (g_renderWideLayoutEnabled_Metropolis != 0 ||
        (g_renderViewportMode_Metropolis == 1 && PW(0x268) != 0)) {
        PF(0xB4) /= 1.3333333f;
    }

    PF(0xA8) = PF(0x218) / PF(0x210);
    PF(0xAC) = PF(0x21C) / PF(0x214);
    PF(0xB8) = 1.0f / vaFastCosf_Metropolis(vaFastArcTan_Metropolis(1.0f, PF(0xB0)));
    PF(0xBC) = 1.0f / vaFastCosf_Metropolis(vaFastArcTan_Metropolis(1.0f, PF(0xB4)));
    diagonalX = 1.0f / vaFastCosf_Metropolis(
        vaFastArcTan_Metropolis(1.0f, PF(0xB0) * PF(0xA8)));
    diagonalY = 1.0f / vaFastCosf_Metropolis(
        vaFastArcTan_Metropolis(1.0f, PF(0xB4) * PF(0xAC)));
    PF(0x1F8) = (diagonalX / PF(0xB8) + diagonalY / PF(0xBC)) * 0.5f;
    if (g_renderGameMode_Metropolis == 2 && PF(0xB0) < 0.62f) {
        PF(0x1F8) *= 1.15f;
    }

    PF(0x1E8) = 1.0f / PF(0xA8);
    PF(0x1EC) = 1.0f / PF(0xAC);
    PF(0x200) = PF(0xA4);
    PF(0x1F0) = PF(0xB8);
    PF(0x1F4) = PF(0xBC);
    PF(0x204) = PF(0xA0);
    PF(0x1E0) = PF(0xA8);
    PF(0x1E4) = PF(0xAC);

    ABS_F(0x259C40) = PF(0xB0); ABS_F(0x259C44) = PF(0xB4);
    ABS_F(0x259C48) = PF(0xB8); ABS_F(0x259C4C) = PF(0xBC);
    ABS_F(0x259C50) = PF(0xA8); ABS_F(0x259C54) = PF(0xAC);
    ABS_F(0x259C58) = PF(0x1E8); ABS_F(0x259C5C) = PF(0x1EC);
    ABS_F(0x259C60) = PF(0xB8); ABS_F(0x259C64) = PF(0xBC);
    ABS_F(0x259C68) = PF(0x1F8); ABS_W(0x259C6C) = PW(0x1FC);
    ABS_F(0x259C70) = PF(0xA4); ABS_F(0x259C74) = PF(0xA0);
    ABS_W(0x259C78) = PW(0x208);

    if (PF(0x22C) < PF(0x228) + 1024.0f) {
        PF(0x22C) = PF(0x228) + 1024.0f;
    }
    depthSpan = PF(0x22C) - PF(0x228);
    PF(0x230) = (PF(0x23C) - PF(0x238)) / (depthSpan * (1.0f / 1024.0f));
    ABS_F(0x3B8960) = PF(0x23C);
    ABS_F(0x3B8964) = PF(0x238);
    ABS_F(0x244A10) = ((PF(0x23C) - PF(0x238)) * PF(0xA0)) / depthSpan;
    PF(0x224) = (PF(0x238) * PF(0x22C) - PF(0x23C) * PF(0x228)) / depthSpan;
    ABS_W(0x3B890C) = 0x437EFFFF;
    PF(0x234) = PF(0x238) - PF(0x228) * (1.0f / 1024.0f) * PF(0x230);
    ABS_W(0x3B895C) = 0x437EFFFF;
    ABS_F(0x3B80D4) = PF(0x23C); ABS_F(0x3B80D8) = PF(0x238);
    ABS_F(0x3B8910) = PF(0x23C); ABS_F(0x3B8914) = PF(0x238);
    PF(0x220) = ABS_F(0x244A10);
    ABS_F(0x3B80D0) = PF(0x220); ABS_F(0x3B8908) = PF(0x220);
    ABS_F(0x3B8958) = PF(0x220); ABS_F(0x3B9510) = PF(0x220);
    ABS_F(0x3B9950) = PF(0x220);
    gfxRebuildTerrainLodCurve_Metropolis();

    projectionDenominator = PF(0xA0) * (PF(0xA4) - PF(0xA0));
    ABS_W(0x2444A0) = 0x361FC873;
    PF(0xC0) = PF(0x210) / (PF(0xB0) * PF(0xA0));
    ABS_W(0x2444A4) = 0xB61FC873;
    PF(0xD4) = PF(0x214) / (PF(0xB4) * PF(0xA0));
    ABS_W(0x2444A8) = 0x3F000000;
    ABS_F(0x2444AC) = PF(0x210) / (PF(0xB0) * 210000.0f);
    PF(0xC4) = 0.0f;
    PF(0xEC) = (1.0f / PF(0xA0)) * PF(0x220);
    PF(0xF8) = ((PF(0xA0) * -2.0f * PF(0xA4)) / projectionDenominator) * -8388080.0f;
    PF(0xE8) = ((PF(0xA4) + PF(0xA0)) / projectionDenominator) * -8388080.0f;
    PF(0xC8) = 0.0f; PF(0xCC) = 0.0f; PF(0xD0) = 0.0f;
    PF(0xD8) = 0.0f; PF(0xDC) = 0.0f; PF(0xE0) = 0.0f; PF(0xE4) = 0.0f;
    PF(0xF0) = 0.0f; PF(0xF4) = 0.0f; PF(0xFC) = 0.0f;

    memCopy_Metropolis(g_renderProjectionState_Metropolis + 0x100,
                        g_renderProjectionState_Metropolis + 0xC0, 0x40);
    PF(0x12C) = 1.0f / PF(0xA0);
    memCopy_Metropolis(g_renderProjectionState_Metropolis + 0x140,
                        g_renderProjectionState_Metropolis + 0x100, 0x40);
    PF(0x1C0) = PF(0x218) / PF(0x210);
    PF(0x154) /= PF(0x21C);
    PF(0x1C4) = PF(0x21C) / PF(0x214);
    PF(0x140) /= PF(0x218);
    PF(0x168) /= -8388080.0f;
    PF(0x178) /= -8388080.0f;
    PF(0x180) = 1.0f / PF(0x218);
    PF(0x184) = 1.0f / PF(0x21C);
    PW(0x188) = 0xB4000210;
    PF(0x18C) = 1.0f / PF(0x220);
    PF(0x1B0) = PF(0x218) / PF(0xC0);
    PF(0x1B4) = PF(0x21C) / PF(0xD4);
    PF(0x1B8) = -8388080.0f / PF(0xE8);
    PF(0x1BC) = PF(0x220);
    PW(0x1A8) = 0x4AFFFC20;
    PF(0x1AC) = PF(0x224);
    PF(0x190) = PF(0x218); PF(0x194) = PF(0x21C);
    PW(0x198) = 0xCAFFFBE0; PF(0x19C) = PF(0x220);
    PW(0x1C8) = 0x3F800000; PW(0x1CC) = 0x3F800000;

    ABS_W(0x2599EC) = 0x303EC000;
    ABS_F(0x2599E0) = PF(0x220); ABS_W(0x2599E8) = 0x412;
    ABS_W(0x2599E4) = 0x303E4000;
    ABS_F(0x2599C0) = PF(0x218); ABS_F(0x2599C4) = PF(0x21C);
    ABS_W(0x2599C8) = 0xCAFFFBE0; ABS_F(0x2599CC) = PF(0x220);
    ABS_F(0x2599B0) = 1.0f / PF(0x218); ABS_F(0x2599B4) = 1.0f / PF(0x21C);
    ABS_W(0x2599B8) = 0xB4000210; ABS_F(0x2599BC) = 1.0f / PF(0x220);
    ABS_F(0x259990) = PF(0x220); ABS_W(0x259994) = 0x412;
    ABS_W(0x259998) = 0x303EC000;
    ABS_F(0x2599A0) = PF(0x1C0); ABS_F(0x2599A4) = PF(0x1C4);
    ABS_W(0x2599A8) = 0x3F800000; ABS_W(0x2599AC) = 0x3F800000;

    vaViewContext_Metropolis = PF(0x23C);
    PF(0x1D0) = 1.0f / PF(0x1C0); PF(0x1D4) = 1.0f / PF(0x1C4);
    PW(0x1DC) = 0x3F800000;
    ABS_W(0x259984) = 0x103E4000; ABS_W(0x259988) = 0xE;
    ABS_W(0x2599F4) = 0x302E4000; ABS_W(0x2599F8) = 0x412;
    ABS_W(0x2599FC) = 0x302EC000; ABS_W(0x259A04) = 0x20364000;
    ABS_F(0x259A10) = PF(0x220); ABS_W(0x259A14) = 0x20264000;
    ABS_W(0x259A18) = 0x41; PW(0x1D8) = 0x3F800000;
    ABS_F(0x2599F0) = PF(0x220); ABS_F(0x259A00) = PF(0x220);
    ABS_W(0x259A08) = 0x41; ABS_W(0x25998C) = 0;
    ABS_W(0x259A0C) = 0; ABS_W(0x259A1C) = 0;

    *(ProjectionQword *)0x3B8980 = *(ProjectionQword *)(g_renderProjectionState_Metropolis + 0x1A0);
    ABS_F(0x3B8160) = PF(0x1C0); ABS_F(0x3B8164) = PF(0x1C4);
    *(ProjectionQword *)0x3B8130 = *(ProjectionQword *)0x2599B0;
    *(ProjectionQword *)0x3B8970 = *(ProjectionQword *)0x2599C0;
    *(ProjectionQword *)0x2599D0 = *(ProjectionQword *)0x3B8980;
    *(ProjectionQword *)0x3B8120 = *(ProjectionQword *)0x3B8980;
    *(ProjectionQword *)0x3B8140 = *(ProjectionQword *)0x2599C0;
}
