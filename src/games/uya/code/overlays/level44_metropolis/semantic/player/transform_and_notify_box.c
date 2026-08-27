/* Player contact-frame transform recomposition and the state-event notification
 * box (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern float vecDot3_Metropolis(const float *a, const float *b);
extern void vecCross_Metropolis(float *dst, const float *a, const float *b);
extern float vaFastArcTan_Metropolis(float dy, float dx);
extern float vaFastSqrt_Metropolis(float x);
extern void matrixFromEuler4x4Scalar_Metropolis(float *matrix, const float *euler);
extern void matrixMultiply4x4_Metropolis(float *dst, const float *a,
                                         const float *b);
extern void vecTransformByMatrix4_Metropolis(float *dst, const float *src,
                                             const float *matrix);
extern float springAngleToTarget_Metropolis(float *state, const float *target,
                                            int mode, float current, float a,
                                            float b, float c);
extern void matrixExtractEulerLikeRotation_Metropolis(const float *matrix,
                                                      float *euler);
extern void *vaUiMsgStringFunc_Metropolis(int id);
extern void *vaFontSet_Metropolis(int id);
extern void renderDrawMessageBoxBorder_Metropolis(int x0, int x1, int y0, int y1,
                                                  int thickness, int colour);
extern void uiDrawHudBracketCorners_Metropolis(int kind, int colour, float x0,
                                               float x1, float y0, float y1);
extern void fontSetWindow_Metropolis(void *win, int x0, int x1, int y0, int y1,
                                     int cx, int cy, int scale, int flags);
extern void vaFontPrintWindowFunc_Metropolis(void *win, int colour,
                                             const void *text, int arg,
                                             long long mode, float sx, float sy);

extern int *g_matchPlayerCount;   /* 0x2412a0 */
extern int g_screenWidth;         /* 0x240480 */
extern int g_screenHeight;        /* 0x240484 */
extern void *g_hudFont;           /* 0x2415f0 */

#define NOTIFY_MSG_ID 4736

/* playerRecomposeTransformForMovementContactFrame  177 instructions
 * contract : (const unsigned char *p, const float *normal, float *outMatrix,
 *             float *outEuler, float a, float b, float c) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the three spring parameters are forwarded, not interpreted
 *
 * Rebuilds a 4x4 from the player's stance matrix so its up axis matches a contact
 * normal, then optionally extracts euler angles.
 *
 * ## The tilt magnitude comes from a dot product through a square root
 *
 * `vecDot3(normal, matrix.row2)`, then `sqrt(1 - d*d)`, then `atan2` of the two --
 * the standard "angle between" without a trig call on the dot itself. The square
 * root is an undecoded COP1 instruction (`c1 0xd0344`), the same encoding
 * `playerMeasureMovementSpacePitchYaw` uses.
 *
 * ## The near-parallel fast path is a threshold on the *cross product's* length
 *
 * `vecCross(scratch, normal, matrix.row2)` and its Z component tested against
 * 0.99 (0x3f7d70a4). Below that the two rotations are built and applied; at or above
 * it both angles are set to zero and the matrix passes through untouched.
 *
 * So the fast path is not "the normal is up" -- it is "the cross product is
 * degenerate", which is the same thing only when the inputs are unit length.
 *
 * ## Two rotations, built and applied separately, in opposite orders
 *
 * The first is a Z-rotation by `-atan2(cross.x, cross.y)` applied as
 * `matrix = rot * matrix`; the second a Y-rotation by `-atan2(cross.z, cross.x)`
 * applied as `matrix = matrix * rot`. The multiply's operand order differs between
 * the two -- `(out, rot, out)` versus `(out, out, rot)` -- which is the whole
 * difference between rotating the frame and rotating within it.
 *
 * The scratch vector is also transformed by each rotation in turn, so the second
 * angle is measured in the first's output space.
 *
 * ## The tilt is sprung, not applied directly
 *
 * When the fourth argument is non-NULL the raw angle goes straight into the euler's
 * Z; otherwise `springAngleToTarget(scratch, p + 0xc4, 0, tilt, a, b, c)` damps it.
 * So the caller chooses between snap and spring by passing or omitting a pointer, and
 * the three float parameters only matter in the spring case.
 *
 * ## Three more rotations undo and redo the first two
 *
 * After the tilt is applied on Z, the Y and Z rotations are rebuilt with the
 * *positive* angles and multiplied back in -- so the sequence is
 * `Rz(-a) Ry(-b) Rtilt Ry(+b) Rz(+a)`, a conjugation. Written out as five separate
 * matrix builds because each is a different axis with a different sign, and no two
 * share a scratch.
 */
