/* Family-two pool and local-player anchor setup (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char g_family2QueuedPacketPool_Metropolis[];              /* 0x3388d0 */
extern unsigned char g_family2OutgoingPacketPool_Metropolis[];            /* 0x33c110 */
extern unsigned char *g_family2QueuedPacketFreeList_Metropolis;            /* 0x2495e0 */
extern unsigned char *g_family2OutgoingPacketFreeList_Metropolis;          /* 0x2495e8 */
extern unsigned char *g_family2GlobalPendingPacketList_Metropolis;         /* 0x2495e4 */
extern unsigned char *g_family2OutgoingPacketList_Metropolis;              /* 0x2495ec */
extern unsigned char *g_family2LocalPlayerAnchors_Metropolis[8];           /* 0x2495c0 */
extern unsigned char *vaPlayerStructArray_Metropolis[8];                   /* 0x2494a0 */
extern void *vaMobyCreateFunc_Metropolis(int oClass, int pvarBytes);       /* 0x46a400 */
extern void family2ObjectNoopMaintenance_Metropolis(void);                 /* 0x531168 */

#define PACKET_POOL_COUNT      100
#define PACKET_NODE_STRIDE     0x90
#define PACKET_NODE_PREVIOUS   0x80
#define PACKET_NODE_NEXT       0x84

#define MOBY_UPDATE_DISTANCE   0x30
#define MOBY_PVARS             0x68

/* family2ObjectInitPools  200 bytes / 50 instructions
 * contract : () -> void; links two 100-node packet free lists and clears active list heads
 * confidence: high -- both bases, 0x90 stride, 100-node bounds, endpoint stores, heads, and hook are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : packet payload bytes are deliberately not cleared
 *
 * Both pools become ascending doubly linked lists. Only link words +0x80/+0x84 are initialized;
 * the 0x80-byte packet bodies retain prior memory. The free heads are installed after both lists
 * are linked, pending/outgoing active heads are zeroed, and the no-op maintenance hook is called.
 */
void family2ObjectInitPools_Metropolis(void)
{
    int i;
    for (i = 0; i < PACKET_POOL_COUNT; ++i) {
        unsigned char *queued =
            g_family2QueuedPacketPool_Metropolis + i * PACKET_NODE_STRIDE;
        unsigned char *outgoing =
            g_family2OutgoingPacketPool_Metropolis + i * PACKET_NODE_STRIDE;

        *(unsigned char **)(queued + PACKET_NODE_PREVIOUS) =
            i == 0 ? 0 : queued - PACKET_NODE_STRIDE;
        *(unsigned char **)(outgoing + PACKET_NODE_PREVIOUS) =
            i == 0 ? 0 : outgoing - PACKET_NODE_STRIDE;
        *(unsigned char **)(queued + PACKET_NODE_NEXT) =
            i == PACKET_POOL_COUNT - 1 ? 0 : queued + PACKET_NODE_STRIDE;
        *(unsigned char **)(outgoing + PACKET_NODE_NEXT) =
            i == PACKET_POOL_COUNT - 1 ? 0 : outgoing + PACKET_NODE_STRIDE;
    }

    g_family2QueuedPacketFreeList_Metropolis = g_family2QueuedPacketPool_Metropolis;
    g_family2OutgoingPacketFreeList_Metropolis = g_family2OutgoingPacketPool_Metropolis;
    g_family2GlobalPendingPacketList_Metropolis = 0;
    g_family2OutgoingPacketList_Metropolis = 0;
    family2ObjectNoopMaintenance_Metropolis();
}

/* family2ObjectCreateLocalPlayerAnchors  164 bytes / 41 instructions
 * contract : () -> void; creates one 0x173d anchor for each nonnull player slot
 * confidence: high -- eight-slot walk, create arguments, stores, pvar layout, and hook are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : create and pvar pointers are unchecked; null player slots leave old anchor globals intact
 *
 * Each created moby requests 0x150 pvar bytes, receives update-distance byte 0xff, and stores three
 * pvar words: zero, the player's first word, and the player pointer. A null player skips creation
 * without clearing its anchor-array entry. Retail dereferences both the returned moby and pvar with
 * no allocation checks.
 */
void family2ObjectCreateLocalPlayerAnchors_Metropolis(void)
{
    int i;
    for (i = 0; i < 8; ++i) {
        unsigned char *player = vaPlayerStructArray_Metropolis[i];
        if (player != 0) {
            unsigned char *moby =
                (unsigned char *)vaMobyCreateFunc_Metropolis(0x173D, 0x150);
            int *pvars;

            g_family2LocalPlayerAnchors_Metropolis[i] = moby;
            *(unsigned char *)(moby + MOBY_UPDATE_DISTANCE) = 0xFF;
            pvars = *(int **)(moby + MOBY_PVARS);
            pvars[1] = *(int *)player;
            pvars[2] = (int)player;
            pvars[0] = 0;
        }
    }
    family2ObjectNoopMaintenance_Metropolis();
}
