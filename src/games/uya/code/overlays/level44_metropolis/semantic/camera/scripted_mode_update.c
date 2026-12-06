/* Main scripted-camera mode update
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 { float x, y, z, w; } Vec4;

extern int vaFastDecTimeInt_Metropolis(int *timer); /* 0x451b78 */
extern void vecBlendByCosine_Metropolis(
    float blend, Vec4 *out, const Vec4 *lhs, const Vec4 *rhs); /* 0x475470 */
extern void vecBlendAngles3_Metropolis(
    float blend, Vec4 *out, const Vec4 *lhs, const Vec4 *rhs); /* 0x475548 */
extern float cameraEaseScalarSpring_Metropolis(
    float *velocity, float current, float target,
    float rate, float damping, float maxSpeed); /* 0x43a1a8 */
extern float cameraEaseAngleSpring_Metropolis(
    float *velocity, float current, float target,
    float rate, float damping, float maxSpeed); /* 0x43a298 */
extern void cameraVectorToSpherical_Metropolis(
    float *outSpherical, const Vec4 *from, const Vec4 *to); /* 0x43cc50 */
extern void cameraSphericalToVector_Metropolis(
    Vec4 *out, const float *spherical, const Vec4 *origin); /* 0x43cba0, hidden $6 */
extern float angleSubWrapPi_Metropolis(float target, float current); /* 0x452f50 */
extern float easeCosinePulse_Metropolis(
    float start, float end, float blend); /* 0x475358 */
extern float easeAngleBlend3_Metropolis(
    float start, float end, float blend); /* 0x4753f0 */
extern float metropolisRecoveredDirectCall_00475208(
    float p0, float p1, float p2, float p3, float blend); /* cubic scalar */
extern void matrixFromEuler4x4_Metropolis(float *outMatrix, const float *euler); /* 0x452738 */
extern void matrixCopy3x3_Metropolis(void *out, const float *matrix); /* 0x4529a0 */
extern void renderQueueScreenSpriteCallback_Metropolis(
    void (*callback)(void *), void *arg); /* 0x44ba50 */
extern void cameraScriptedScreenSpriteCallback_Metropolis(void *arg); /* LAB_00431a90 */

extern unsigned char *g_cameraModeTable;          /* pointer at 0x247ed0 */
extern unsigned char g_playerCameraBlocks[];      /* 0x24a040, stride 0x460 */

/* cameraUpdateScriptedMode  282 instructions
 * contract : (void *cameraCtx) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : recovered cubic helper remains unnamed; callback is an internal label
 *
 * ## BEHAVIOR TWO CAN DIVIDE BY ZERO; BEHAVIOR THREE SNAPS INSTEAD
 *
 * Behaviors one/four copy scripted state vectors `+0x80/+0x90` directly. Behavior two always
 * decrements timer `+0xe0`, computes `(duration-remaining)/duration` without checking duration
 * `+0xe4`, then cosine-blends position and angle-blends rotation. Behavior three tests the timer
 * helper: expiration or an already-zero timer snaps both vectors directly and avoids division;
 * only its ordinary still-running result enters the spherical path.
 *
 * Other behavior values independently enable XYZ position springs with short `+0x1c` and angle
 * springs with short `+0x5c`. Their velocity triplets are `+0x00/+0x30`, targets `+0x80/+0x90`,
 * and rate/damping/maximum triplets `+0x10..+0x18` and `+0x50..+0x58`. Ghidra omitted most live
 * float lanes and displayed fake same-value branches.
 *
 * Behavior three converts the requested start around block anchor `+0x190` to spherical form.
 * Opposite crossings beyond +/-20 degrees use a sign-corrected cosine scalar; other cases use
 * wrapped angle blend. A five-lane cubic helper controls radius/height interpolation, origin
 * `+0x110` cosine-blends toward the anchor, and spherical-to-vector consumes a hidden origin
 * pointer. Every path rebuilds the context 3x3 basis; mode-owner byte `+0x20` optionally queues
 * the internal screen-sprite callback.
 */
