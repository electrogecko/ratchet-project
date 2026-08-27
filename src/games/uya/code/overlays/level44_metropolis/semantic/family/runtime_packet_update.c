/* Family-two outgoing transport and per-frame object update (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Family2PacketNode {
    unsigned char payload[0x80];
    struct Family2PacketNode *previous;
    struct Family2PacketNode *next;
} Family2PacketNode;

typedef void (*Family2ObjectCallback)(unsigned char *moby);

extern unsigned char g_family2ObjectTable_Metropolis[];                     /* 0x337360 */
extern Family2PacketNode *g_family2OutgoingPacketList_Metropolis;           /* 0x2495ec */
extern int g_family2ReceivedPacketCount_Metropolis;                         /* 0x2495f0 */
extern int g_family2LastUpdateTick_Metropolis;                              /* 0x2495b8 */
extern int g_family2CurrentTick_Metropolis;                                 /* 0x1a5f78 */
extern int g_frameCounter;                                                  /* 0x2412ac */
extern int g_networkClientMode;                                             /* 0x1a5fc0 */
extern unsigned char g_networkConnectionByte;                              /* 0x1a6624 */
extern int g_networkRoute;                                                  /* 0x1a5e54 */
extern int g_family2NetworkPacketType_Metropolis;                           /* 0x240744 */
extern void metropolisRecoveredNetworkSend_0014ad08(
    int connection, int route, long long recipients,
    int packetType, int packetSize, const void *packet);                    /* 0x14ad08 */
extern int networkReceiveFamily2ObjectPacket_Metropolis(
    int unused0, int unused1, int unused2, Family2PacketNode *packet);       /* 0x530e40 */
extern Family2PacketNode *family2ObjectFreeOutgoingPacket_Metropolis(
    Family2PacketNode *packet);                                             /* 0x531058 */
extern void family2ObjectDispatchPendingPackets_Metropolis(void);           /* 0x530880 */
extern void family2ObjectNoopMaintenance_Metropolis(void);                  /* 0x531168 */
extern void family2ObjectQueueReleasePacket_Metropolis(int uid);            /* 0x531470 */
extern void mobyAnimTickMain_Metropolis(void *moby);                        /* 0x46c990 */
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(void *moby);       /* 0x46d628 */

#define FAMILY2_OBJECT_COUNT          50
#define FAMILY2_OBJECT_STRIDE         0x44
#define FAMILY2_OBJECT_UID            0x00
#define FAMILY2_OBJECT_MOBY           0x1C
#define FAMILY2_OBJECT_UPDATE         0x28
#define FAMILY2_OBJECT_LOCAL_UPDATE   0x2C
#define FAMILY2_OBJECT_LOCAL_LATCH    0x30
#define FAMILY2_OBJECT_ACTIVE         0x31

#define MOBY_POSITION                 0x10
#define MOBY_PVARS                    0x68
#define MOBY_OCLASS                   0xAA
#define MOBY_GUBER                    0x90

/* family2ObjectSendOutgoingPackets  192 bytes / 48 instructions
 * contract : (limit) -> void; loopbacks and frees up to limit queued outgoing packets
 * confidence: high -- hidden transport lanes, local receive call, free traversal, limit test, and head store are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : a nonpositive limit still processes one packet when the list is nonempty
 *
 * Every visited packet is fed to the local receive path, even when client mode suppresses the
 * external send. Host mode zero sends with connection bits OR 0x50, packet length from word zero,
 * and the packet pointer in the hidden fifth/sixth integer lanes. The count check follows the first
 * iteration, so zero or negative limits do not mean zero work.
 */
