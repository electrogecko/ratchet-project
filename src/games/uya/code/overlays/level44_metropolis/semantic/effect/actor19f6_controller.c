/* 19f6/109a lifecycle controller
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void vaMobyDeleteFunc_Metropolis(void *moby);                            /* 0x46a7b0 */
extern void mobyRegisterTrackedMoby_Metropolis(void *moby, int mode);           /* 0x4dfe90 */
extern void soundStopHandlesForOwner_Metropolis(void *moby, int mode);          /* 0x4b74c8 */
extern void effectActorRegisterOClassCallbacks_Metropolis(
    int oClass, void *update, void *deferred, void *create);                    /* 0x52f4f0 */
extern void effect19f6Update_Metropolis(void *moby);                            /* 0x3cede8 */
extern void effect19f6DeferredTargetSearch_Metropolis(void *moby);              /* 0x3cea30 */
extern void *effect19f6CreateFromEvent_Metropolis(void *a, void *b, void *event); /* 0x3ce758 */
extern void effect109aUpdate_Metropolis(void *moby);                            /* 0x3e1988 */
extern void effect109aDeferredTargetSearch_Metropolis(void *moby);              /* 0x3e1508 */
extern void *effect109aCreateFromEvent_Metropolis(void *a, void *b, void *event); /* 0x3e1340 */
extern float collSampleRaisedPointLineHit_Metropolis(
    const float *point, int a, int b, float raise);                             /* 0x476108 */
extern int family2HostIsLocalOrMigratable_Metropolis(int mobyIndex);            /* 0x5314c8 */
extern void *family2ObjectAllocOutgoingPacket_Metropolis(void);                 /* 0x531000 */
extern unsigned long long func_0x00197588(int kind);                            /* 0x197588 */
extern int family2ObjectBuildPacketHeader_Metropolis(
    int kind, unsigned long long id, int tag, int type, void *packet);           /* 0x530fc8 */
extern void memFill32_Metropolis(void *dst, int value, int bytes);              /* 0x451c90 */
extern void effectEmitImpactBurst_Metropolis(
    float loA, float hiA, float loB, float hiB,
    float loC, float hiC, float loD, float hiD,
    void *moby, int count, const void *anchor, int alpha,
    int e, int f, int g, int h, int i, int j);                                  /* 0x47f8d0 */
extern void vaSoundMobyPlayFunc_Metropolis(int sound, int flags, void *moby);   /* 0x4b78b0 */

extern unsigned char *g_effectControllerGameState; /* 0x2417c0 -- pointer, enable byte +0x18d */
extern unsigned char *vaBEGIN_MOBY_PTR_Metropolis; /* 0x2485dc -- pointer */
extern int g_family2PacketTag;                      /* 0x1a5f78 */
extern int g_effectControllerPopulationPhase;       /* 0x1a5f80 */
extern unsigned char g_effectDefaultAnchor[];       /* 0x242ab0 */

#define MOBY_POSITION       0x0010
#define MOBY_STATE          0x0020
#define MOBY_CLASS          0x0024
#define MOBY_UPDATE_DIST    0x0030
#define MOBY_MODE_BITS      0x0034
#define MOBY_PVAR           0x0068
#define MOBY_COLL_DATA      0x0098

#define CLASS_COLLISION     0x0010
#define CLASS_MODE_BITS     0x0044

#define PV_TEAM_CONTROL_SLOT    0x01A0
#define PV_RUNTIME_CLEAR        0x01A4
#define PV_LIFECYCLE_MODE       0x01B0
#define PV_TARGET_SEARCH_STATE  0x01B4
#define PV_RESPAWN_TIMER        0x01C0
#define PV_LINKED_SETUP_INDEX   0x01D0
#define PV_POPULATION_GATE      0x01D8

/* effect19f6ControllerUpdate  1504 bytes / 376 instructions
 * contract : (void *moby) -> void
 * confidence: high
 *            visibly hand-scheduled
 * matchable: unlikely -- duplicated callback maps, packet back-patching, and delayed stores are
 *            visibly hand-scheduled
 * risks    : the broad meanings of the enable byte and population-phase gate remain unresolved
 *
 * ## TEAM SLOT -1 PLUS STATE ZERO IS A DISTINCT ONE-WAY INITIALIZER
 *
 * A disabled controller deletes its optional linked setup moby and then itself. When enabled, it
 * enters state `0x26`, lifecycle 2, registers both actor callback maps, and disables only the
 * controller; the linked moby is tracked but not disabled in this special path. Ordinary
 * lifecycle-zero setup ground-snaps directly to the sampled Z (there is no `+0.6` used by the
 * 1a91 controller), then disables both controller and linked setup moby.
 *
 * ## HOST PROMOTION BUILDS A FIVE-INPUT PACKET HEADER
 *
 * Ghidra loses the packet carried in `$8`. Host/local-migratable lifecycle-one controllers emit a
 * four-byte moby-index payload. Non-host controllers perform the same callback promotion without
 * a packet. Both branches can delete early when `+0x1d8 == 1` and global phase exceeds two.
 *
 * ## BOTH RESET PATHS ERASE THEIR LIFECYCLE-ONE STORE
 *
 * The 0x48-byte clear begins at `+0x1a4` and includes lifecycle `+0x1b0`. State `0x25` therefore
 * finishes at lifecycle zero after its 501-frame reset. State `0x27` also reaches zero first, and
 * only returns to lifecycle two if outgoing-packet allocation succeeds.
 */
