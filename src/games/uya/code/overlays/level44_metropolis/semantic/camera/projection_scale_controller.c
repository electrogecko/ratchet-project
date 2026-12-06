/* Per-player projection-angle transition controller
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern float vaFastSinf_Metropolis(float angle);                    /* 0x4524c0 */
extern float vaFastCosf_Metropolis(float angle);                    /* 0x4524a8 */
extern void renderRefreshProjectionScalars_Metropolis(void);        /* 0x448e00 */
extern int vaFastDecTimeShort_Metropolis(short *timer);             /* 0x451ba8 */
extern float easeCosinePulse_Metropolis(float target, float start, float phase); /* 0x475358 */
extern float cameraEaseAngleSpring_Metropolis(
    float *velocity, float current, float target,
    float rate, float damping, float maxSpeed);                     /* 0x43a298 */

extern unsigned char g_playerCameraBlocks[]; /* 0x24a040, stride 0x460 */
extern int *g_activeCameraCount;             /* 0x2412a0 -- pointer */
extern float g_projectionAspectScalar;       /* 0x259a30 */

#define PROJ_VELOCITY         0x420
#define PROJ_TARGET_ANGLE     0x424
#define PROJ_CURRENT_ANGLE    0x428
#define PROJ_RATE             0x42C
#define PROJ_DAMPING          0x430
#define PROJ_MAX_SPEED        0x434
#define PROJ_MODE             0x438
#define PROJ_ACTIVE           0x439
#define PROJ_TIMER            0x43A
#define PROJ_INVERSE_DURATION 0x43C
#define PROJ_START_ANGLE      0x440

#define DEFAULT_ANGLE      1.11002934f /* retail bits 0x3f8e1571 */
#define DEFAULT_HALF_ANGLE 0.55501467f /* retail bits 0x3f0e1571 */

static unsigned char *projectionController(int playerIndex)
{
    return g_playerCameraBlocks + playerIndex * 0x460;
}

static void refreshProjectionFromAngle(float angle)
{
    float halfAngle = angle * 0.5f;
    float sine = vaFastSinf_Metropolis(halfAngle);
    float cosine = vaFastCosf_Metropolis(halfAngle);
    g_projectionAspectScalar = sine / cosine;
    renderRefreshProjectionScalars_Metropolis();
}

/* cameraResetProjectionScaleController  44 instructions
 * contract : (int playerIndex) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : default-angle meaning is inferred from its tangent-half-angle use
 *
 * Seeds target and current angle with the same exact `0x3f8e1571` value, clears active before
 * recomputing the global scalar as `sin(0x3f0e1571)/cos(0x3f0e1571)`, then initializes rate
 * 0.005, damping 0.2, zero maximum speed, and zero velocity. Target-angle store `+0x424` is the
 * sine call's delay slot; the global scalar store is the render-refresh call's delay slot.
 */
void cameraResetProjectionScaleController_Metropolis(int playerIndex)
{
    unsigned char *controller = projectionController(playerIndex);
    float sine;
    float cosine;

    *(float *)(controller + PROJ_CURRENT_ANGLE) = DEFAULT_ANGLE;
    controller[PROJ_ACTIVE] = 0;
    *(float *)(controller + PROJ_TARGET_ANGLE) = DEFAULT_ANGLE;
    sine = vaFastSinf_Metropolis(DEFAULT_HALF_ANGLE);
    cosine = vaFastCosf_Metropolis(DEFAULT_HALF_ANGLE);
    g_projectionAspectScalar = sine / cosine;
    renderRefreshProjectionScalars_Metropolis();
    *(float *)(controller + PROJ_RATE) = 0.005f;
    *(float *)(controller + PROJ_DAMPING) = 0.2f;
    *(float *)(controller + PROJ_MAX_SPEED) = 0.0f;
    *(float *)(controller + PROJ_VELOCITY) = 0.0f;
}

/* cameraRequestProjectionScaleTransition  49 instructions
 * contract : ($4=playerIndex, $5=duration, $6=mode,
 *             $f12=targetAngle, $f13=rate, $f14=damping, $f15=maxSpeed) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## ZERO-DURATION TIMED REQUESTS COLLAPSE TO DIRECT MODE
 *
 * Modes outside 0..3 are ignored. Mode zero stores the target, selects direct mode, and marks
 * active. Modes one and two with a nonzero duration snapshot current angle, store the signed
 * 16-bit timer and `1.0/duration`, and select linear or cosine interpolation respectively. With
 * duration zero, either collapses to the same direct-mode state as mode zero.
 *
 * Mode three ignores duration and stores all four float lanes for the angle spring. Ghidra
 * represented the first two float bit patterns as integer parameters and omitted the other two.
 */
