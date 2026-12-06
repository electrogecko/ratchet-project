/* Per-player camera modifier expiry, priority selection, and request application
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 { float x, y, z, w; } Vec4;

typedef struct CameraModifierSlot {
    float distanceTarget;              /* +0x00; negative = absent */
    float distanceOffset;              /* +0x04; negative = absent */
    float heightOffset;                /* +0x08; negative = absent */
    float collisionTarget;             /* +0x0c; approximately -1 = absent */
    float projectionAngle;             /* +0x10; negative = absent */
    float distanceScale;               /* +0x14; negative = absent */
    unsigned char resetFollowMode;      /* +0x18 */
    unsigned char tightenFollowRates;  /* +0x19 */
    short distanceFlagMode;            /* +0x1a */
    unsigned char priority;             /* +0x1c */
    unsigned char active;               /* +0x1d */
    unsigned char forwardImmediate;     /* +0x1e */
    unsigned char forwardTimed;         /* +0x1f */
    Vec4 forwardDelta;                  /* +0x20 */
    short forwardTimer;                 /* +0x30 */
    unsigned short forwardReload;       /* +0x32 */
    int forwardAngleDegrees;            /* +0x34 */
    int lifetime;                       /* +0x38; zero = indefinite */
    unsigned int markOverrideBits;      /* +0x3c */
} CameraModifierSlot;

extern void cameraRequestProjectionScaleTransition_Metropolis(
    int playerIndex, int duration, int mode,
    float targetAngle, float rate, float damping, float maxSpeed);   /* 0x439ce8 */
extern void cameraRequestDistanceSpring_Metropolis(
    int playerIndex, int copyToHold, float target, float rate);      /* 0x42ed78 */
extern void cameraRequestCollisionDistanceReset_Metropolis(int playerIndex); /* 0x42f018 */
extern void cameraRequestDistanceOffset_Metropolis(
    int playerIndex, float target, float rate);                      /* 0x42edd0 */
extern void cameraSetCollisionDistanceTarget_Metropolis(
    int playerIndex, float target);                                 /* 0x42eef0 */
extern void cameraRequestHeightOffset_Metropolis(
    int playerIndex, int relative, float offset, float rate);       /* 0x42ee18 */
extern void cameraSetDistanceScalePlayerIndex_Metropolis(
    int playerIndex, float scale);                                  /* 0x439f80 */
extern void cameraOrDistanceRequestFlags_Metropolis(
    int playerIndex, int flags);                                    /* 0x42f138 */
extern void cameraMarkPlayerOverrideReady_Metropolis(int playerIndex); /* 0x431590 */
extern void cameraSetFollowModeShort_Metropolis(int playerIndex, short mode); /* 0x42ef28 */
extern void cameraMarkSmoothingRequestDirty_Metropolis(int playerIndex); /* 0x42f050 */
extern void cameraSetModeTargetRates_Metropolis(
    int playerIndex, float rate0, float rate1);                      /* 0x42efb8 */
extern void cameraSetModeBlendRates_Metropolis(
    int playerIndex, float rate0, float rate1);                      /* 0x42ef60 */
extern void cameraRequestForwardProjection_Metropolis(
    int playerIndex, const Vec4 *delta, float requestScale, float maximumAngle); /* 0x42f3f8 */
extern int vaFastDecTimeShort_Metropolis(short *timer);              /* 0x451ba8 */

extern CameraModifierSlot g_cameraModifierSlots[][32]; /* 0x255d10, 0x800/player */
extern int g_activeCameraModifierIndex[];               /* 0x248000 */
extern unsigned char *g_cameraInputState;               /* 0x2412e4 -- pointer */

#define DEFAULT_PROJECTION_ANGLE 1.11002934f /* bits 0x3f8e1571 */

/* cameraModifierExpireSlot  23 instructions
 * contract : (int playerIndex, CameraModifierSlot *slot) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : projection-angle field meaning follows its only consumer
 *
 * Clears active byte `+0x1d`. If projection field `+0x10` is nonnegative, also requests the
 * default projection angle in spring mode with rate 0.005, damping 0.2, and zero maximum speed.
 * Ghidra omitted the live `$f13..$f15` lanes from that request.
 */
void cameraModifierExpireSlot_Metropolis(
    int playerIndex, CameraModifierSlot *slot)
{
    slot->active = 0;
    if (slot->projectionAngle >= 0.0f) {
        cameraRequestProjectionScaleTransition_Metropolis(
            playerIndex, 0, 3, DEFAULT_PROJECTION_ANGLE, 0.005f, 0.2f, 0.0f);
    }
}

/* cameraApplyHighestPriorityModifier  323 instructions
 * contract : (int playerIndex) -> int selectedSlot
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : several record-field names derive from called setters, not producer inspection
 *
 * ## THE FIRST HIGHEST-PRIORITY LIVE SLOT WINS
 *
 * Scans exactly 32 records. Active records with lifetime zero are indefinite; every other
 * lifetime wraps through a 32-bit decrement. A transition to zero expires the slot immediately
 * and excludes it from this scan. Priority is an unsigned byte and replacement is strictly
 * greater, so equal-priority ties retain the earliest slot. Ghidra invented unused `rate` and
 * `fovPlayerIndex` parameters; assembly consumes only `$4=playerIndex`.
 *
 * When selection changes from an old slot with nonnegative projection to a new slot with a
 * negative projection, retail requests the default projection spring. The previous index has a
 * lower-bound check but no upper-bound check before indexing the 32-record array.
 *
 * ## REQUEST SENTINELS ARE FIELD-SPECIFIC
 *
 * Most float fields use negative as absent. Collision target instead ignores values within
 * 0.001 of -1. Distance target requests rate 0.001 and resets collision unless it lies in the
 * inclusive range [4.64,6.0]. Height uses rate 0.005. Projection uses the four-float spring
 * request. `+0x3c` is tested as raw nonzero bits, not by a floating comparison as Ghidra claims.
 *
 * Two forward-projection paths convert signed integer degrees at `+0x34` to radians and pass a
 * hidden `$f13=0`. The timed path fires only when the short decrement helper returns nonzero;
 * afterward its timer reloads from `+0x32` only while either input-state float `+0x100/+0x104`
 * has magnitude above 0.01.
 */