void effect19f6ControllerUpdate_Metropolis(void *mobyPtr)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *pvars = *(unsigned char **)(moby + MOBY_PVAR);
    int teamSlot = *(int *)(pvars + PV_TEAM_CONTROL_SLOT);
    int lifecycle;

    if (teamSlot == -1 && moby[MOBY_STATE] == 0) {
        int linkedIndex = *(int *)(pvars + PV_LINKED_SETUP_INDEX);
        if (*(signed char *)(g_effectControllerGameState + 0x18D) == 0) {
            if (linkedIndex != -1) {
                vaMobyDeleteFunc_Metropolis(
                    vaBEGIN_MOBY_PTR_Metropolis + linkedIndex * 0x100);
            }
            vaMobyDeleteFunc_Metropolis(moby);
            return;
        }
        mobyRegisterTrackedMoby_Metropolis(moby, -1);
        moby[MOBY_STATE] = 0x26;
        *(int *)(pvars + PV_LIFECYCLE_MODE) = 2;
        effectActorRegisterOClassCallbacks_Metropolis(
            0x19F6, (void *)effect19f6Update_Metropolis,
            (void *)effect19f6DeferredTargetSearch_Metropolis,
            (void *)effect19f6CreateFromEvent_Metropolis);
        effectActorRegisterOClassCallbacks_Metropolis(
            0x109A, (void *)effect109aUpdate_Metropolis,
            (void *)effect109aDeferredTargetSearch_Metropolis,
            (void *)effect109aCreateFromEvent_Metropolis);
        if (linkedIndex != -1) {
            mobyRegisterTrackedMoby_Metropolis(
                vaBEGIN_MOBY_PTR_Metropolis + linkedIndex * 0x100, -1);
        }
        *(void **)(moby + MOBY_COLL_DATA) = 0;
        {
            unsigned short mode = *(unsigned short *)(moby + MOBY_MODE_BITS);
            mode = (unsigned short)(mode | 0x0041);
            mode = (unsigned short)(mode & 0xEFFF);
            *(unsigned short *)(moby + MOBY_MODE_BITS) = mode;
        }
        soundStopHandlesForOwner_Metropolis(moby, 1);
        return;
    }

    lifecycle = *(int *)(pvars + PV_LIFECYCLE_MODE);
    if (lifecycle == 0) {
        int linkedIndex = *(int *)(pvars + PV_LINKED_SETUP_INDEX);
        if (*(signed char *)(g_effectControllerGameState + 0x18D) == 0) {
            if (linkedIndex != -1) {
                vaMobyDeleteFunc_Metropolis(
                    vaBEGIN_MOBY_PTR_Metropolis + linkedIndex * 0x100);
            }
            vaMobyDeleteFunc_Metropolis(moby);
            return;
        }
        mobyRegisterTrackedMoby_Metropolis(moby, -1);
        effectActorRegisterOClassCallbacks_Metropolis(
            0x19F6, (void *)effect19f6Update_Metropolis,
            (void *)effect19f6DeferredTargetSearch_Metropolis,
            (void *)effect19f6CreateFromEvent_Metropolis);
        effectActorRegisterOClassCallbacks_Metropolis(
            0x109A, (void *)effect109aUpdate_Metropolis,
            (void *)effect109aDeferredTargetSearch_Metropolis,
            (void *)effect109aCreateFromEvent_Metropolis);
        *(int *)(pvars + PV_LIFECYCLE_MODE) = 1;
        *(float *)(moby + MOBY_POSITION + 8) =
            collSampleRaisedPointLineHit_Metropolis(
                (const float *)(moby + MOBY_POSITION), 0, 0, 0.5f);
        *(void **)(moby + MOBY_COLL_DATA) = 0;
        moby[MOBY_UPDATE_DIST] = 0xFF;
        {
            unsigned short mode = *(unsigned short *)(moby + MOBY_MODE_BITS);
            mode = (unsigned short)(mode | 0x0041);
            mode = (unsigned short)(mode & 0xEFFF);
            *(unsigned short *)(moby + MOBY_MODE_BITS) = mode;
        }
        soundStopHandlesForOwner_Metropolis(moby, 1);
        if (linkedIndex != -1) {
            unsigned char *linked = vaBEGIN_MOBY_PTR_Metropolis + linkedIndex * 0x100;
            unsigned short mode;
            mobyRegisterTrackedMoby_Metropolis(linked, -1);
            mode = *(unsigned short *)(linked + MOBY_MODE_BITS);
            mode = (unsigned short)(mode | 0x0041);
            mode = (unsigned short)(mode & 0xEFFF);
            *(unsigned short *)(linked + MOBY_MODE_BITS) = mode;
            *(void **)(linked + MOBY_COLL_DATA) = 0;
            soundStopHandlesForOwner_Metropolis(linked, 1);
        }
    } else {
        int isHost = family2HostIsLocalOrMigratable_Metropolis(
            (int)((moby - vaBEGIN_MOBY_PTR_Metropolis) >> 8));
        if (lifecycle == 1) {
            if (*(int *)(pvars + PV_POPULATION_GATE) == 1 &&
                g_effectControllerPopulationPhase > 2) {
                vaMobyDeleteFunc_Metropolis(moby);
                return;
            }
            if (isHost) {
                int *packet = (int *)family2ObjectAllocOutgoingPacket_Metropolis();
                int header;
                int *payload;
                unsigned long long id;
                if (packet == 0) return;
                id = func_0x00197588(2);
                header = family2ObjectBuildPacketHeader_Metropolis(
                    0, id, g_family2PacketTag + 500, 0x19F6, packet);
                payload = (int *)((unsigned char *)packet + header);
                payload[0] = (int)((moby - vaBEGIN_MOBY_PTR_Metropolis) >> 8);
                packet[0] = header + 4;
                *(int *)(pvars + PV_LIFECYCLE_MODE) = 2;
            }
            effectActorRegisterOClassCallbacks_Metropolis(
                0x19F6, (void *)effect19f6Update_Metropolis,
                (void *)effect19f6DeferredTargetSearch_Metropolis,
                (void *)effect19f6CreateFromEvent_Metropolis);
            effectActorRegisterOClassCallbacks_Metropolis(
                0x109A, (void *)effect109aUpdate_Metropolis,
                (void *)effect109aDeferredTargetSearch_Metropolis,
                (void *)effect109aCreateFromEvent_Metropolis);
            *(int *)(pvars + PV_RESPAWN_TIMER) = 0;
            if (!isHost) *(int *)(pvars + PV_LIFECYCLE_MODE) = 2;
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

    if (moby[MOBY_STATE] == 0x25) {
        int timer;
        effectEmitImpactBurst_Metropolis(
            3.0f, 7.0f, 4.0f, 7.0f, -1.0f, -1.0f, 1.0f, 1.0f,
            moby, 15, g_effectDefaultAnchor, 0xFF, 180, 0, 0, 35, 0, 3);
        vaSoundMobyPlayFunc_Metropolis(2, 0, moby);
        vaMobyDeleteFunc_Metropolis(moby);
        timer = *(int *)(pvars + PV_RESPAWN_TIMER) + 1;
        *(int *)(pvars + PV_RESPAWN_TIMER) = timer;
        if (timer >= 501) {
            *(int *)(pvars + PV_RESPAWN_TIMER) = 0;
            moby[MOBY_STATE] = 0;
            *(int *)(pvars + PV_TARGET_SEARCH_STATE) = 0;
            *(int *)(pvars + PV_LIFECYCLE_MODE) = 1; /* cleared below */
            memFill32_Metropolis(pvars + PV_RUNTIME_CLEAR, 0, 0x48);
        }
    }

    if (moby[MOBY_STATE] == 0x27) {
        int *packet;
        int header;
        int *payload;
        unsigned long long id;
        *(int *)(pvars + PV_RESPAWN_TIMER) = 0;
        moby[MOBY_STATE] = 0;
        *(int *)(pvars + PV_TARGET_SEARCH_STATE) = 0;
        *(int *)(pvars + PV_LIFECYCLE_MODE) = 1; /* cleared below */
        memFill32_Metropolis(pvars + PV_RUNTIME_CLEAR, 0, 0x48);
        packet = (int *)family2ObjectAllocOutgoingPacket_Metropolis();
        if (packet == 0) return;
        id = func_0x00197588(2);
        header = family2ObjectBuildPacketHeader_Metropolis(
            0, id, g_family2PacketTag + 500, 0x19F6, packet);
        payload = (int *)((unsigned char *)packet + header);
        payload[0] = (int)((moby - vaBEGIN_MOBY_PTR_Metropolis) >> 8);
        packet[0] = header + 4;
        *(int *)(pvars + PV_LIFECYCLE_MODE) = 2;
        effectActorRegisterOClassCallbacks_Metropolis(
            0x19F6, (void *)effect19f6Update_Metropolis,
            (void *)effect19f6DeferredTargetSearch_Metropolis,
            (void *)effect19f6CreateFromEvent_Metropolis);
        effectActorRegisterOClassCallbacks_Metropolis(
            0x109A, (void *)effect109aUpdate_Metropolis,
            (void *)effect109aDeferredTargetSearch_Metropolis,
            (void *)effect109aCreateFromEvent_Metropolis);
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