void cameraUpdateScriptedMode_Metropolis(void *cameraCtxPtr)
{
    unsigned char *cameraCtx = (unsigned char *)cameraCtxPtr;
    unsigned char *state = *(unsigned char **)(cameraCtx + 0x70);
    int playerIndex = *(int *)(cameraCtx + 0x94);
    unsigned char *block = g_playerCameraBlocks + playerIndex * 0x460;
    unsigned char behavior = cameraCtx[0x88];
    unsigned char *modeOwner = *(unsigned char **)(
        g_cameraModeTable + *(short *)(cameraCtx + 0x84) * 0x20 + 0x1C);
    Vec4 *contextPosition = (Vec4 *)(cameraCtx + 0x30);
    Vec4 *contextAngles = (Vec4 *)(cameraCtx + 0x40);
    float matrix[12];

    if (behavior == 1 || behavior == 4) {
        *contextPosition = *(Vec4 *)(state + 0x80);
        *contextAngles = *(Vec4 *)(state + 0x90);
    } else if (behavior == 2) {
        float blend;
        vaFastDecTimeInt_Metropolis((int *)(state + 0xE0));
        blend = (float)(*(int *)(state + 0xE4) - *(int *)(state + 0xE0)) /
            (float)*(int *)(state + 0xE4);
        vecBlendByCosine_Metropolis(
            blend, contextPosition, contextPosition, (Vec4 *)(state + 0x80));
        vecBlendAngles3_Metropolis(
            blend, contextAngles, contextAngles, (Vec4 *)(state + 0x90));
    } else if (behavior == 3) {
        if (vaFastDecTimeInt_Metropolis((int *)(state + 0xE0)) != 0) {
            *contextPosition = *(Vec4 *)(state + 0x80);
            *contextAngles = *(Vec4 *)(state + 0x90);
        } else {
            float blend =
                (float)(*(int *)(state + 0xE4) - *(int *)(state + 0xE0)) /
                (float)*(int *)(state + 0xE4);
            float startDifference;
            float endDifference;

            cameraVectorToSpherical_Metropolis(
                (float *)(state + 0xE8), (Vec4 *)(state + 0x80),
                (Vec4 *)(block + 0x190));
            startDifference = angleSubWrapPi_Metropolis(
                *(float *)(state + 0xE8), *(float *)(state + 0xFC));
            endDifference = angleSubWrapPi_Metropolis(
                *(float *)(state + 0x98), *(float *)(block + 0x18));

            if ((startDifference > 0.34906584f && endDifference < -0.34906584f) ||
                (startDifference < -0.34906584f && endDifference > 0.34906584f)) {
                float delta = *(float *)(state + 0xE8) - *(float *)(state + 0xFC);
                if ((delta < 0.0f && endDifference > 0.0f) ||
                    (delta > 0.0f && endDifference < 0.0f))
                    delta = -delta;
                *(float *)(state + 0xFC) +=
                    easeCosinePulse_Metropolis(0.0f, delta, blend);
            } else {
                *(float *)(state + 0xFC) = easeAngleBlend3_Metropolis(
                    *(float *)(state + 0xFC), *(float *)(state + 0xE8), blend);
            }

            {
                float factor = metropolisRecoveredDirectCall_00475208(
                    *(float *)(state + 0x124), 0.0f, 1.0f,
                    *(float *)(state + 0x128), blend);
                *(float *)(state + 0x104) +=
                    (*(float *)(state + 0xF0) - *(float *)(state + 0x104)) * factor;
            }
            *(float *)(state + 0x100) = easeAngleBlend3_Metropolis(
                *(float *)(state + 0x100), *(float *)(state + 0xEC), blend);
            vecBlendByCosine_Metropolis(
                blend, (Vec4 *)(state + 0x110), (Vec4 *)(state + 0x110),
                (Vec4 *)(block + 0x190));
            cameraSphericalToVector_Metropolis(
                contextPosition, (float *)(state + 0xFC), (Vec4 *)(state + 0x110));
            vecBlendAngles3_Metropolis(
                blend, contextAngles, contextAngles, (Vec4 *)(state + 0x90));
        }
    } else {
        if (*(short *)(state + 0x1C) == 1) {
            contextPosition->x = cameraEaseScalarSpring_Metropolis(
                (float *)(state + 0x00), contextPosition->x, *(float *)(state + 0x80),
                *(float *)(state + 0x10), *(float *)(state + 0x14), *(float *)(state + 0x18));
            contextPosition->y = cameraEaseScalarSpring_Metropolis(
                (float *)(state + 0x04), contextPosition->y, *(float *)(state + 0x84),
                *(float *)(state + 0x10), *(float *)(state + 0x14), *(float *)(state + 0x18));
            contextPosition->z = cameraEaseScalarSpring_Metropolis(
                (float *)(state + 0x08), contextPosition->z, *(float *)(state + 0x88),
                *(float *)(state + 0x10), *(float *)(state + 0x14), *(float *)(state + 0x18));
        }
        if (*(short *)(state + 0x5C) == 1) {
            contextAngles->x = cameraEaseAngleSpring_Metropolis(
                (float *)(state + 0x30), contextAngles->x, *(float *)(state + 0x90),
                *(float *)(state + 0x50), *(float *)(state + 0x54), *(float *)(state + 0x58));
            contextAngles->y = cameraEaseAngleSpring_Metropolis(
                (float *)(state + 0x34), contextAngles->y, *(float *)(state + 0x94),
                *(float *)(state + 0x50), *(float *)(state + 0x54), *(float *)(state + 0x58));
            contextAngles->z = cameraEaseAngleSpring_Metropolis(
                (float *)(state + 0x38), contextAngles->z, *(float *)(state + 0x98),
                *(float *)(state + 0x50), *(float *)(state + 0x54), *(float *)(state + 0x58));
        }
    }

    matrixFromEuler4x4_Metropolis(matrix, (float *)contextAngles);
    matrixCopy3x3_Metropolis(cameraCtx, matrix);
    if (modeOwner[0x20] != 0)
        renderQueueScreenSpriteCallback_Metropolis(
            cameraScriptedScreenSpriteCallback_Metropolis, 0);
}
