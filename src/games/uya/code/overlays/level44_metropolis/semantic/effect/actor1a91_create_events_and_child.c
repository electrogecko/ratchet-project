/* 1a91 event creation/processing and its 1c5e visual child creator
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 { float x, y, z, w; } Vec4;

extern int family2ObjectIsLocalOwner_Metropolis(void *event);                     /* 0x530fb0 */
extern void *family2ObjectCreateOrReuseMoby_Metropolis(
    int oClass, int eventUid, int eventObject, int localOwner, int eventSequence); /* 0x531248 */
extern void memFill32_Metropolis(void *dst, int value, int bytes);                /* 0x451c90 */
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(void *moby);             /* 0x46d628 */
extern void mobyAttitudeSetControllerTuning_Metropolis(
    void *moby, float a, float b, float c, float d);                              /* 0x485868 */
extern void mobySetStateAndRememberPrevious_Metropolis(
    void *moby, int state, int previous);                                         /* 0x475180 */
extern void *family2ObjectFreeQueuedPacket_Metropolis(void *packet, void **head); /* 0x531110 */
extern void family2ObjectReleaseForMobyAndQueuePacket_Metropolis(void *moby);     /* 0x5313b8 */
extern void family2ObjectUnregisterActiveActorTarget_Metropolis(int actorUid);    /* 0x52f8f0 */
extern void vaSoundMobyPlayFunc_Metropolis(int sound, int flags, void *moby);     /* 0x4b78b0 */
extern void soundStopHandle_Metropolis(int handle);                              /* 0x4b7558 */
extern void soundStopHandlesForOwner_Metropolis(void *moby, int mode);           /* 0x4b74c8 */
extern void effectEmitImpactBurst_Metropolis(
    float loA, float hiA, float loB, float hiB,
    float loC, float hiC, float loD, float hiD,
    void *moby, int count, const void *anchor, int alpha,
    int e, int f, int g, int h, int i, int j);                                   /* 0x47f8d0 */
extern void *vaMobyCreateFunc_Metropolis(int oClass, int pvarBytes);             /* 0x46a400 */
extern void mobyGetColorRgb_Metropolis(void *moby, int *red, int *green, int *blue); /* 0x46c8f0 */

extern int *g_vaMissionDefCount;                     /* 0x2412a0 -- pointer to count */
extern int g_family2PacketTag;                       /* 0x1a5f78 */
extern unsigned char g_effectDefaultAnchor[];        /* 0x242ab0 */
extern unsigned char g_soundHandleRecords[];         /* 0x1fe1a0, stride 0x80 */

#define MOBY_POSITION       0x0010
#define MOBY_STATE          0x0020
#define MOBY_UPDATE_DIST    0x0030
#define MOBY_DRAW_DIST      0x0032
#define MOBY_MODE_BITS      0x0034
#define MOBY_FIELD_62       0x0062
#define MOBY_PVAR           0x0068
#define MOBY_GUBER          0x0090
#define MOBY_COLL_DATA      0x0098
#define MOBY_PARENT         0x00B8

#define GUBER_PACKET_HEAD   0x0038

#define PV_PATH_PROGRESS        0x0030
#define PV_PATH_PROGRESS_SHORT  0x0034
#define PV_DEFAULT_SCALE_A      0x01A8
#define PV_DEFAULT_SCALE_B      0x01AC
#define PV_DEFAULT_SCALE_C      0x01B0
#define PV_CONTROLLER_LIFECYCLE 0x02A0
#define PV_DEFERRED_STATE       0x02A4
#define PV_SOUND_HANDLE         0x02AC
#define PV_RESPAWN_TIMER        0x02B0
#define PV_SAVED_FLOAT_2B4      0x02B4
#define PV_SAVED_FLOAT_2B8      0x02B8
#define PV_SAVED_WORD_2C0       0x02C0
#define PV_TARGET_POSITION      0x02D0
#define PV_RUNTIME_SCRATCH      0x0294
#define PV_DEFERRED_TIMEOUT     0x044C
#define PV_ACTOR_PATH_INDEX     0x0450
#define PV_SAVED_WORD_454       0x0454
#define PV_SAVED_WORD_464       0x0464
#define PV_SAVED_WORD_468       0x0468

