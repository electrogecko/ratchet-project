/* shelf-compile-profile: opt_stack */
#include "uya_overlay_types.h"

/* Vehicle Subsystem: Vehicle Child Transform Packet Receiver
 *
 * Unpacks 36-byte transform packet and dispatches family-3 transform events.
 */

typedef struct VehicleChildTransformPacket {
    float position[3];             /* +0x00 */
    float rotationOrAltVector[3];  /* +0x0c */
    int timestamp;                 /* +0x18 */
    int childHandle;               /* +0x1c */
    unsigned char flags;           /* +0x20 */
    unsigned char padding[3];
} VehicleChildTransformPacket;

extern void memCopy_Metropolis(void *dst, const void *src, int size);
extern void vehicleChildApplyTransformEvent_Metropolis(const VehicleChildTransformPacket *packet);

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
