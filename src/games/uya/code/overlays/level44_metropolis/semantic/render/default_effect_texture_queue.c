/* Render queued default-effect-texture quads (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct DefaultEffectRequest {
    float originAndScale[4];
    float direction[4];
} DefaultEffectRequest;

typedef struct DefaultEffectDrawPacket {
    float vertices[4][4];           /* +0x00 */
    unsigned int colors[4];         /* +0x40 */
    unsigned int uv[4][2];          /* +0x50 */
    unsigned long long qwordCount;  /* +0x70 */
    unsigned long long texture;     /* +0x78 */
    unsigned long long texState;    /* +0x80 */
    unsigned long long primState;   /* +0x88 */
} DefaultEffectDrawPacket;

extern int renderDefaultEffectTexturePending_Metropolis;                /* 0x2480e0 */
extern float g_renderDefaultEffectBaseQuad_Metropolis[4][4];             /* 0x2426d0 */
extern DefaultEffectRequest g_renderDefaultEffectRequests_Metropolis[32];/* 0x25b080 */
extern unsigned long long vaGetEffectTex_Metropolis(long long id);       /* 0x44afb8 */
extern void vecNormalizeToLength_Metropolis(
    float length, float *dst, const float *src);                          /* 0x4521a0 */
extern void vaFastDrawQuadReal_Metropolis(
    const void *packet, int arg1, int arg2);                              /* 0x44e808 */

/* renderEnsureDefaultEffectTexture  480 bytes / 120 instructions
 * contract : () -> void; builds and draws one default-texture quad for each queued request
 * confidence: high -- signed count gates, packet offsets/constants, 32-byte request stride, normalization ABI, vertex math, and live loop bound are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : queue storage is trusted; a corrupted count above 32 reads beyond the request array
 *
 * ## A NEGATIVE COUNT STILL BUILDS THE SHARED PACKET
 *
 * Any nonzero count resolves effect texture zero and initializes the 0x90-byte stack packet. Only
 * a later signed-positive test enters the request loop, so a negative count performs all setup but
 * draws nothing. The count is reloaded after every draw; additions can extend this pass and
 * reductions truncate it. This function does not clear the count.
 *
 * Each 32-byte request provides an origin in its first qword, scale in that qword's W lane, and a
 * direction in its second qword. The direction is normalized locally. For each of four base rows,
 * `dot = base.x*dir.x + base.y*dir.y`; XYZ become origin plus the base component perpendicular to
 * the direction, scaled by request scale. W remains the copied origin W. Base Z/W bits also seed
 * the four UV pairs once before the request loop.
 */
void renderEnsureDefaultEffectTexture_Metropolis(void)
{
    DefaultEffectDrawPacket packet;
    int i;

    if (renderDefaultEffectTexturePending_Metropolis == 0)
        return;

    packet.texture = vaGetEffectTex_Metropolis(0);
    packet.texState = 0x0000FF9000000260ULL;
    packet.qwordCount = 5;
    packet.primState = 0x0000800000000044ULL;
    for (i = 0; i < 4; ++i) {
        packet.uv[i][0] = *(unsigned int *)&g_renderDefaultEffectBaseQuad_Metropolis[i][2];
        packet.uv[i][1] = *(unsigned int *)&g_renderDefaultEffectBaseQuad_Metropolis[i][3];
        packet.colors[i] = 0x40808080;
    }

    for (i = 0; i < renderDefaultEffectTexturePending_Metropolis; ++i) {
        DefaultEffectRequest *request = &g_renderDefaultEffectRequests_Metropolis[i];
        float direction[4];
        int corner;

        direction[0] = request->direction[0];
        direction[1] = request->direction[1];
        direction[2] = request->direction[2];
        direction[3] = request->direction[3];
        vecNormalizeToLength_Metropolis(1.0f, direction, direction);

        for (corner = 0; corner < 4; ++corner) {
            const float *base = g_renderDefaultEffectBaseQuad_Metropolis[corner];
            float dot = base[0] * direction[0] + base[1] * direction[1];
            float scale = request->originAndScale[3];

            packet.vertices[corner][0] = request->originAndScale[0] +
                (base[0] - direction[0] * dot) * scale;
            packet.vertices[corner][1] = request->originAndScale[1] +
                (base[1] - direction[1] * dot) * scale;
            packet.vertices[corner][2] = request->originAndScale[2] -
                direction[2] * dot * scale;
            packet.vertices[corner][3] = request->originAndScale[3];
        }
        vaFastDrawQuadReal_Metropolis(&packet, 0, 0);
    }
}
