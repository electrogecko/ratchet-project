/* 1a91/1a1b path-controller lifecycle owner
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void vaMobyDeleteFunc_Metropolis(void *moby);                            /* 0x46a7b0 */
extern void mobyRegisterTrackedMoby_Metropolis(void *moby, int mode);           /* 0x4dfe90 */
extern void soundStopHandlesForOwner_Metropolis(void *moby, int mode);          /* 0x4b74c8 */
extern void effectActorRegisterOClassCallbacks_Metropolis(
    int oClass, void *update, void *deferred, void *create);                    /* 0x52f4f0 */
extern void effect1a91Update_Metropolis(void *moby);                            /* 0x416bd8 */
extern int effect1a91DeferredSpawnOrRelinkChild_Metropolis(void *moby);          /* 0x416538, VU */
extern void *effect1a91CreateFromEvent_Metropolis(void *a, void *b, void *event); /* 0x416130 */
extern void effect1a1bUpdate_Metropolis(void *moby);                            /* 0x3f9530 */
extern int effect1a1bDeferredTargetSearch_Metropolis(void *moby);               /* 0x3f89e0 */
extern void *effect1a1bCreateFromEvent_Metropolis(void *a, void *b, void *event); /* 0x3f93b8 */
extern float collSampleRaisedPointLineHit_Metropolis(
    const float *point, int a, int b, float raise);                             /* 0x476108 */
extern void *family2ObjectAllocOutgoingPacket_Metropolis(void);                 /* 0x531000 */
extern unsigned long long func_0x00197588(int kind);                            /* 0x197588 */
extern int family2ObjectBuildPacketHeader_Metropolis(
    int kind, unsigned long long id, int tag, int type, void *packet);           /* 0x530fc8 */
extern void memFill32_Metropolis(void *dst, int value, int bytes);              /* 0x451c90 */

extern unsigned char *g_effectControllerGameState; /* 0x2417c0 -- pointer, enable byte +0x18d */
extern unsigned char g_effectNetworkEnabled;       /* 0x1a5fb8 */
extern int g_family2PacketTag;                      /* 0x1a5f78 */
extern unsigned short *g_effectPathLists[];         /* 0x28eaa0 */
extern int g_effectPathListMaxIndex;                /* 0x248618 */
extern unsigned char *vaBEGIN_MOBY_PTR_Metropolis; /* 0x2485dc -- pointer */

#define MOBY_POSITION       0x0010
#define MOBY_CLASS          0x0024
#define MOBY_STATE          0x0020
#define MOBY_UPDATE_DIST    0x0030
#define MOBY_MODE_BITS      0x0034
#define MOBY_PVAR           0x0068
#define MOBY_COLL_DATA      0x0098

#define CLASS_COLLISION     0x0010
#define CLASS_MODE_BITS     0x0044

#define PV_TEAM_CONTROL_SLOT    0x0290
#define PV_RUNTIME_SCRATCH      0x0294
#define PV_CONTROLLER_LIFECYCLE 0x02A0
#define PV_DEFERRED_STATE       0x02A4
#define PV_SOUND_HANDLE         0x02AC
#define PV_RESPAWN_TIMER        0x02B0
#define PV_PATH_LIST_INDEX      0x0464