void playerRecomposeTransformForMovementContactFrame_Metropolis(
    const unsigned char *p, const float *normal, float *outMatrix, float *outEuler,
    float a, float b, float c)
{
    float cross[4];
    float rot[16];
    float euler[4];
    float tilt;
    float angleZ;
    float angleY;
    float sprung[4];

    outMatrix[0] = ((const float *)(p + 0x20))[0];
    outMatrix[1] = ((const float *)(p + 0x20))[1];
    outMatrix[2] = ((const float *)(p + 0x20))[2];
    outMatrix[3] = ((const float *)(p + 0x20))[3];
    outMatrix[4] = ((const float *)(p + 0x30))[0];
    outMatrix[5] = ((const float *)(p + 0x30))[1];
    outMatrix[6] = ((const float *)(p + 0x30))[2];
    outMatrix[7] = ((const float *)(p + 0x30))[3];
    outMatrix[8] = ((const float *)(p + 0x40))[0];
    outMatrix[9] = ((const float *)(p + 0x40))[1];
    outMatrix[10] = ((const float *)(p + 0x40))[2];
    outMatrix[11] = ((const float *)(p + 0x40))[3];
    outMatrix[12] = ((const float *)(p + 0x50))[0];
    outMatrix[13] = ((const float *)(p + 0x50))[1];
    outMatrix[14] = ((const float *)(p + 0x50))[2];
    outMatrix[15] = ((const float *)(p + 0x50))[3];

    {
        float d = vecDot3_Metropolis(normal, outMatrix + 8);

        tilt = vaFastArcTan_Metropolis(d, vaFastSqrt_Metropolis(1.0f - d * d));
    }

    vecCross_Metropolis(cross, normal, outMatrix + 8);

    if (cross[2] < 0.99609375f) {
        angleZ = vaFastArcTan_Metropolis(cross[0], cross[1]);
        euler[0] = 0.0f;
        euler[1] = 0.0f;
        euler[2] = -angleZ;
        matrixFromEuler4x4Scalar_Metropolis(rot, euler);
        matrixMultiply4x4_Metropolis(outMatrix, rot, outMatrix);
        vecTransformByMatrix4_Metropolis(cross, cross, rot);

        angleY = vaFastArcTan_Metropolis(cross[2], cross[0]);
        euler[0] = 0.0f;
        euler[2] = 0.0f;
        euler[1] = -angleY;
        matrixFromEuler4x4Scalar_Metropolis(rot, euler);
        matrixMultiply4x4_Metropolis(outMatrix, outMatrix, rot);
        vecTransformByMatrix4_Metropolis(cross, cross, rot);
    } else {
        angleZ = 0.0f;
        angleY = 0.0f;
    }

    if (outEuler != 0) {
        euler[0] = 0.0f;
        euler[1] = 0.0f;
        euler[2] = tilt;
    } else {
        sprung[0] = springAngleToTarget_Metropolis(sprung, (const float *)(p + 0xC4),
                                                   0, tilt, a, b, c);
        euler[0] = 0.0f;
        euler[1] = 0.0f;
        euler[2] = sprung[0];
    }

    matrixFromEuler4x4Scalar_Metropolis(rot, euler);
    matrixMultiply4x4_Metropolis(outMatrix, outMatrix, rot);

    euler[1] = angleY;
    euler[2] = 0.0f;
    matrixFromEuler4x4Scalar_Metropolis(rot, euler);
    matrixMultiply4x4_Metropolis(outMatrix, rot, outMatrix);

    euler[2] = angleZ;
    euler[1] = 0.0f;
    matrixFromEuler4x4Scalar_Metropolis(rot, euler);
    matrixMultiply4x4_Metropolis(outMatrix, outMatrix, rot);

    if (outEuler != 0) {
        matrixExtractEulerLikeRotation_Metropolis(outMatrix, outEuler);
        return;
    }
    matrixExtractEulerLikeRotation_Metropolis(outMatrix, (float *)(p + 0xB0));
}