void cameraRequestProjectionScaleTransition_Metropolis(
    int playerIndex, int duration, int mode,
    float targetAngle, float rate, float damping, float maxSpeed)
{
    unsigned char *controller = projectionController(playerIndex);

    if (mode < 0 || mode > 3) return;
    if (mode == 0) {
        *(float *)(controller + PROJ_TARGET_ANGLE) = targetAngle;
        controller[PROJ_ACTIVE] = 1;
        controller[PROJ_MODE] = 0;
        return;
    }
    if (mode == 1 || mode == 2) {
        if (duration == 0) {
            *(float *)(controller + PROJ_TARGET_ANGLE) = targetAngle;
            controller[PROJ_MODE] = 0;
        } else {
            controller[PROJ_MODE] = (unsigned char)mode;
            *(float *)(controller + PROJ_START_ANGLE) =
                *(float *)(controller + PROJ_CURRENT_ANGLE);
            *(short *)(controller + PROJ_TIMER) = (short)duration;
            *(float *)(controller + PROJ_INVERSE_DURATION) = 1.0f / (float)duration;
        }
        controller[PROJ_ACTIVE] = 1;
        return;
    }

    *(float *)(controller + PROJ_MAX_SPEED) = maxSpeed;
    controller[PROJ_MODE] = 3;
    *(float *)(controller + PROJ_TARGET_ANGLE) = targetAngle;
    controller[PROJ_ACTIVE] = 1;
    *(float *)(controller + PROJ_RATE) = rate;
    *(float *)(controller + PROJ_DAMPING) = damping;
}

/* cameraUpdateProjectionScaleController  116 instructions
 * contract : (int playerIndex) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `vaFastDecTimeShort` is hand-written; its nonzero completion return is observed
 *
 * ## ONLY ONE ACTIVE CAMERA PUBLISHES THE GLOBAL PROJECTION
 *
 * The controller runs only when active byte `+0x439` is exactly one. Direct mode copies target
 * to current every tick but clears active only when `*0x2412a0 == 1`. Linear mode decrements its
 * timer and evaluates `target + (start-target)*(remaining/duration)`. Cosine mode passes target,
 * start, and that same remaining fraction in `$f12..$f14`. Both timed modes clear active when
 * the decrement helper reports completion.
 *
 * Spring mode uses the angle helper and considers `abs(current-target) < 0.0001` converged; it
 * clears active only with one active camera. Regardless of mode, the global tangent-half-angle
 * scalar and render refresh are performed only with one active camera. Retail also contains dead
 * default control flow for impossible byte-mode cases between the explicit dispatch arms.
 */
void cameraUpdateProjectionScaleController_Metropolis(int playerIndex)
{
    unsigned char *controller = projectionController(playerIndex);
    unsigned char mode;

    if (controller[PROJ_ACTIVE] != 1) return;
    mode = controller[PROJ_MODE];

    if (mode == 0) {
        if (*g_activeCameraCount == 1) controller[PROJ_ACTIVE] = 0;
        *(float *)(controller + PROJ_CURRENT_ANGLE) =
            *(float *)(controller + PROJ_TARGET_ANGLE);
    } else if (mode == 1) {
        short remaining;
        float fraction;
        if (vaFastDecTimeShort_Metropolis((short *)(controller + PROJ_TIMER)) != 0)
            controller[PROJ_ACTIVE] = 0;
        remaining = *(short *)(controller + PROJ_TIMER);
        fraction = (float)remaining * *(float *)(controller + PROJ_INVERSE_DURATION);
        *(float *)(controller + PROJ_CURRENT_ANGLE) =
            *(float *)(controller + PROJ_TARGET_ANGLE) +
            (*(float *)(controller + PROJ_START_ANGLE) -
             *(float *)(controller + PROJ_TARGET_ANGLE)) * fraction;
    } else if (mode == 2) {
        float phase;
        if (vaFastDecTimeShort_Metropolis((short *)(controller + PROJ_TIMER)) != 0)
            controller[PROJ_ACTIVE] = 0;
        phase = (float)*(short *)(controller + PROJ_TIMER) *
            *(float *)(controller + PROJ_INVERSE_DURATION);
        *(float *)(controller + PROJ_CURRENT_ANGLE) = easeCosinePulse_Metropolis(
            *(float *)(controller + PROJ_TARGET_ANGLE),
            *(float *)(controller + PROJ_START_ANGLE), phase);
    } else if (mode == 3) {
        float current = cameraEaseAngleSpring_Metropolis(
            (float *)(controller + PROJ_VELOCITY),
            *(float *)(controller + PROJ_CURRENT_ANGLE),
            *(float *)(controller + PROJ_TARGET_ANGLE),
            *(float *)(controller + PROJ_RATE),
            *(float *)(controller + PROJ_DAMPING),
            *(float *)(controller + PROJ_MAX_SPEED));
        *(float *)(controller + PROJ_CURRENT_ANGLE) = current;
        if (__builtin_fabsf(current - *(float *)(controller + PROJ_TARGET_ANGLE)) < 0.0001f) {
            if (*g_activeCameraCount != 1) return;
            controller[PROJ_ACTIVE] = 0;
        }
    }

    if (*g_activeCameraCount == 1)
        refreshProjectionFromAngle(*(float *)(controller + PROJ_CURRENT_ANGLE));
}