/* effectPathControllerUpdate1a91And1a1b  1400 bytes / 350 instructions
 * contract : (void *moby) -> void
 * confidence: high
 *            branch-likely terminators, and packet back-patching are hand-scheduled
 * matchable: unlikely -- four duplicated callback registrations, two duplicated path scans,
 *            branch-likely terminators, and packet back-patching are hand-scheduled
 * risks    : the controller enable byte's broader game-state meaning is unresolved
 *
 * ## TEAM SLOT -1 PLUS STATE ZERO IS A ONE-WAY SPECIAL INITIALIZER
 *
 * It requires game-state byte `[*0x2417c0 + 0x18d]`, otherwise deletes immediately. Success
 * tracks the controller, moves it to state `0x26`, disables collision/mode `0x1000`, registers
 * both oClass callback maps, clears its sound handle, tracks every path-list moby, and returns.
 * The ordinary lifecycle-zero initializer instead enters lifecycle 1, ground-snaps to hit+0.6,
 * performs the separately emitted copy of the same path scan, then continues into state upkeep.
 *
 * ## NETWORKED LIFECYCLE PROMOTION HAS A HIDDEN PACKET ARGUMENT
 *
 * `family2ObjectBuildPacketHeader` consumes the packet in `$8`; Ghidra stops at `$7`. When
 * networking is enabled, lifecycle 1 allocates a packet containing `(moby-base)>>8`; allocation
 * failure returns without promotion. Offline promotion skips the packet. Both paths set lifecycle
 * 2, register both callback maps, clear the timer, and restore class collision/mode.
 *
 * ## THE LIFECYCLE-1 STORE BEFORE MEMFILL IS DEAD
 *
 * State `0x25` increments its timer after delete and resets after the new value reaches 501.
 * State `0x27` resets immediately. Both write lifecycle 1 and then clear 0x1d8 bytes starting at
 * `+0x294`, which includes lifecycle `+0x2a0`; final lifecycle is therefore zero. State `0x27`
 * writes 2 later only if packet allocation succeeds. Preserve this order in any byte-match pass.
 */
