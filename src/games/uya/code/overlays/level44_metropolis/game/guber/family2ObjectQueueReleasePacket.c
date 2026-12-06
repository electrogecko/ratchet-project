/* shelf-compile-profile: opt_stack */
#include "uya_overlay_types.h"

/* Guber Subsystem: Family-two Release Packet Serialization
 *
 * Allocates an outgoing packet node and formats a type-2 release packet header.
 */

extern int g_family2CurrentTick_Metropolis;
void *family2ObjectAllocOutgoingPacket_Metropolis(void);
int family2ObjectBuildPacketHeader_Metropolis(int type, int uid, int tick, int payload, void *packet);

void family2ObjectQueueReleasePacket_Metropolis(int uid)
{
    void *packet = family2ObjectAllocOutgoingPacket_Metropolis();
    if (packet != 0) {
        *(int *)packet = family2ObjectBuildPacketHeader_Metropolis(
            2, uid, g_family2CurrentTick_Metropolis, uid,
            packet);
    }
}
