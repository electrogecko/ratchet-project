/* Per-player viewport masks and per-slot render view-matrix construction
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 { float x, y, z, w; } Vec4;

extern float vaFastSinf_Metropolis(float angle);                    /* 0x4524c0 */
extern float vaFastCosf_Metropolis(float angle);                    /* 0x4524a8 */
extern void memCopyBlock16_Metropolis(void *dst, const void *src, int bytes); /* 0x451e40 */

extern unsigned char g_playerCameraBlocks[]; /* 0x24a040, stride 0x460 */
extern int g_currentGlobalMode;             /* 0x24145c */
extern unsigned int g_viewportBaseMasks[];  /* 0x247ee8 */
extern unsigned int g_viewportRawMasks[];   /* 0x247ef8 */
extern unsigned int g_viewportCombinedMasks[]; /* 0x247ed8 */
extern int *g_activeCameraCount;            /* 0x2412a0 -- pointer */
extern float g_projectionAspectScalar;      /* 0x259a30 */
extern unsigned char g_globalRenderView[];  /* 0x249fc0 */

/* cameraUpdatePlayerViewportBounds  121 instructions
 * contract : (int playerIndex) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : mask meanings are structural; priorities, constants, and addresses are exact
 *
 * ## RAW AND HIGH-BIT MASKS ARE PUBLISHED SEPARATELY
 *
 * Base mask starts at 0x14. It becomes 0x34 when block mode `+0x254` is 17/18, mode `+0x250`
 * is 114, or global mode six has its anchor inside the strict XY box
 * `(485.7,570.7) x (250.0,334.5)`. Except for mode 17, block float `+0x268 < +0x08` forces base
 * back to 0x14. Retail stores raw base to `0x247ef8[player]` and base-or-0x80 to
 * `0x247ee8[player]`.
 *
 * Five bytes `+0x27e..+0x282` then form a first-match priority chain. The first four write
 * remembered high masks `0x100,0xb00,0x300,0xd00` to block `+0x120` and publish those values OR
 * 0xb4. The fifth resets remembered high bits to zero and publishes 0xb4. With no flag set,
 * remembered `+0x120` is preserved and ORed with 0xb4.
 */
void cameraUpdatePlayerViewportBounds_Metropolis(int playerIndex)
{
    unsigned char *block = g_playerCameraBlocks + playerIndex * 0x460;
    unsigned int baseMask = 0x14;
    int modeA = *(int *)(block + 0x250);
    int modeB = *(int *)(block + 0x254);

    if ((unsigned int)(modeB - 17) < 2 || modeA == 114) baseMask = 0x34;
    if (modeB != 17 && *(float *)(block + 0x268) < *(float *)(block + 0x08))
        baseMask = 0x14;
    if (g_currentGlobalMode == 6 &&
        *(float *)(block + 0x190) > 485.7f && *(float *)(block + 0x190) < 570.7f &&
        *(float *)(block + 0x194) > 250.0f && *(float *)(block + 0x194) < 334.5f)
        baseMask = 0x34;

    g_viewportBaseMasks[playerIndex] = baseMask | 0x80;
    g_viewportRawMasks[playerIndex] = baseMask;
    g_viewportCombinedMasks[playerIndex] = 0xB4;

    if (block[0x27E] != 0) {
        *(unsigned int *)(block + 0x120) = 0x100;
        g_viewportCombinedMasks[playerIndex] = 0x1B4;
    } else if (block[0x27F] != 0) {
        *(unsigned int *)(block + 0x120) = 0xB00;
        g_viewportCombinedMasks[playerIndex] = 0xBB4;
    } else if (block[0x280] != 0) {
        *(unsigned int *)(block + 0x120) = 0x300;
        g_viewportCombinedMasks[playerIndex] = 0x3B4;
    } else if (block[0x281] != 0) {
        *(unsigned int *)(block + 0x120) = 0xD00;
        g_viewportCombinedMasks[playerIndex] = 0xDB4;
    } else if (block[0x282] != 0) {
        g_viewportCombinedMasks[playerIndex] = 0xB4;
        *(unsigned int *)(block + 0x120) = 0;
    } else {
        g_viewportCombinedMasks[playerIndex] =
            *(unsigned int *)(block + 0x120) | 0xB4;
    }
}

/* cameraBuildViewMatrixForSlot  88 instructions
 * contract : (int playerIndex) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : basis-field semantic names are intentionally avoided
 *
 * ## SPLIT-SCREEN SLOTS OVERWRITE ONE GLOBAL PROJECTION SCALAR
 *
 * When `*0x2412a0 >= 2`, an exactly-active projection controller publishes
 * `sin(currentAngle/2)/cos(currentAngle/2)`; otherwise retail writes exact 0.62. It does not call
 * the render projection-refresh helper here. Fewer than two active cameras leave it untouched.
 *
 * The player block receives a 4x4 frame at `+0x3b0`: its first two column groups are negations
 * of basis vectors `+0x390/+0x3a0`, its third uses `+0x380` unchanged, and position quad `+0x00`
 * is copied to `+0x3e0`. Independently, global render view `0x249fc0` receives block quads
 * `+0x00/+0x10`, then 48 bytes from the original basis at `+0x380`; it does not receive the
 * newly negated `+0x3b0` frame.
 */
void cameraBuildViewMatrixForSlot_Metropolis(int playerIndex)
{
    unsigned char *block = g_playerCameraBlocks + playerIndex * 0x460;

    if (*g_activeCameraCount >= 2) {
        if (block[0x439] == 1) {
            float halfAngle = *(float *)(block + 0x428) * 0.5f;
            float sine = vaFastSinf_Metropolis(halfAngle);
            float cosine = vaFastCosf_Metropolis(halfAngle);
            g_projectionAspectScalar = sine / cosine;
        } else {
            g_projectionAspectScalar = 0.62f;
        }
    }

    *(float *)(block + 0x3B0) = -*(float *)(block + 0x390);
    *(float *)(block + 0x3C0) = -*(float *)(block + 0x394);
    *(float *)(block + 0x3D0) = -*(float *)(block + 0x398);
    *(float *)(block + 0x3B4) = -*(float *)(block + 0x3A0);
    *(float *)(block + 0x3C4) = -*(float *)(block + 0x3A4);
    *(float *)(block + 0x3D4) = -*(float *)(block + 0x3A8);
    *(float *)(block + 0x3B8) = *(float *)(block + 0x380);
    *(float *)(block + 0x3C8) = *(float *)(block + 0x384);
    *(float *)(block + 0x3D8) = *(float *)(block + 0x388);
    *(Vec4 *)(block + 0x3E0) = *(Vec4 *)(block + 0x00);

    *(Vec4 *)(g_globalRenderView + 0x00) = *(Vec4 *)(block + 0x00);
    *(Vec4 *)(g_globalRenderView + 0x10) = *(Vec4 *)(block + 0x10);
    memCopyBlock16_Metropolis(g_globalRenderView + 0x20, block + 0x380, 0x30);
}