void effectPathControllerUpdate1a91And1a1b_Metropolis(void *mobyPtr)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *pvars = *(unsigned char **)(moby + MOBY_PVAR);
    int teamSlot = *(int *)(pvars + PV_TEAM_CONTROL_SLOT);
    int lifecycle;

    if (teamSlot == -1 && moby[MOBY_STATE] == 0) {
        int pathIndex;
        unsigned short *entry;
        if (*(signed char *)(g_effectControllerGameState + 0x18D) == 0) {
            vaMobyDeleteFunc_Metropolis(moby);
            return;
        }
        mobyRegisterTrackedMoby_Metropolis(moby, -1);
        moby[MOBY_STATE] = 0x26;
        *(int *)(pvars + PV_CONTROLLER_LIFECYCLE) = 2;
        *(void **)(moby + MOBY_COLL_DATA) = 0;
        {
            unsigned short mode = *(unsigned short *)(moby + MOBY_MODE_BITS);
            mode = (unsigned short)(mode | 0x0041);
            mode = (unsigned short)(mode & 0xEFFF);
            *(unsigned short *)(moby + MOBY_MODE_BITS) = mode;
        }
        soundStopHandlesForOwner_Metropolis(moby, 1);
        effectActorRegisterOClassCallbacks_Metropolis(
            0x1A91, (void *)effect1a91Update_Metropolis,
            (void *)effect1a91DeferredSpawnOrRelinkChild_Metropolis,
            (void *)effect1a91CreateFromEvent_Metropolis);
        effectActorRegisterOClassCallbacks_Metropolis(
            0x1A1B, (void *)effect1a1bUpdate_Metropolis,
            (void *)effect1a1bDeferredTargetSearch_Metropolis,
            (void *)effect1a1bCreateFromEvent_Metropolis);
        *(int *)(pvars + PV_SOUND_HANDLE) = -1;

        pathIndex = *(int *)(pvars + PV_PATH_LIST_INDEX);
        entry = g_effectPathLists[pathIndex]; /* retail loads before validating pathIndex */
        while ((pathIndex & 0xFF) != 0xFF && pathIndex <= g_effectPathListMaxIndex &&
               entry != 0) {
            unsigned short encoded;
            unsigned char *child;
            if ((short)entry[-1] < 0 && entry != g_effectPathLists[pathIndex]) return;
            encoded = *entry;
            child = vaBEGIN_MOBY_PTR_Metropolis + ((encoded & 0x7FFF) << 8);
            if (child == 0) return;
            entry++;
            mobyRegisterTrackedMoby_Metropolis(child, -1);
            pathIndex = *(int *)(pvars + PV_PATH_LIST_INDEX);
        }
        return;
    }

    lifecycle = *(int *)(pvars + PV_CONTROLLER_LIFECYCLE);
    if (lifecycle == 0) {
        int pathIndex;
        unsigned short *entry;
        if (*(signed char *)(g_effectControllerGameState + 0x18D) == 0) {
            vaMobyDeleteFunc_Metropolis(moby);
            return;
        }
        *(int *)(pvars + PV_SOUND_HANDLE) = -1;
        mobyRegisterTrackedMoby_Metropolis(moby, -1);
        *(int *)(pvars + PV_CONTROLLER_LIFECYCLE) = 1;
        moby[MOBY_UPDATE_DIST] = 0xFF;
        effectActorRegisterOClassCallbacks_Metropolis(
            0x1A91, (void *)effect1a91Update_Metropolis,
            (void *)effect1a91DeferredSpawnOrRelinkChild_Metropolis,
            (void *)effect1a91CreateFromEvent_Metropolis);
        effectActorRegisterOClassCallbacks_Metropolis(
            0x1A1B, (void *)effect1a1bUpdate_Metropolis,
            (void *)effect1a1bDeferredTargetSearch_Metropolis,
            (void *)effect1a1bCreateFromEvent_Metropolis);
        *(float *)(moby + MOBY_POSITION + 8) =
            collSampleRaisedPointLineHit_Metropolis(
                (const float *)(moby + MOBY_POSITION), 0, 0, 0.5f) + 0.600000024f;

        pathIndex = *(int *)(pvars + PV_PATH_LIST_INDEX);
        entry = g_effectPathLists[pathIndex];
        while ((pathIndex & 0xFF) != 0xFF && pathIndex <= g_effectPathListMaxIndex &&
               entry != 0) {
            unsigned short encoded;
            unsigned char *child;
            if ((short)entry[-1] < 0 && entry != g_effectPathLists[pathIndex]) break;
            encoded = *entry;
            child = vaBEGIN_MOBY_PTR_Metropolis + ((encoded & 0x7FFF) << 8);
            if (child == 0) break;
            entry++;
            mobyRegisterTrackedMoby_Metropolis(child, -1);
            pathIndex = *(int *)(pvars + PV_PATH_LIST_INDEX);
        }
    } else if (lifecycle == 1) {
        if (g_effectNetworkEnabled != 0) {
            int *packet = (int *)family2ObjectAllocOutgoingPacket_Metropolis();
            int header;
            int *payload;
            unsigned long long id;
            if (packet == 0) return;
            id = func_0x00197588(2);
            header = family2ObjectBuildPacketHeader_Metropolis(
                0, id, g_family2PacketTag + 500, 0x1A91, packet);
            payload = (int *)((unsigned char *)packet + header);
            payload[0] = (int)(((unsigned char *)moby - vaBEGIN_MOBY_PTR_Metropolis) >> 8);
            packet[0] = header + 4;
            *(int *)(pvars + PV_CONTROLLER_LIFECYCLE) = 2;
            effectActorRegisterOClassCallbacks_Metropolis(
                0x1A91, (void *)effect1a91Update_Metropolis,
                (void *)effect1a91DeferredSpawnOrRelinkChild_Metropolis,
                (void *)effect1a91CreateFromEvent_Metropolis);
            effectActorRegisterOClassCallbacks_Metropolis(
                0x1A1B, (void *)effect1a1bUpdate_Metropolis,
                (void *)effect1a1bDeferredTargetSearch_Metropolis,
                (void *)effect1a1bCreateFromEvent_Metropolis);
            *(int *)(pvars + PV_RESPAWN_TIMER) = 0;
        } else {
            effectActorRegisterOClassCallbacks_Metropolis(
                0x1A91, (void *)effect1a91Update_Metropolis,
                (void *)effect1a91DeferredSpawnOrRelinkChild_Metropolis,
                (void *)effect1a91CreateFromEvent_Metropolis);
            effectActorRegisterOClassCallbacks_Metropolis(
                0x1A1B, (void *)effect1a1bUpdate_Metropolis,
                (void *)effect1a1bDeferredTargetSearch_Metropolis,
                (void *)effect1a1bCreateFromEvent_Metropolis);
            *(int *)(pvars + PV_RESPAWN_TIMER) = 0;
            *(int *)(pvars + PV_CONTROLLER_LIFECYCLE) = 2;
        }
        {
            unsigned char *pclass = *(unsigned char **)(moby + MOBY_CLASS);
            unsigned short mode = *(unsigned short *)(moby + MOBY_MODE_BITS);
            mode = (unsigned short)(mode & 0xFFBE);
            *(unsigned short *)(moby + MOBY_MODE_BITS) = mode;
            mode = (unsigned short)(mode |
                (*(unsigned short *)(pclass + CLASS_MODE_BITS) & 0x1000));
            *(unsigned short *)(moby + MOBY_MODE_BITS) = mode;
            *(void **)(moby + MOBY_COLL_DATA) = *(void **)(pclass + CLASS_COLLISION);
        }
    }

    if (moby[MOBY_STATE] == 0x25) {
        int timer;
        vaMobyDeleteFunc_Metropolis(moby);
        timer = *(int *)(pvars + PV_RESPAWN_TIMER) + 1;
        *(int *)(pvars + PV_RESPAWN_TIMER) = timer;
        if (timer >= 501) {
            *(int *)(pvars + PV_RESPAWN_TIMER) = 0;
            moby[MOBY_STATE] = 0;
            *(int *)(pvars + PV_DEFERRED_STATE) = 0;
            *(int *)(pvars + PV_CONTROLLER_LIFECYCLE) = 1; /* cleared below */
            memFill32_Metropolis(pvars + PV_RUNTIME_SCRATCH, 0, 0x1D8);
        }
    }

    if (moby[MOBY_STATE] == 0x27) {
        int *packet;
        int header;
        int *payload;
        unsigned long long id;
        *(int *)(pvars + PV_RESPAWN_TIMER) = 0;
        moby[MOBY_STATE] = 0;
        *(int *)(pvars + PV_DEFERRED_STATE) = 0;
        *(int *)(pvars + PV_CONTROLLER_LIFECYCLE) = 1; /* cleared by memFill */
        memFill32_Metropolis(pvars + PV_RUNTIME_SCRATCH, 0, 0x1D8);
        packet = (int *)family2ObjectAllocOutgoingPacket_Metropolis();
        if (packet == 0) return;
        id = func_0x00197588(2);
        header = family2ObjectBuildPacketHeader_Metropolis(
            0, id, g_family2PacketTag + 500, 0x1A91, packet);
        payload = (int *)((unsigned char *)packet + header);
        payload[0] = (int)(((unsigned char *)moby - vaBEGIN_MOBY_PTR_Metropolis) >> 8);
        packet[0] = header + 4;
        *(int *)(pvars + PV_CONTROLLER_LIFECYCLE) = 2;
        effectActorRegisterOClassCallbacks_Metropolis(
            0x1A91, (void *)effect1a91Update_Metropolis,
            (void *)effect1a91DeferredSpawnOrRelinkChild_Metropolis,
            (void *)effect1a91CreateFromEvent_Metropolis);
        effectActorRegisterOClassCallbacks_Metropolis(
            0x1A1B, (void *)effect1a1bUpdate_Metropolis,
            (void *)effect1a1bDeferredTargetSearch_Metropolis,
            (void *)effect1a1bCreateFromEvent_Metropolis);
        *(int *)(pvars + PV_RESPAWN_TIMER) = 0;
        {
            unsigned char *pclass = *(unsigned char **)(moby + MOBY_CLASS);
            unsigned short mode = *(unsigned short *)(moby + MOBY_MODE_BITS);
            mode = (unsigned short)(mode & 0xFFBE);
            *(unsigned short *)(moby + MOBY_MODE_BITS) = mode;
            mode = (unsigned short)(mode |
                (*(unsigned short *)(pclass + CLASS_MODE_BITS) & 0x1000));
            *(unsigned short *)(moby + MOBY_MODE_BITS) = mode;
            *(void **)(moby + MOBY_COLL_DATA) = *(void **)(pclass + CLASS_COLLISION);
        }
    }
}
