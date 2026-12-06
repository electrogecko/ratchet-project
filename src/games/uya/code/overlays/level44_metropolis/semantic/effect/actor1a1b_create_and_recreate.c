/* 1a1b event creation and packet-backed recreation
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void memFill32_Metropolis(void *dst, int value, int bytes);              /* 0x451c90 */
extern void *family2ObjectAllocOutgoingPacket_Metropolis(void);                 /* 0x531000 */
extern unsigned long long func_0x00197588(int kind);                            /* 0x197588 */
extern int family2ObjectBuildPacketHeader_Metropolis(
    int kind, unsigned long long id, int tag, int type, void *packet);           /* 0x530fc8 */
extern void effectActorRegisterOClassCallbacks_Metropolis(
    int oClass, void *update, void *deferred, void *create);                    /* 0x52f4f0 */
extern void effect1a1bUpdate_Metropolis(void *moby);                            /* 0x3e9530 */
extern int effect1a1bDeferredTargetSearch_Metropolis(void *moby);               /* 0x3f89e0 */
extern void *effect1a1bCreateFromEvent_Metropolis(void *a, void *b, void *event); /* 0x3e93b8 */
extern int family2ObjectIsLocalOwner_Metropolis(void *event);                   /* 0x530fb0 */
extern void *family2ObjectCreateOrReuseMoby_Metropolis(
    int oClass, int eventUid, int eventObject, int localOwner, int eventSequence); /* 0x531248 */
extern void effectPulseChildrenForParent_Metropolis(void *moby, int oClass);    /* 0x3c9218 */
extern void attachedMoby10aePulseChildrenForParent_Metropolis(
    void *moby, int oClass);                                                     /* 0x408138 */
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(void *moby);           /* 0x46d628 */

extern unsigned char *vaBEGIN_MOBY_PTR_Metropolis; /* 0x2485dc -- pointer */
extern int g_family2PacketTag;                      /* 0x1a5f78 */
extern int *g_vaMissionDefCount;                    /* 0x2412a0 -- pointer */

#define MOBY_POSITION       0x0010
#define MOBY_STATE          0x0020
#define MOBY_CLASS          0x0024
#define MOBY_UPDATE_DIST    0x0030
#define MOBY_DRAW_DIST      0x0032
#define MOBY_MODE_BITS      0x0034
#define MOBY_PVAR           0x0068
#define MOBY_FIELD_62       0x0062
#define MOBY_COLL_DATA      0x0098

#define CLASS_COLLISION     0x0010
#define CLASS_MODE_BITS     0x0044

#define PV_LIFECYCLE_STATE      0x003E
#define PV_RUNTIME_CLEAR        0x01F0
#define PV_CONTROLLER_LIFECYCLE 0x02A0
#define PV_DEFERRED_TARGET      0x02A4
#define PV_TEAM_CONTROL_SLOT    0x02AC

/* effect1a1bQueueRecreateFromMoby  284 bytes / 71 instructions
 * contract : (void *moby, const void *positionAndTarget) -> int
 * confidence: high
 * matchable: unlikely -- unaligned 12-byte copy and back-patched packet length are hand-shaped
 * risks    : the third word of the copied position/target record is not yet semantically named
 *
 * Clears the runtime region while preserving only team-control slot `+0x2ac`. Allocation failure
 * returns -1. Success emits moby index followed by the caller's twelve-byte record, promotes the
 * controller to lifecycle two in the callback-registration delay slot, restores team slot, and
 * returns the low word of `func_0x00197588(2)`.
 */
int effect1a1bQueueRecreateFromMoby_Metropolis(
    void *mobyPtr, const void *positionAndTarget)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *pvars = *(unsigned char **)(moby + MOBY_PVAR);
    int teamSlot = *(int *)(pvars + PV_TEAM_CONTROL_SLOT);
    int *packet;
    int header;
    int *payload;
    unsigned long long id;

    moby[MOBY_STATE] = 0;
    *(int *)(pvars + PV_DEFERRED_TARGET) = 0;
    memFill32_Metropolis(pvars + PV_RUNTIME_CLEAR, 0, 0x10C);
    packet = (int *)family2ObjectAllocOutgoingPacket_Metropolis();
    if (packet == 0) return -1;

    id = func_0x00197588(2);
    header = family2ObjectBuildPacketHeader_Metropolis(
        0, id, g_family2PacketTag + 500, 0x1A1B, packet);
    payload = (int *)((unsigned char *)packet + header);
    payload[0] = (int)((moby - vaBEGIN_MOBY_PTR_Metropolis) >> 8);
    *(unsigned long long *)(payload + 1) = *(const unsigned long long *)positionAndTarget;
    payload[3] = *(const int *)((const unsigned char *)positionAndTarget + 8);
    packet[0] = header + 0x10;
    *(int *)(pvars + PV_CONTROLLER_LIFECYCLE) = 2;
    effectActorRegisterOClassCallbacks_Metropolis(
        0x1A1B, (void *)effect1a1bUpdate_Metropolis,
        (void *)effect1a1bDeferredTargetSearch_Metropolis,
        (void *)effect1a1bCreateFromEvent_Metropolis);
    *(int *)(pvars + PV_TEAM_CONTROL_SLOT) = teamSlot;
    return (int)id;
}

