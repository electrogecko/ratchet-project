/* 109d timed path-target refresh
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 { float x, y, z, w; } Vec4;

extern float vecLength_Metropolis(const float *v);                              /* 0x451ff0 */
extern void effect109dClearSiblingMoby98IfVectorActive_Metropolis(void *moby);  /* 0x3e7218 */
extern void effect109dBuildPathCandidatePoint_Metropolis(
    float selector, void *moby, float *out);                                    /* 0x3e3738 */
extern float effect109dLineProbeVisibilityFraction_Metropolis(
    float radius, const float *from, const float *to, int mode, void *moby);    /* 0x3e7d10 */
extern int collisionSegmentIsClear_Metropolis(
    const float *from, const float *to, const float *hit);                      /* 0x483800 */
extern float metropolisRecoveredDirectCall_003e7cf0(
    float vectorLength, int frameCount);                                        /* 0x3e7cf0 */
extern void metropolisRecoveredDirectCall_003e7550(const float *position);      /* 0x3e7550 */
extern void effect109dRestoreSiblingMoby98FromClass_Metropolis(void *moby);     /* 0x3e72c8 */
extern void *family2ObjectAllocOutgoingPacket_Metropolis(void);                 /* 0x531000 */
extern int family2ObjectBuildPacketHeader_Metropolis(
    int kind, unsigned long long id, int tag, int type, void *packet);           /* 0x530fc8 */

extern float g_effect109dPathFrameBias; /* 0x246f04 */
extern int g_family2PacketTag;          /* 0x1a5f78 */

#define MOBY_POSITION       0x0010
#define MOBY_STATE          0x0020
#define MOBY_PVAR           0x0068
#define MOBY_ROTATION       0x00F0

#define PV_MOTION_VECTOR       0x0110
#define PV_RETRY_COUNT         0x0258
#define PV_FRAME_TAG           0x02B4
#define PV_TARGET_POSITION     0x02D0
#define PV_FALLBACK_POSITION   0x02E0
#define PV_SAVED_ROTATION      0x0370
#define PV_SAVED_VECTOR        0x0380

/* effect109dRefreshTimedPathTarget  924 bytes / 231 instructions
 * contract : (void *moby, unsigned long long actorUid, int replicate) -> void
 * confidence: high
 * matchable: unlikely -- repeated probes, unaligned 52-byte packet copy, and delay-slot stores
 * risks    : the frame-bias global and candidate selector remain structurally named
 *
 * Computes a truncated frame delta from pvar `+0x2b4`, a rounded global bias, the packet clock,
 * and scale 0.06. Nonpositive results return immediately. Candidate selector zero is tried twice;
 * on the second failure and retry-count one, a selector derived from vector length and frame count
 * is tried. Each candidate must produce visibility exactly 1.0 and a clear collision segment.
 *
 * First failure enters state 0x17 and uses fallback position `+0x2e0`; later failure resets target
 * to current position and clears both motion/saved vectors. Success stores candidate at current Z.
 * Optional replication occurs only for `replicate==1 && state==0x18`, carrying candidate, rotation,
 * motion vector, and packet clock in a 52-byte subtype-two payload.
 */
