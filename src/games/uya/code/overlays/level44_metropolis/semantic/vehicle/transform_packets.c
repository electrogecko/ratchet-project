/* Vehicle-child transform packet send/receive and spawn-position snap
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 { float x, y, z, w; } Vec4;
typedef struct VehicleChild VehicleChild;

typedef struct VehicleChildTransformPacket {
    float position[3];             /* +0x00 */
    float rotationOrAltVector[3];  /* +0x0c */
    int timestamp;                 /* +0x18 */
    int childHandle;               /* +0x1c */
    unsigned char flags;           /* +0x20 */
    unsigned char padding[3];
} VehicleChildTransformPacket;

extern void memFill32_Metropolis(void *dst, int value, int size); /* 0x451c90 */
extern void memCopy_Metropolis(void *dst, const void *src, int size); /* 0x451da0 */
extern int vaCollLineFix_Metropolis(
    const Vec4 *from, const Vec4 *to, int testId, void *ignoredMoby, int flags); /* 0x441b10 */
extern void vehicleChildApplyTransformEvent_Metropolis(
    const VehicleChildTransformPacket *packet); /* 0x52c1f8 */
extern void metropolisRecoveredNetworkSend_0014ad08(
    int connection, int route, long long recipients,
    int packetType, int packetSize, const void *packet);

extern unsigned char g_networkConnectionByte; /* 0x1a6624 */
extern int g_networkRoute;                    /* 0x1a5e54 */
extern int g_networkClientMode;               /* 0x1a5fc0 */
extern int g_vehicleTransformPacketType;      /* 0x240734 */
extern Vec4 g_collisionHitPosition;           /* 0x25ba20 */

/* vehicleChildSendTransformPacket  81 instructions
 * contract : ($4=VehicleChild *child, $5=int timestamp, $6=int snapOrForce,
 *             $7=int blend, $8=int alternateMode) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : network transport argument names are inferred from sibling calls
 *
 * ## THE FIFTH INTEGER ARGUMENT SELECTS A DIFFERENT PAYLOAD
 *
 * Ghidra exposes four inputs and leaves `$8` as `in_t0`. It is live: zero copies child target
 * position `+0x230` and target rotation `+0x240`; nonzero clears packet position XYZ and copies
 * alternate vector `+0x210` into the rotation/vector lane. The W components are never sent.
 *
 * Flags begin as one when `snapOrForce` is nonzero; otherwise they begin as four for alternate
 * mode or zero for ordinary mode. Nonzero child byte `+0x300` ORs eight and nonzero `blend` ORs
 * two. Only host mode zero writes the timestamp and sends. Assembly supplies hidden `$8=36` and
 * `$9=&packet` transport arguments which the export omits.
 */
void vehicleChildSendTransformPacket_Metropolis(
    VehicleChild *childPtr, int timestamp, int snapOrForce,
    int blend, int alternateMode)
{
    unsigned char *child = (unsigned char *)childPtr;
    VehicleChildTransformPacket packet;

    if (alternateMode != 0) {
        memFill32_Metropolis(&packet, 0, 12);
        packet.rotationOrAltVector[0] = *(float *)(child + 0x210);
        packet.rotationOrAltVector[1] = *(float *)(child + 0x214);
        packet.rotationOrAltVector[2] = *(float *)(child + 0x218);
    } else {
        packet.position[0] = *(float *)(child + 0x230);
        packet.position[1] = *(float *)(child + 0x234);
        packet.position[2] = *(float *)(child + 0x238);
        packet.rotationOrAltVector[0] = *(float *)(child + 0x240);
        packet.rotationOrAltVector[1] = *(float *)(child + 0x244);
        packet.rotationOrAltVector[2] = *(float *)(child + 0x248);
    }

    packet.childHandle = *(int *)(child + 0x000);
    if (snapOrForce != 0)
        packet.flags = 1;
    else
        packet.flags = alternateMode != 0 ? 4 : 0;
    if (child[0x300] != 0)
        packet.flags |= 8;
    if (blend != 0)
        packet.flags |= 2;

    if (g_networkClientMode == 0) {
        packet.timestamp = timestamp;
        metropolisRecoveredNetworkSend_0014ad08(
            (int)(g_networkConnectionByte | 0x10), g_networkRoute, -1,
            g_vehicleTransformPacketType, 36, &packet);
    }
}

/* vehicleChildSnapSpawnPosition  33 instructions
 * contract : (void *ignoredMoby, Vec4 *position) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : collision test id four's exact mask semantics are not named
 *
 * ## A MISSED CAST MOVES THE POINT DOWN TEN UNITS
 *
 * Retail casts from the input point at Z+10 to a copy at Z-10 with test id four, the supplied
 * ignored moby, and hidden `$8=0` flags. A hit replaces the input with the global collision
 * point. A miss stores the lower endpoint rather than restoring the original point.
 */
void vehicleChildSnapSpawnPosition_Metropolis(void *ignoredMoby, Vec4 *position)
{
    Vec4 upper = *position;
    Vec4 lower = *position;

    upper.z += 10.0f;
    lower.z -= 10.0f;
    if (vaCollLineFix_Metropolis(&upper, &lower, 4, ignoredMoby, 0) != 0)
        *position = g_collisionHitPosition;
    else
        *position = lower;
}

/* vehicleChildReceiveTransformPacket  17 instructions
 * contract : (void *unused0, void *unused1, int sourceClient, const void *packet) -> int bytes
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Copies exactly 36 bytes to an aligned local packet. Only handles whose top-byte low nibble is
 * family three are applied; every packet still reports 36 bytes consumed. The first three ABI
 * arguments are ignored, including `sourceClient`.
 */
int vehicleChildReceiveTransformPacket_Metropolis(
    void *unused0, void *unused1, int sourceClient, const void *packetData)
{
    VehicleChildTransformPacket packet;

    (void)unused0;
    (void)unused1;
    (void)sourceClient;
    memCopy_Metropolis(&packet, packetData, 36);
    if (((unsigned int)packet.childHandle >> 24 & 0xF) == 3)
        vehicleChildApplyTransformEvent_Metropolis(&packet);
    return 36;
}