void family2ObjectSendOutgoingPackets_Metropolis(int limit)
{
    Family2PacketNode *packet = g_family2OutgoingPacketList_Metropolis;
    int sent = 0;

    do {
        if (packet == 0)
            return;
        if (g_networkClientMode == 0) {
            metropolisRecoveredNetworkSend_0014ad08(
                (int)(g_networkConnectionByte | 0x50), g_networkRoute, -1,
                g_family2NetworkPacketType_Metropolis, *(int *)packet, packet);
        }
        (void)networkReceiveFamily2ObjectPacket_Metropolis(0, 0, 0, packet);
        ++sent;
        packet = family2ObjectFreeOutgoingPacket_Metropolis(packet);
    } while (sent < limit);

    g_family2OutgoingPacketList_Metropolis = packet;
}

/* family2ObjectUpdateAll  488 bytes / 122 instructions
 * contract : () -> void; dispatches packets, services active records, and queues invalid-position releases
 * confidence: high -- frame cadence, all record gates/callbacks, special animation, bounds, and hooks are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : callbacks are unchecked; NaN positions evade bounds checks; release queueing does not deactivate records
 *
 * ## OUT-OF-BOUNDS OBJECTS QUEUE RELEASE EVERY UPDATE UNTIL SOMETHING ELSE CLEARS THEM
 *
 * Active records require nonnull moby, guber, and pvar pointers. A true local latch invokes the
 * record's +0x2c callback when present; +0x28 runs for every eligible record. Class 0x109d receives
 * an explicit animation tick and transform/grid refresh. Any XYZ component outside [2,1021] queues
 * a release packet but leaves the record active. IEEE NaNs pass because all six ordered comparisons
 * are false. Outgoing packets are serviced in batches of five only every fifteenth frame.
 */
void family2ObjectUpdateAll_Metropolis(void)
{
    int i;

    family2ObjectNoopMaintenance_Metropolis();
    g_family2ReceivedPacketCount_Metropolis = 0;
    g_family2LastUpdateTick_Metropolis = g_family2CurrentTick_Metropolis;
    family2ObjectDispatchPendingPackets_Metropolis();
    if (g_frameCounter % 15 == 0)
        family2ObjectSendOutgoingPackets_Metropolis(5);

    for (i = 0; i < FAMILY2_OBJECT_COUNT; ++i) {
        unsigned char *record =
            g_family2ObjectTable_Metropolis + i * FAMILY2_OBJECT_STRIDE;
        unsigned char *moby;
        float *position;

        if (*(unsigned char *)(record + FAMILY2_OBJECT_ACTIVE) != 1)
            continue;
        moby = *(unsigned char **)(record + FAMILY2_OBJECT_MOBY);
        if (moby == 0 || *(void **)(moby + MOBY_GUBER) == 0 ||
            *(void **)(moby + MOBY_PVARS) == 0)
            continue;

        if (*(unsigned char *)(record + FAMILY2_OBJECT_LOCAL_LATCH) != 0) {
            Family2ObjectCallback callback =
                *(Family2ObjectCallback *)(record + FAMILY2_OBJECT_LOCAL_UPDATE);
            if (callback != 0)
                callback(moby);
        }
        {
            Family2ObjectCallback callback =
                *(Family2ObjectCallback *)(record + FAMILY2_OBJECT_UPDATE);
            if (callback != 0)
                callback(*(unsigned char **)(record + FAMILY2_OBJECT_MOBY));
        }

        moby = *(unsigned char **)(record + FAMILY2_OBJECT_MOBY);
        if (*(short *)(moby + MOBY_OCLASS) == 0x109D) {
            mobyAnimTickMain_Metropolis(moby);
            mobyRefreshTransformBoundsAndGrid_Metropolis(
                *(unsigned char **)(record + FAMILY2_OBJECT_MOBY));
        }

        moby = *(unsigned char **)(record + FAMILY2_OBJECT_MOBY);
        position = (float *)(moby + MOBY_POSITION);
        if (position[0] < 2.0f || position[0] > 1021.0f ||
            position[1] < 2.0f || position[1] > 1021.0f ||
            position[2] < 2.0f || position[2] > 1021.0f) {
            family2ObjectQueueReleasePacket_Metropolis(
                *(int *)(record + FAMILY2_OBJECT_UID));
        }
    }
    family2ObjectNoopMaintenance_Metropolis();
}