/* effect1a1bCreateFromEvent  376 bytes / 94 instructions
 * contract : (void *unused0, void *unused1, void *eventRecord) -> void *
 * confidence: high
 * matchable: unlikely -- duplicated class restoration and unaligned position loads are retained
 * risks    : the saved team-control slot's upstream initializer remains unresolved
 *
 * ## CREATE/REUSE CONSUMES EVENT `+0x18` IN `$8`
 *
 * Ghidra prints only four inputs, but retail passes the event sequence as the fifth. Class mode
 * and collision are restored twice: once before copying position and again before the runtime
 * clear. The clear preserves team slot `+0x2ac`; lifecycle state `+0x3e` is then set to one.
 * Both child-pulse helpers receive oClass `0x1a1b` in `$5`, which the export omits.
 */
void *effect1a1bCreateFromEvent_Metropolis(
    void *unused0, void *unused1, void *eventRecord)
{
    unsigned char *event = (unsigned char *)eventRecord;
    unsigned char *moby;
    unsigned char *pvars;
    unsigned char *pclass;
    int localOwner;
    int teamSlot;
    unsigned short mode;
    (void)unused0;
    (void)unused1;

    localOwner = family2ObjectIsLocalOwner_Metropolis(eventRecord);
    moby = (unsigned char *)family2ObjectCreateOrReuseMoby_Metropolis(
        0x1A1B, *(int *)(event + 0x0C), *(int *)(event + 0x04),
        localOwner, *(int *)(event + 0x18));
    if (moby == 0) return 0;

    pclass = *(unsigned char **)(moby + MOBY_CLASS);
    mode = *(unsigned short *)(moby + MOBY_MODE_BITS);
    mode = (unsigned short)(mode & 0xFFBE);
    *(unsigned short *)(moby + MOBY_MODE_BITS) = mode;
    mode = (unsigned short)(mode |
        (*(unsigned short *)(pclass + CLASS_MODE_BITS) & 0x1000));
    *(unsigned short *)(moby + MOBY_MODE_BITS) = mode;
    *(void **)(moby + MOBY_COLL_DATA) = *(void **)(pclass + CLASS_COLLISION);

    *(unsigned long long *)(moby + MOBY_POSITION) =
        *(unsigned long long *)(event + 0x1C);
    *(int *)(moby + MOBY_POSITION + 8) = *(int *)(event + 0x24);
    moby[MOBY_UPDATE_DIST] = 0x7F;
    *(unsigned short *)(moby + MOBY_DRAW_DIST) = 0x007F;
    *(unsigned short *)(moby + MOBY_MODE_BITS) |= 0x0020;
    pvars = *(unsigned char **)(moby + MOBY_PVAR);
    if (*g_vaMissionDefCount >= 2) moby[MOBY_FIELD_62] = 1;

    pclass = *(unsigned char **)(moby + MOBY_CLASS);
    mode = *(unsigned short *)(moby + MOBY_MODE_BITS);
    mode = (unsigned short)(mode & 0xFFBE);
    *(unsigned short *)(moby + MOBY_MODE_BITS) = mode;
    mode = (unsigned short)(mode |
        (*(unsigned short *)(pclass + CLASS_MODE_BITS) & 0x1000));
    *(unsigned short *)(moby + MOBY_MODE_BITS) = mode;
    moby[MOBY_STATE] = 0;
    *(void **)(moby + MOBY_COLL_DATA) = *(void **)(pclass + CLASS_COLLISION);
    *(int *)(pvars + PV_DEFERRED_TARGET) = 0;
    teamSlot = *(int *)(pvars + PV_TEAM_CONTROL_SLOT);
    memFill32_Metropolis(pvars + PV_RUNTIME_CLEAR, 0, 0x10C);
    *(int *)(pvars + PV_CONTROLLER_LIFECYCLE) = 2;
    effectActorRegisterOClassCallbacks_Metropolis(
        0x1A1B, (void *)effect1a1bUpdate_Metropolis,
        (void *)effect1a1bDeferredTargetSearch_Metropolis,
        (void *)effect1a1bCreateFromEvent_Metropolis);
    *(int *)(pvars + PV_TEAM_CONTROL_SLOT) = teamSlot;
    pvars[PV_LIFECYCLE_STATE] = 1;
    effectPulseChildrenForParent_Metropolis(moby, 0x1A1B);
    attachedMoby10aePulseChildrenForParent_Metropolis(moby, 0x1A1B);
    mobyRefreshTransformBoundsAndGrid_Metropolis(moby);
    return moby;
}
