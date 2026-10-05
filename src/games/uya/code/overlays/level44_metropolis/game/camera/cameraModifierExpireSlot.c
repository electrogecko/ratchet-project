/* shelf-compile-profile: opt_stack */
/* Subsystem: camera | Shelf: cameraModifierExpireSlot */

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