/* playerDrawStateEventNotificationBox  188 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the screen-size globals are named from their use as pixel counts
 *
 * Draws the state-event notification box. This is the callback
 * `playerRegisterStateEventNotificationDraw` hands to `vaRegisterDrawFunction`, so
 * the two close a loop opened twenty-odd batches ago.
 *
 * ## Two complete constant sets, chosen by player count
 *
 * With fewer than two players the box is placed at 0.47 and 0.85 of the screen with
 * half-extents 0.255 and 0.14 and text scale 0.85; with two or more, 0.465 and 0.825
 * with 0.25 and 0.09 and scale 1.0. Nine constants each, materialised separately in
 * both arms, with no shared tail until the drawing begins.
 *
 * The border inset also differs -- 1 pixel in the single-player arm and 2 in the
 * split-screen one -- which is the only integer among the nine.
 *
 * ## Every coordinate is truncated, not rounded
 *
 * `trunc.w.s` on all four, so the box shrinks toward the origin by up to a pixel on
 * each edge. Consistent with the rest of this codebase's float-to-int conversions and
 * worth not "improving".
 *
 * ## The text is drawn twice, at two colours, with the window rebuilt between
 *
 * `fontSetWindow` with the inset coordinates, then a print in 0x80000000; then
 * `fontSetWindow` again with the **uninset** coordinates and a print in 0x8066ccff.
 * So the first pass is a shadow drawn one or two pixels in, and the second the real
 * text -- and the shadow is drawn *first*, at a colour whose low 24 bits are zero.
 *
 * ## The font is saved and restored around the whole body
 *
 * `vaFontSet(1)` at the top, `vaFontSet(previous)` at the bottom, with the previous
 * value read from 0x2415f0 rather than returned by the setter. Two globals for one
 * job.
 */
void playerDrawStateEventNotificationBox_Metropolis(void)
{
    const void *text;
    void *savedFont;
    float window[12];
    int cx;
    int cy;
    int halfW;
    int halfH;
    int x0;
    int x1;
    int y0;
    int y1;
    int inset;
    int thickness;
    float scale;

    if (*g_matchPlayerCount < 2) {
        thickness = 14;
        inset = 1;
        cx = (int)((float)g_screenWidth * 0.47f);
        cy = (int)((float)g_screenHeight * 0.85f);
        halfW = (int)(0.255f * (float)g_screenWidth);
        halfH = (int)(0.14f * (float)g_screenHeight);
        scale = 0.85f;
    } else {
        thickness = 16;
        inset = 2;
        cx = (int)((float)g_screenWidth * 0.465f);
        cy = (int)((float)g_screenHeight * 0.825f);
        halfW = (int)(0.25f * (float)g_screenWidth);
        halfH = (int)(0.09f * (float)g_screenHeight);
        scale = 1.0f;
    }

    x1 = cx + halfW;
    y1 = cy + halfH;
    x0 = cx - halfW;
    y0 = cy - halfH;

    text = vaUiMsgStringFunc_Metropolis(NOTIFY_MSG_ID);
    savedFont = g_hudFont;
    vaFontSet_Metropolis(1);

    renderDrawMessageBoxBorder_Metropolis(x0, x1, y0, y1, 80, 0x500E5092);
    uiDrawHudBracketCorners_Metropolis(51, 0x332299DE, (float)x0, (float)x1,
                                       (float)y0, (float)y1);

    fontSetWindow_Metropolis(window, x0 + inset, x1 + inset, y0 + inset,
                             y1 + inset, cy + inset, cx + inset, thickness, 3);
    vaFontPrintWindowFunc_Metropolis(window, 0x80000000, text, -1,
                                     0x80000000LL << 16, scale, scale);

    fontSetWindow_Metropolis(window, x0, x1, y0, y1, cy, cx, thickness, 3);
    vaFontPrintWindowFunc_Metropolis(window, 0x8066CCFF, text, -1,
                                     0x80000000LL << 16, scale, scale);

    vaFontSet_Metropolis((int)(long)savedFont);
}