int cameraApplyHighestPriorityModifier_Metropolis(int playerIndex)
{
    CameraModifierSlot *slots = g_cameraModifierSlots[playerIndex];
    int bestIndex = -1;
    int bestPriority = -1;
    int i;
    CameraModifierSlot *slot;

    for (i = 0; i < 32; ++i) {
        slot = &slots[i];
        if (!slot->active) continue;
        if (slot->lifetime != 0) {
            slot->lifetime = (int)((unsigned int)slot->lifetime - 1u);
            if (slot->lifetime == 0) {
                cameraModifierExpireSlot_Metropolis(playerIndex, slot);
                continue;
            }
        }
        if ((int)slot->priority > bestPriority) {
            bestPriority = slot->priority;
            bestIndex = i;
        }
    }

    if (bestIndex >= 0) {
        int previous = g_activeCameraModifierIndex[playerIndex];
        if (previous >= 0 && previous != bestIndex &&
            slots[previous].projectionAngle >= 0.0f &&
            slots[bestIndex].projectionAngle < 0.0f) {
            cameraRequestProjectionScaleTransition_Metropolis(
                playerIndex, 0, 3,
                DEFAULT_PROJECTION_ANGLE, 0.005f, 0.2f, 0.0f);
        }
    }
    g_activeCameraModifierIndex[playerIndex] = bestIndex;
    if (bestIndex < 0) return -1;

    slot = &slots[bestIndex];
    if (slot->distanceTarget >= 0.0f) {
        cameraRequestDistanceSpring_Metropolis(
            playerIndex, 0, slot->distanceTarget, 0.001f);
        if (slot->distanceTarget < 4.64f || slot->distanceTarget > 6.0f)
            cameraRequestCollisionDistanceReset_Metropolis(playerIndex);
    }
    if (slot->distanceOffset >= 0.0f)
        cameraRequestDistanceOffset_Metropolis(
            playerIndex, slot->distanceOffset, 0.001f);
    if (__builtin_fabsf(slot->collisionTarget + 1.0f) > 0.001f)
        cameraSetCollisionDistanceTarget_Metropolis(
            playerIndex, slot->collisionTarget);
    if (slot->heightOffset >= 0.0f)
        cameraRequestHeightOffset_Metropolis(
            playerIndex, 0, slot->heightOffset, 0.005f);
    if (slot->distanceScale >= 0.0f)
        cameraSetDistanceScalePlayerIndex_Metropolis(
            playerIndex, slot->distanceScale);

    if (slot->distanceFlagMode == 1)
        cameraOrDistanceRequestFlags_Metropolis(playerIndex, -1);
    else if (slot->distanceFlagMode == 2)
        cameraOrDistanceRequestFlags_Metropolis(playerIndex, 1);
    else if (slot->distanceFlagMode == 3)
        cameraOrDistanceRequestFlags_Metropolis(playerIndex, 2);

    if (slot->markOverrideBits != 0)
        cameraMarkPlayerOverrideReady_Metropolis(playerIndex);

    if (slot->resetFollowMode) {
        cameraRequestCollisionDistanceReset_Metropolis(playerIndex);
        cameraSetFollowModeShort_Metropolis(playerIndex, 0);
        cameraMarkSmoothingRequestDirty_Metropolis(playerIndex);
        cameraSetModeTargetRates_Metropolis(playerIndex, 0.01f, 0.2f);
        cameraSetModeBlendRates_Metropolis(playerIndex, 0.03f, 0.2f);
    }
    if (slot->tightenFollowRates) {
        cameraMarkSmoothingRequestDirty_Metropolis(playerIndex);
        cameraSetModeBlendRates_Metropolis(playerIndex, 0.03f, 0.2f);
        cameraSetModeTargetRates_Metropolis(playerIndex, 0.0075f, 0.2f);
    }

    if (slot->projectionAngle >= 0.0f)
        cameraRequestProjectionScaleTransition_Metropolis(
            playerIndex, 0, 3,
            slot->projectionAngle, 0.005f, 0.2f, 0.0f);

    if (slot->forwardImmediate != 0)
        cameraRequestForwardProjection_Metropolis(
            playerIndex, &slot->forwardDelta,
            (float)slot->forwardAngleDegrees * 0.017453292f, 0.0f);

    if (slot->forwardTimed != 0) {
        if (vaFastDecTimeShort_Metropolis(&slot->forwardTimer) != 0)
            cameraRequestForwardProjection_Metropolis(
                playerIndex, &slot->forwardDelta,
                (float)slot->forwardAngleDegrees * 0.017453292f, 0.0f);
        if (__builtin_fabsf(*(float *)(g_cameraInputState + 0x100)) > 0.01f ||
            __builtin_fabsf(*(float *)(g_cameraInputState + 0x104)) > 0.01f)
            slot->forwardTimer = (short)slot->forwardReload;
    }
    return bestIndex;
}