#define PACKET_TYPE             0x0008
#define PACKET_TAG              0x0010
#define PACKET_SUBTYPE          0x0014
#define PACKET_PAYLOAD          0x0018
#define PACKET_NEXT             0x0084

/* effect1a91CreateFromEvent  440 bytes / 110 instructions
 * contract : (void *unused0, void *unused1, void *eventRecord) -> void *
 * confidence: high
 * matchable: unknown
 * risks    : six preserved setup fields do not yet have stable semantic names
 *
 * ## THE CREATE/REUSE CALL HAS A HIDDEN FIFTH INTEGER ARGUMENT
 *
 * Event `+0x18` is placed in `$8`, after oClass, `+0x0c`, `+0x04`, and the local-owner result.
 * Ghidra stops at `$7`. Local-owner testing happens first rather than inside an unspecified C
 * argument-evaluation order.
 *
 * ## THE 0x1d8-BYTE CLEAR IS SURGICAL, NOT A FULL PVAR RESET
 *
 * Retail saves floats `+0x2b4/+0x2b8`, words `+0x2c0/+0x454/+0x464/+0x468`, and timeout
 * `+0x44c`, clears `+0x294..+0x46b`, then restores all seven. Timeout is clamped to at least
 * 100. The initial progress is truncated toward zero into the short at `+0x34`; Ghidra's FCSR
 * rounding branches are spurious.
 *
 * ## CONTROLLER TUNING IS MOBY PLUS FOUR FLOATS
 *
 * `$4` is the created moby while `$f12..$f15` hold four independent constants. This cross-check
 * corrected the batch-116 109a call, which had omitted the moby despite its explicit delay-slot
 * move into `$4`.
 */
void *effect1a91CreateFromEvent_Metropolis(
    void *unused0, void *unused1, void *eventRecord)
{
    unsigned char *event = (unsigned char *)eventRecord;
    unsigned char *moby;
    unsigned char *pvars;
    int localOwner;
    int timeout;
    float saved2b4, saved2b8;
    int saved2c0, saved454, saved464, saved468;
    (void)unused0;
    (void)unused1;

    localOwner = family2ObjectIsLocalOwner_Metropolis(eventRecord);
    moby = (unsigned char *)family2ObjectCreateOrReuseMoby_Metropolis(
        0x1A91, *(int *)(event + 0x0C), *(int *)(event + 0x04),
        localOwner, *(int *)(event + 0x18));
    if (moby == 0) return 0;

    moby[MOBY_UPDATE_DIST] = 0x7F;
    *(unsigned short *)(moby + MOBY_DRAW_DIST) = 0x007F;
    *(unsigned short *)(moby + MOBY_MODE_BITS) |= 0x0020;
    pvars = *(unsigned char **)(moby + MOBY_PVAR);
    if (*g_vaMissionDefCount >= 2) moby[MOBY_FIELD_62] = 1;
    *(int *)(pvars + PV_RESPAWN_TIMER) = 0;
    moby[MOBY_STATE] = 0;
    *(int *)(pvars + PV_DEFERRED_STATE) = 0;

    timeout = *(int *)(pvars + PV_DEFERRED_TIMEOUT);
    saved2b4 = *(float *)(pvars + PV_SAVED_FLOAT_2B4);
    saved2b8 = *(float *)(pvars + PV_SAVED_FLOAT_2B8);
    saved2c0 = *(int *)(pvars + PV_SAVED_WORD_2C0);
    saved454 = *(int *)(pvars + PV_SAVED_WORD_454);
    saved464 = *(int *)(pvars + PV_SAVED_WORD_464);
    saved468 = *(int *)(pvars + PV_SAVED_WORD_468);
    if (timeout < 100) timeout = 100;

    memFill32_Metropolis(pvars + PV_RUNTIME_SCRATCH, 0, 0x1D8);
    *(float *)(pvars + PV_SAVED_FLOAT_2B4) = saved2b4;
    *(float *)(pvars + PV_SAVED_FLOAT_2B8) = saved2b8;
    *(int *)(pvars + PV_SAVED_WORD_2C0) = saved2c0;
    *(int *)(pvars + PV_SAVED_WORD_454) = saved454;
    *(int *)(pvars + PV_SAVED_WORD_464) = saved464;
    *(int *)(pvars + PV_SAVED_WORD_468) = saved468;
    *(int *)(pvars + PV_CONTROLLER_LIFECYCLE) = 2;

    mobyRefreshTransformBoundsAndGrid_Metropolis(moby);
    mobyAttitudeSetControllerTuning_Metropolis(
        moby, 0.00083333335f, 0.050000004f, 0.00174532935f, 0.104719765f);
    *(unsigned short *)(pvars + PV_PATH_PROGRESS_SHORT) =
        (unsigned short)(int)saved2b4;
    *(float *)(pvars + PV_DEFAULT_SCALE_C) = 1.3f;
    *(float *)(pvars + PV_DEFAULT_SCALE_B) = 2.5f;
    *(float *)(pvars + PV_DEFAULT_SCALE_A) = 1.0f;
    *(int *)(pvars + PV_DEFERRED_TIMEOUT) = timeout;
    *(float *)(pvars + PV_PATH_PROGRESS) = saved2b4;
    return moby;
}

