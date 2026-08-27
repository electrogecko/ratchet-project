/* Vehicle-child owner colour selection and transform-sync publication
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;
typedef struct VehicleChild VehicleChild;

extern int vaGetLocalPlayerIndexForPlayer_Metropolis(void *player);            /* 0x4dfc18 */
extern void vehicleChildApplySyncedTransform_Metropolis(VehicleChild *child);  /* 0x52e1e8 */
extern void vehicleChildSendTransformPacket_Metropolis(
    VehicleChild *child, int nowTicks, int snapOrForce,
    int blend, int alternateMode);                                              /* 0x52ae18 */
extern void drInitVars_Metropolis(
    void *history, const Vec4 *position, int nowTicks);                          /* 0x4e2990 */
extern void transformHistoryTick_Metropolis(void *history);                    /* 0x4e3078 */
extern void transformHistoryRecordLocalSample_Metropolis(
    void *history, const Vec4 *position, int nowTicks);                          /* 0x4e3850 */
extern float vecDistanceSquared_Metropolis(const Vec4 *a, const Vec4 *b);       /* 0x4520d0 */
extern float angleAbsDelta_Metropolis(float angle, float target);              /* 0x452ff0 */
extern void mobySetColorRgb_Metropolis(void *moby, int red, int green, int blue); /* 0x46c8c0 */

extern unsigned char vehicleChildRegisteredCallbacks_Metropolis[]; /* 0x3372c8 */
extern unsigned char g_vehicleOwnerColorTable[];                    /* 0x246448, RGB triples */

#define CALLBACK_STRIDE              0x001C
#define CALLBACK_UPDATE              0x0004
#define VEHICLE_HISTORY              0x0020
#define VEHICLE_BLENDED_POSITION     0x00B0
#define VEHICLE_SYNC_THRESHOLD       0x0110
#define VEHICLE_PREVIOUS_TARGET_POS  0x0120
#define VEHICLE_SYNCED_POSITION      0x01F0
#define VEHICLE_SYNCED_ROTATION      0x0200
#define VEHICLE_TARGET_POSITION      0x0230
#define VEHICLE_TARGET_ROTATION      0x0240
#define VEHICLE_OWNER                0x02D0
#define VEHICLE_PILOT                0x02D8
#define VEHICLE_BLEND_START_TIME     0x02E0
#define VEHICLE_FLAGS                0x02F8
#define VEHICLE_SLOT                 0x02FC
#define VEHICLE_SEAT_FLAGS           0x0300
#define VEHICLE_DAMAGE_COOLDOWN      0x0310

#define MOBY_COLOR                   0x0078

/* vehicleChildUpdateOwnerColor  248 bytes / 62 instructions
 * contract : (VehicleChild *child, int localPlayerIdOrMode) -> void
 * confidence: high
 * matchable: likely
 * risks    : modes zero/one encode special gameplay palettes whose names remain unresolved
 *
 * ## SLOT ZERO BYPASSES THE COLOUR SETTER
 *
 * Slot zero directly packs `B<<16 | G<<8 | R` into owner `+0x78`. Every nonzero unsigned-short
 * slot calls the ordinary RGB setter. Modes zero and one use hard-coded asymmetric palettes;
 * every other signed mode indexes the unguarded RGB table at `mode*3`, including negative modes.
 */
void vehicleChildUpdateOwnerColor_Metropolis(
    VehicleChild *childPtr, int localPlayerIdOrMode)
{
    unsigned char *child = (unsigned char *)childPtr;
    unsigned short slot = *(unsigned short *)(child + VEHICLE_SLOT);
    unsigned int red;
    unsigned int green;
    unsigned int blue;
    void *owner = *(void **)(child + VEHICLE_OWNER);

    if (localPlayerIdOrMode == 0) {
        if (slot == 0) {
            red = 10; green = 10; blue = 250;
        } else {
            red = 60; green = 60; blue = 100;
        }
    } else if (localPlayerIdOrMode == 1) {
        if (slot == 1) {
            red = 120; green = 15; blue = 0;
        } else if (slot == 0) {
            red = 250; green = 10; blue = 10;
        } else {
            red = 100; green = 60; blue = 60;
        }
    } else {
        const unsigned char *rgb =
            g_vehicleOwnerColorTable + localPlayerIdOrMode * 3;
        red = rgb[0];
        green = rgb[1];
        blue = rgb[2];
    }

    if (slot == 0) {
        *(unsigned int *)((unsigned char *)owner + MOBY_COLOR) =
            blue << 16 | green << 8 | red;
    } else {
        mobySetColorRgb_Metropolis(owner, (int)red, (int)green, (int)blue);
    }
}

