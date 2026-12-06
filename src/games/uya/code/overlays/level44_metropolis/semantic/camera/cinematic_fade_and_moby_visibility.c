/* Cinematic fade timers, view rotation, and selected-moby visibility
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void cameraRequestProjectionScaleTransition_Metropolis(
    int playerIndex, int duration, int mode,
    float targetAngle, float rate, float damping, float maxSpeed); /* 0x439ce8 */
extern float angleAddWrapPi_Metropolis(float angle, float delta); /* 0x452f08 */
extern void matrixFromEuler4x4_Metropolis(float *outMatrix, const float *euler); /* 0x452738 */
extern void memCopy_Metropolis(void *dst, const void *src, int bytes); /* 0x451da0 */

extern unsigned char *vaBEGIN_MOBY_PTR_Metropolis; /* pointer at 0x2485dc */
extern unsigned char *mobyDynamicEnd_Metropolis;   /* pointer at 0x2485e4 */
extern unsigned char *g_cameraModeTable;           /* pointer at 0x247ed0 */
extern unsigned char g_playerCameraBlocks[];       /* 0x24a040, stride 0x460 */
extern int g_cameraGlobalDisable;                   /* 0x2412a8 */
extern int g_splitScreenLast;                       /* 0x242a94 */
extern float g_primaryFadeScalars[];                /* 0x248050 */

/* cameraUpdateCinematicFadeAndHideMobys  241 instructions
 * contract : (void *cameraCtx) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the selected oClass list is exact, but its gameplay grouping is unknown
 *
 * ## TWO FADE TIMERS WRITE THE SAME GLOBAL, AND THE SECOND WINS
 *
 * The routine runs for player indices zero or negative. Every selected dynamic moby has flag bit
 * zero at `+0x34` set. Context angle `+0x48` advances by the hidden `$f13=0.0043633236` lane,
 * metadata short `+0x48` increments, and player zero receives direct projection target
 * 1.2217305 with rate/damping lanes 0.005/0.2.
 *
 * Nonnegative metadata timer `+0x44` publishes `clamp(timer/30)` then decrements. Nonnegative
 * timer `+0x46` subsequently publishes `1-clamp(timer/30)` and decrements, overwriting the first
 * result when both are active. Finally a 48-byte frame is rebuilt from Euler vector `+0x40`.
 */
void cameraUpdateCinematicFadeAndHideMobys_Metropolis(void *cameraCtxPtr)
{
    unsigned char *cameraCtx = (unsigned char *)cameraCtxPtr;
    int playerIndex = *(int *)(cameraCtx + 0x94);
    unsigned char *modeOwner;
    unsigned char *moby;
    unsigned char *end;
    float matrix[12];

    if (playerIndex > 0)
        return;

    modeOwner = *(unsigned char **)(
        g_cameraModeTable + *(short *)(cameraCtx + 0x84) * 0x20 + 0x1C);
    moby = vaBEGIN_MOBY_PTR_Metropolis;
    end = mobyDynamicEnd_Metropolis;
    while (moby < end) {
        int selected = 0;
        switch (*(short *)(moby + 0xAA)) {
        case 0x171C: case 0x18CB: case 0x18CC: case 0x18CF: case 0x18CD:
        case 0x1ADC: case 0x16DB: case 0x1CFC: case 0x1E68: case 0x1E07:
        case 0x1CFB: case 0x1E77: case 0x1E78: case 0x1CFD: case 0x1CFE:
        case 0x1E4C: case 0x1E65: case 0x1E4D: case 0x1E69: case 0x1E59:
        case 0x1E7A: case 0x1E83: case 0x109D: case 0x109A: case 0x109E:
        case 0x109F: case 0x1A1B: case 0x1A91: case 0x1094: case 0x1087:
        case 0x1096: case 0x1089: case 0x108A: case 0x18AB: case 0x18DF:
        case 0x1098: case 0x1099: case 0x10A4: case 0x10A5: case 0x10A7:
        case 0x1BDD: case 0x1BDE:
            selected = 1;
            break;
        }
        if (selected)
            *(unsigned short *)(moby + 0x34) |= 1;
        moby += 0x100;
    }

    *(float *)(cameraCtx + 0x48) =
        angleAddWrapPi_Metropolis(*(float *)(cameraCtx + 0x48), 0.0043633236f);
    ++*(short *)(modeOwner + 0x48);
    cameraRequestProjectionScaleTransition_Metropolis(
        0, 0, 0, 1.2217305f, 0.005f, 0.2f, 0.0f);

    if (*(short *)(modeOwner + 0x44) >= 0) {
        float fade = (float)*(short *)(modeOwner + 0x44) / 30.0f;
        if (fade > 1.0f) fade = 1.0f;
        if (fade < 0.0f) fade = 0.0f;
        g_primaryFadeScalars[0] = fade;
        --*(short *)(modeOwner + 0x44);
    }
    if (*(short *)(modeOwner + 0x46) >= 0) {
        float fade = (float)*(short *)(modeOwner + 0x46) / 30.0f;
        if (fade > 1.0f) fade = 1.0f;
        if (fade < 0.0f) fade = 0.0f;
        g_primaryFadeScalars[0] = 1.0f - fade;
        --*(short *)(modeOwner + 0x46);
    }

    matrixFromEuler4x4_Metropolis(matrix, (float *)(cameraCtx + 0x40));
    memCopy_Metropolis(cameraCtx, matrix, 0x30);
}