/* effect1a91ProcessActorEvents  588 bytes / 147 instructions
 * contract : (int actorUid, void *moby) -> void
 * confidence: high
 * matchable: unknown
 * risks    : event type/subtype names are not present in the overlay
 *
 * ## FUTURE-TAG AND UNKNOWN-SUBTYPE PACKETS ARE SKIPPED, NOT FREED
 *
 * A packet whose `+0x10` tag exceeds global `0x1a5f78` advances through its `+0x84` link. Type
 * one accepts subtype zero (target XYZ) and one (path index); every other subtype is likewise
 * advanced without unlinking. Known type-one packets and all unknown top-level types are freed.
 * This distinction is obscured by Ghidra's shared loop labels.
 *
 * ## TYPE TWO USES THE FULL EIGHTEEN-ARGUMENT BURST CONTRACT
 *
 * Eight floats, eight integer registers, and two stack words precede sound/release cleanup.
 * The sound handle is validated against owner and active-byte fields before stopping, then is
 * cleared regardless. Mode bits are set with `| 0x41` and only then cleared with `& 0xefff`.
 */
void effect1a91ProcessActorEvents_Metropolis(int actorUid, void *mobyPtr)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *guber = *(unsigned char **)(moby + MOBY_GUBER);
    unsigned char *pvars = *(unsigned char **)(moby + MOBY_PVAR);
    void *packet = *(void **)(guber + GUBER_PACKET_HEAD);

    while (packet != 0) {
        unsigned char *p = (unsigned char *)packet;
        int type;
        if (g_family2PacketTag < *(int *)(p + PACKET_TAG)) {
            packet = *(void **)(p + PACKET_NEXT);
            continue;
        }
        type = *(int *)(p + PACKET_TYPE);
        if (type == 1) {
            int subtype = *(int *)(p + PACKET_SUBTYPE);
            if (subtype == 0) {
                mobySetStateAndRememberPrevious_Metropolis(moby, 2, -1);
                *(unsigned long long *)(pvars + PV_TARGET_POSITION) =
                    *(unsigned long long *)(p + PACKET_PAYLOAD);
                *(float *)(pvars + PV_TARGET_POSITION + 8) =
                    *(float *)(p + PACKET_PAYLOAD + 8);
            } else if (subtype == 1) {
                *(int *)(pvars + PV_ACTOR_PATH_INDEX) = *(int *)(p + PACKET_PAYLOAD);
            } else {
                packet = *(void **)(p + PACKET_NEXT);
                continue;
            }
        } else if (type == 2) {
            int handle;
            unsigned char *record;
            unsigned short mode;
            effectEmitImpactBurst_Metropolis(
                3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f,
                moby, 15, g_effectDefaultAnchor, 0xFF, 180, 0, 0, 35, 0, 3);
            vaSoundMobyPlayFunc_Metropolis(2, 0, moby);
            handle = *(int *)(pvars + PV_SOUND_HANDLE);
            if (handle != -1) {
                record = g_soundHandleRecords + handle * 0x80;
                if (*(void **)(record + 0xDC) != moby || record[0xD0] == 0) {
                    *(int *)(pvars + PV_SOUND_HANDLE) = -1;
                } else {
                    soundStopHandle_Metropolis(handle);
                }
            }
            *(int *)(pvars + PV_SOUND_HANDLE) = -1;
            family2ObjectReleaseForMobyAndQueuePacket_Metropolis(moby);
            family2ObjectUnregisterActiveActorTarget_Metropolis(actorUid);
            *(void **)(moby + MOBY_COLL_DATA) = 0;
            mode = *(unsigned short *)(moby + MOBY_MODE_BITS);
            mode = (unsigned short)(mode | 0x0041);
            mode = (unsigned short)(mode & 0xEFFF);
            *(unsigned short *)(moby + MOBY_MODE_BITS) = mode;
            soundStopHandlesForOwner_Metropolis(moby, 1);
            mobySetStateAndRememberPrevious_Metropolis(moby, 0x25, -1);
            return;
        }
        packet = family2ObjectFreeQueuedPacket_Metropolis(
            packet, (void **)(guber + GUBER_PACKET_HEAD));
    }
}