void effect109dRefreshTimedPathTarget_Metropolis(
    void *mobyPtr, unsigned long long actorUid, int replicate)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *p = *(unsigned char **)(moby + MOBY_PVAR);
    int bias = (int)g_effect109dPathFrameBias;
    int frameCount = (int)((*(int *)(p + PV_FRAME_TAG) + bias - g_family2PacketTag) * 0.06f);
    float vectorLength;
    Vec4 candidate;
    Vec4 origin;
    float visibility;
    int clear;

    *(int *)(p + 0x250) = frameCount;
    vectorLength = vecLength_Metropolis((const float *)(p + PV_MOTION_VECTOR));
    if (frameCount <= 0) return;
    effect109dClearSiblingMoby98IfVectorActive_Metropolis(moby);
    origin = *(Vec4 *)(moby + MOBY_POSITION);
    origin.z += *(float *)(p + 0x70) + *(float *)(p + 0x74);

    effect109dBuildPathCandidatePoint_Metropolis(0.0f, moby, (float *)&candidate);
    visibility = effect109dLineProbeVisibilityFraction_Metropolis(
        *(float *)(p + 0x70), (const float *)&origin, (const float *)&candidate, 0, moby);
    clear = collisionSegmentIsClear_Metropolis(
        (const float *)&origin, (const float *)&candidate, 0);
    if (visibility != 1.0f || !clear) {
        effect109dBuildPathCandidatePoint_Metropolis(0.0f, moby, (float *)&candidate);
        visibility = effect109dLineProbeVisibilityFraction_Metropolis(
            *(float *)(p + 0x70), (const float *)&origin, (const float *)&candidate, 0, moby);
        clear = collisionSegmentIsClear_Metropolis(
            (const float *)&origin, (const float *)&candidate, 0);
        if ((visibility != 1.0f || !clear) && *(int *)(p + PV_RETRY_COUNT) == 1) {
            float selector = metropolisRecoveredDirectCall_003e7cf0(
                vectorLength, frameCount);
            effect109dBuildPathCandidatePoint_Metropolis(selector, moby, (float *)&candidate);
            visibility = effect109dLineProbeVisibilityFraction_Metropolis(
                *(float *)(p + 0x70), (const float *)&origin, (const float *)&candidate, 0, moby);
            clear = collisionSegmentIsClear_Metropolis(
                (const float *)&origin, (const float *)&candidate, 0);
        }
    }

    if (visibility == 1.0f && clear) {
        candidate.z = *(float *)(moby + MOBY_POSITION + 8);
        *(Vec4 *)(p + PV_TARGET_POSITION) = candidate;
        *(Vec4 *)(p + PV_SAVED_ROTATION) = *(Vec4 *)(moby + MOBY_ROTATION);
        *(Vec4 *)(p + PV_SAVED_VECTOR) = *(Vec4 *)(p + PV_MOTION_VECTOR);
        *(int *)(p + PV_RETRY_COUNT) = 0;
    } else if (*(int *)(p + PV_RETRY_COUNT) < 1) {
        moby[MOBY_STATE] = 0x17;
        *(Vec4 *)(p + PV_TARGET_POSITION) = *(Vec4 *)(p + PV_FALLBACK_POSITION);
        *(Vec4 *)(p + PV_SAVED_ROTATION) = *(Vec4 *)(moby + MOBY_ROTATION);
        *(Vec4 *)(p + PV_SAVED_VECTOR) = *(Vec4 *)(p + PV_MOTION_VECTOR);
        ++*(int *)(p + PV_RETRY_COUNT);
    } else {
        *(Vec4 *)(p + PV_TARGET_POSITION) = *(Vec4 *)(moby + MOBY_POSITION);
        *(Vec4 *)(p + PV_SAVED_ROTATION) = *(Vec4 *)(moby + MOBY_ROTATION);
        *(Vec4 *)(p + PV_MOTION_VECTOR) = (Vec4){0, 0, 0, 0};
        *(Vec4 *)(p + PV_SAVED_VECTOR) = (Vec4){0, 0, 0, 0};
        metropolisRecoveredDirectCall_003e7550(
            (const float *)(moby + MOBY_POSITION));
        *(int *)(p + PV_RETRY_COUNT) = 0;
    }

    effect109dRestoreSiblingMoby98FromClass_Metropolis(moby);
    if (replicate == 1 && moby[MOBY_STATE] == 0x18) {
        int *packet = (int *)family2ObjectAllocOutgoingPacket_Metropolis();
        if (packet != 0) {
            int header = family2ObjectBuildPacketHeader_Metropolis(
                1, actorUid, g_family2PacketTag + 100, 2, packet);
            unsigned char *payload = (unsigned char *)packet + header;
            *(Vec4 *)(payload + 0x00) = candidate;
            *(Vec4 *)(payload + 0x10) = *(Vec4 *)(moby + MOBY_ROTATION);
            *(Vec4 *)(payload + 0x20) = *(Vec4 *)(p + PV_MOTION_VECTOR);
            *(int *)(payload + 0x30) = g_family2PacketTag;
            packet[0] = header + 0x34;
        }
    }
}