/* cameraBeginCinematicFadeAndRevealMobys  196 instructions
 * contract : (void *cameraCtx) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : negative player indices pass the retail guard and index before the camera array
 *
 * ## REVEAL HAS A TWO-BIT PROTECTION TEST, NOT A SIMPLE FLAG GUARD
 *
 * The routine runs only for player indices zero or negative while global `0x2412a8` is clear.
 * With no split-screen-last it seeds metadata timer `+0x44=30`; otherwise it clears fade scalar
 * zero. It requests direct projection target 1.1100293, sets context short `+0x7e=4`, and writes
 * three to player-block timer `+0x458` using the possibly-negative index.
 *
 * For the same selected oClass list, moby flag bit zero is cleared unless
 * `(moby qword +0x30 & 0x104000000000) == 0x4000000000`. Thus the lower protected bit must be set
 * while the upper masked bit is clear; setting both does not protect the moby.
 */
void cameraBeginCinematicFadeAndRevealMobys_Metropolis(void *cameraCtxPtr)
{
    unsigned char *cameraCtx = (unsigned char *)cameraCtxPtr;
    int playerIndex = *(int *)(cameraCtx + 0x94);
    unsigned char *modeOwner;
    unsigned char *moby;
    unsigned char *end;

    if (playerIndex > 0 || g_cameraGlobalDisable != 0)
        return;

    modeOwner = *(unsigned char **)(
        g_cameraModeTable + *(short *)(cameraCtx + 0x84) * 0x20 + 0x1C);
    if (g_splitScreenLast == 0)
        *(short *)(modeOwner + 0x44) = 30;
    else
        g_primaryFadeScalars[0] = 0.0f;

    cameraRequestProjectionScaleTransition_Metropolis(
        0, 0, 0, 1.1100293f, 0.005f, 0.2f, 0.0f);
    *(short *)(cameraCtx + 0x7E) = 4;
    *(int *)(g_playerCameraBlocks + playerIndex * 0x460 + 0x458) = 3;

    moby = vaBEGIN_MOBY_PTR_Metropolis;
    end = mobyDynamicEnd_Metropolis;
    while (moby < end) {
        int selected = 0;
        switch (*(short *)(moby + 0xAA)) {
        case 0x171C: case 0x18CB: case 0x18CC: case 0x18CF: case 0x18CD:
        case 0x1ADC: case 0x16DB: case 0x1CFC: case 0x1E68: case 0x1E07:
        case 0x1CFB: case 0x1E77: case 0x1E78: case 0x1CFD: case 0x1CFE:
        case 0x1E4C: case 0x1E65: case 0x1E4D: case 0x1E69: case 0x1E59:
        case 0x1E7A: case 0x1E83: case 0x109D: case 0x109A: case 0x109E:
        case 0x109F: case 0x1A1B: case 0x1A91: case 0x1094: case 0x1087:
        case 0x1096: case 0x1089: case 0x108A: case 0x18AB: case 0x18DF:
        case 0x1098: case 0x1099: case 0x10A4: case 0x10A5: case 0x10A7:
        case 0x1BDD: case 0x1BDE:
            selected = 1;
            break;
        }
        if (selected) {
            unsigned long long flags = *(unsigned long long *)(moby + 0x30);
            if ((flags & 0x104000000000ULL) != 0x4000000000ULL)
                *(unsigned short *)(moby + 0x34) &= 0xFFFE;
        }
        moby += 0x100;
    }
}