/* vehicleChildUpdateTransformSync  564 bytes / 141 instructions
 * contract : (VehicleChild *child, int nowTicks) -> void
 * confidence: high
 * matchable: unlikely -- 128-bit copies, callback dispatch and branch-likely paths are hand-shaped
 * risks    : threshold object at `+0x110` remains structurally opaque
 *
 * ## FLAGS SIX FORCE LOCAL-STYLE UPDATE WITHOUT A LOCAL PILOT
 *
 * Flag eight returns immediately. Otherwise flags one-and-two both set force callback dispatch;
 * without that pair, a nonlocal pilot either applies synced transform when flag 0x20 is set or
 * returns. The per-slot update callback receives the owner, not the child.
 *
 * ## FLAGS 0x802 CAN REINITIALIZE HISTORY AND FORCE A SEND
 *
 * When both bits are set, cooldown `+0x310` is exactly zero, and seat byte `+0x300` is zero,
 * retail clears flag bits `0x806`, initializes history from target position, marks a send, then
 * sets flag eight. Otherwise target position is copied to `+0x120` before ticking history.
 *
 * After 67 ticks, distance beyond the indirect threshold or any synced-to-target rotation delta
 * above 0.1 forces publication. The send's hidden fifth argument is zero. Publication snapshots
 * target position/rotation into synced fields and records a local history sample.
 */
void vehicleChildUpdateTransformSync_Metropolis(
    VehicleChild *childPtr, int nowTicks)
{
    unsigned char *child = (unsigned char *)childPtr;
    unsigned int flags = *(unsigned int *)(child + VEHICLE_FLAGS);
    int localPilotIndex;
    int shouldSend = 0;
    short slot;
    void *history = child + VEHICLE_HISTORY;

    if ((flags & 8) != 0)
        return;

    localPilotIndex = vaGetLocalPlayerIndexForPlayer_Metropolis(
        *(void **)(child + VEHICLE_PILOT));
    if ((flags & 6) == 6) {
        slot = *(short *)(child + VEHICLE_SLOT);
    } else if (localPilotIndex < 0) {
        if ((flags & 0x20) != 0)
            vehicleChildApplySyncedTransform_Metropolis(childPtr);
        return;
    } else {
        slot = *(short *)(child + VEHICLE_SLOT);
    }

    {
        unsigned char *callbacks =
            vehicleChildRegisteredCallbacks_Metropolis + slot * CALLBACK_STRIDE;
        void (*update)(void *) = *(void (**)(void *))(callbacks + CALLBACK_UPDATE);
        if (update != 0)
            update(*(void **)(child + VEHICLE_OWNER));
    }

    flags = *(unsigned int *)(child + VEHICLE_FLAGS);
    if ((flags & 0x802) == 0x802
        && *(float *)(child + VEHICLE_DAMAGE_COOLDOWN) == 0.0f
        && child[VEHICLE_SEAT_FLAGS] == 0) {
        *(unsigned int *)(child + VEHICLE_FLAGS) = flags & 0xFFFFF7F9;
        drInitVars_Metropolis(
            history, (const Vec4 *)(child + VEHICLE_TARGET_POSITION), nowTicks);
        shouldSend = 1;
        *(unsigned int *)(child + VEHICLE_FLAGS) |= 8;
    } else {
        *(Vec4 *)(child + VEHICLE_PREVIOUS_TARGET_POS) =
            *(const Vec4 *)(child + VEHICLE_TARGET_POSITION);
        transformHistoryTick_Metropolis(history);
    }

    if (*(int *)(child + VEHICLE_BLEND_START_TIME) + 67 <= nowTicks) {
        float distanceSquared = vecDistanceSquared_Metropolis(
            (const Vec4 *)(child + VEHICLE_BLENDED_POSITION),
            (const Vec4 *)(child + VEHICLE_TARGET_POSITION));
        unsigned char *threshold =
            *(unsigned char **)(child + VEHICLE_SYNC_THRESHOLD);

        if (*(float *)(threshold + 0x14) < distanceSquared
            || angleAbsDelta_Metropolis(
                *(float *)(child + VEHICLE_SYNCED_ROTATION + 0x0),
                *(float *)(child + VEHICLE_TARGET_ROTATION + 0x0)) > 0.1f
            || angleAbsDelta_Metropolis(
                *(float *)(child + VEHICLE_SYNCED_ROTATION + 0x4),
                *(float *)(child + VEHICLE_TARGET_ROTATION + 0x4)) > 0.1f
            || angleAbsDelta_Metropolis(
                *(float *)(child + VEHICLE_SYNCED_ROTATION + 0x8),
                *(float *)(child + VEHICLE_TARGET_ROTATION + 0x8)) > 0.1f) {
            shouldSend = 1;
        }
    }

    if (shouldSend != 0) {
        vehicleChildSendTransformPacket_Metropolis(
            childPtr, nowTicks, 0,
            *(unsigned int *)(child + VEHICLE_FLAGS) >> 3 & 1, 0);
        *(int *)(child + VEHICLE_BLEND_START_TIME) = nowTicks;
        *(Vec4 *)(child + VEHICLE_SYNCED_POSITION) =
            *(const Vec4 *)(child + VEHICLE_TARGET_POSITION);
        *(Vec4 *)(child + VEHICLE_SYNCED_ROTATION) =
            *(const Vec4 *)(child + VEHICLE_TARGET_ROTATION);
        transformHistoryRecordLocalSample_Metropolis(
            history, (const Vec4 *)(child + VEHICLE_SYNCED_POSITION), nowTicks);
    }
}