/* effect1a91SpawnOClass1c5eChild  284 bytes / 71 instructions
 * contract : (void *source, const Vec4 *v0, const Vec4 *v1, const Vec4 *v2,
 *             const Vec4 *v3, const Vec4 *ignoredRotation, int divisor,
 *             int ignoredRegisterWord, int ignoredStackWord) -> void *
 * confidence: high
 * matchable: NO -- 128-bit `sq/lq` saved-register frame and quadword copies
 * risks    : the four copied vector roles are named only by destination order
 *
 * ## GHIDRA LOSES FIVE INPUTS AND THE RETURN VALUE
 *
 * `$4..$11` plus caller stack word zero are present. `$9`, `$11`, and the stack word are ignored;
 * `$10` is converted to float and reciprocated into child pvar `+0x5c`. The allocation result is
 * returned in `$2` even though Ghidra declares the function void.
 *
 * The source moby's own position seeds the child position. Vectors from `$5/$6/$7/$8` go to
 * pvar `+0x00/+0x10/+0x20/+0x30`; source is duplicated at `+0x40/+0x48`. RGB is packed by
 * arithmetic addition as `0x80000000 + blue<<16 + green<<8 + red`, preserving carry behavior.
 */
void *effect1a91SpawnOClass1c5eChild_Metropolis(
    void *sourcePtr, const Vec4 *v0, const Vec4 *v1, const Vec4 *v2,
    const Vec4 *v3, const Vec4 *ignoredRotation, int divisor,
    int ignoredRegisterWord, int ignoredStackWord)
{
    unsigned char *source = (unsigned char *)sourcePtr;
    unsigned char *child = (unsigned char *)vaMobyCreateFunc_Metropolis(0x1C5E, 0x80);
    unsigned char *pvars;
    int red, green, blue;
    (void)ignoredRotation;
    (void)ignoredRegisterWord;
    (void)ignoredStackWord;
    if (child == 0) return 0;

    *(unsigned int *)(child + MOBY_PARENT) = (unsigned int)(unsigned long)source;
    child[MOBY_UPDATE_DIST] = 0xFF;
    pvars = *(unsigned char **)(child + MOBY_PVAR);
    *(Vec4 *)(child + MOBY_POSITION) = *(Vec4 *)(source + MOBY_POSITION);
    *(unsigned int *)(pvars + 0x48) = (unsigned int)(unsigned long)source;
    *(Vec4 *)(pvars + 0x00) = *v0;
    *(Vec4 *)(pvars + 0x20) = *v2;
    *(Vec4 *)(pvars + 0x10) = *v1;
    *(unsigned int *)(pvars + 0x40) = (unsigned int)(unsigned long)source;
    *(Vec4 *)(pvars + 0x30) = *v3;
    *(float *)(pvars + 0x5C) = 1.0f / (float)divisor;
    mobyGetColorRgb_Metropolis(source, &red, &green, &blue);
    *(unsigned int *)(pvars + 0x54) = 0x80000000u +
        ((unsigned int)blue << 16) + ((unsigned int)green << 8) + (unsigned int)red;
    return child;
}
