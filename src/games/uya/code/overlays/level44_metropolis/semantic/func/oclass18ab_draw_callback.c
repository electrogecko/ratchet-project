/* oClass 0x18ab owner-attached pulse draw callback.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

extern unsigned char g_oClass18abPulseConfigs[]; /* 0x39a4e8, four 0x60-byte records */
extern int g_guberTickCounter;                   /* 0x2412ac */
extern int g_oClass18abPulseLastTick;            /* 0x2498e8 */
extern float g_effectUvAspectScale;              /* 0x2477b0 */

extern unsigned char *vaGuberGetObjectByUID_Metropolis(int uid);
extern unsigned long long vaGetEffectTex_Metropolis(int textureId);
extern void vecScale_Metropolis(float scale, float *out, const float *in);
extern void vaFastDrawQuadReal_Metropolis(
    const float *vertices, const void *drawState, int flags);

#define P18_U8(base, offset) \
    (*(unsigned char *)((unsigned char *)(base) + (offset)))
#define P18_I16(base, offset) \
    (*(short *)((unsigned char *)(base) + (offset)))
#define P18_U16(base, offset) \
    (*(unsigned short *)((unsigned char *)(base) + (offset)))
#define P18_I32(base, offset) \
    (*(int *)((unsigned char *)(base) + (offset)))
#define P18_U32(base, offset) \
    (*(unsigned int *)((unsigned char *)(base) + (offset)))
#define P18_F32(base, offset) \
    (*(float *)((unsigned char *)(base) + (offset)))
#define P18_PTR(base, offset) \
    (*(unsigned char **)((unsigned char *)(base) + (offset)))
#define P18_U64(base, offset) \
    (*(unsigned long long *)((unsigned char *)(base) + (offset)))

static void oClass18abCopyQword(void *destination, const void *source)
{
    unsigned int *out = (unsigned int *)destination;
    const unsigned int *in = (const unsigned int *)source;

    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = in[3];
}

typedef struct OClass18abQuadDrawData {
    float vertices[16];
    unsigned int colors[4];
    float uv[8];
    unsigned long long primitive;
    unsigned long long texture;
    unsigned long long textureState;
    unsigned long long renderState;
} OClass18abQuadDrawData;

/* oClass18abDrawCallback_Metropolis  318 instructions
 * contract : advance the owner-attached animation pulse and submit each
 *            configured four-vertex effect-texture quad
 * confidence: high
 *                    inner counter through another sq/lq pair
 * matchable: NO -- retail copies transform qwords with lq/sq and preserves the
 *                    inner counter through another sq/lq pair
 * risks    : the owner moby and all four raw 0x60-byte geometry records are
 *            trusted; rendering tables are addressed by signed halfword indices
 */
void oClass18abDrawCallback_Metropolis(Moby *moby)
{
    unsigned char *pvars;
    unsigned char *player;
    unsigned char *ownerMoby;
    unsigned char *config;
    unsigned char animation;
    unsigned short pulseType;
    unsigned int baseColor = 0x00808080u;
    float geometryScale = 1.0f;
    float alphaScale = 1.0f;
    int textureId = 20;
    int layer = 1;
    int configIndex;
    int elapsed;
    int outer;
    OClass18abQuadDrawData draw;

    if (moby == 0 || moby->oClass != 0x18AB ||
        P18_U8(moby, 0x20) == 0xFEu || P18_U8(moby, 0x20) == 0xFDu)
        return;
    pvars = (unsigned char *)moby->pVar;
    if (pvars == 0 || P18_F32(pvars, 0x70) == 0.0f)
        return;

    player = vaGuberGetObjectByUID_Metropolis(
        (int)(unsigned long)moby->guberMoby);
    if (player == 0)
        return;
    ownerMoby = *(unsigned char **)(player + 0x2524);

    if (P18_F32(pvars, 0x70) == 1.0f) {
        if (ownerMoby[0x42] != ownerMoby[0x43] || ownerMoby[0x42] == 0xFFu) {
            P18_F32(pvars, 0x70) = 0.0f;
            return;
        }
    }
    animation = ownerMoby[0x42];
    if ((unsigned int)(animation - 0x17u) < 3u || animation == 0x27u)
        pulseType = animation;
    else
        pulseType = P18_U16(pvars, 0x78);

    if (pulseType == 0x17u) {
        P18_U16(pvars, 0x78) = 0x17u;
        configIndex = 0;
    } else if (pulseType == 0x18u) {
        P18_U16(pvars, 0x78) = 0x18u;
        configIndex = 1;
    } else if (pulseType == 0x19u) {
        P18_U16(pvars, 0x78) = 0x19u;
        configIndex = 2;
    } else {
        P18_U16(pvars, 0x78) = 0x27u;
        configIndex = 3;
        alphaScale = 0.7f;
        geometryScale = 1.25f;
        textureId = 12;
        baseColor = 0x00408080u;
        layer = 2;
    }
    config = g_oClass18abPulseConfigs + configIndex * 0x60;

    if (P18_F32(pvars, 0x70) == 1.0f) {
        oClass18abCopyQword(pvars + 0x00, ownerMoby + 0xC0);
        oClass18abCopyQword(pvars + 0x10, ownerMoby + 0xD0);
        oClass18abCopyQword(pvars + 0x20, ownerMoby + 0xE0);
        g_oClass18abPulseLastTick = g_guberTickCounter;
    }

    elapsed = g_guberTickCounter - g_oClass18abPulseLastTick;
    if (elapsed < 1)
        elapsed = 1;
    P18_F32(pvars, 0x70) += (float)elapsed * P18_F32(config, 0x48);
    g_oClass18abPulseLastTick = g_guberTickCounter;

    if (P18_F32(pvars, 0x70) >= (float)(P18_I16(config, 0x58) * 2)) {
        animation = ownerMoby[0x42];
        if ((unsigned int)(animation - 0x17u) >= 3u && animation != 0x27u)
            P18_F32(pvars, 0x70) = 0.0f;
        return;
    }

    draw.primitive = 5;
    draw.texture = vaGetEffectTex_Metropolis(textureId);
    draw.textureState = 0x0000FF9000000260ULL;
    draw.renderState = 0x0000800000000040ULL | ((unsigned long long)layer << 2);
    oClass18abCopyQword(pvars + 0x30, ownerMoby + 0x10);

    for (outer = 0; outer < P18_I16(config, 0x58); ++outer) {
        const short *indices = (const short *)P18_PTR(config, 0x50);
        const float *vectors = (const float *)P18_PTR(config, 0x4C);
        const float *uvTable = (const float *)P18_PTR(config, 0x54);
        int vertex;

        for (vertex = 0; vertex < 4; ++vertex) {
            int special;
            int vectorIndex = indices[outer * 8 + vertex * 2];
            int uvIndex = indices[outer * 8 + vertex * 2 + 1];
            unsigned int color = 0x50808080u;

            for (special = 0; special < 4; ++special) {
                if (outer == P18_I16(config, special * 2)) {
                    color = P18_U32(config, 8 + special * 16 + vertex * 4);
                    break;
                }
            }
            color = ((unsigned int)(int)((float)(signed char)(color >> 24) *
                                         alphaScale) << 24) | baseColor;
            draw.colors[vertex] = color;
            vecScale_Metropolis(
                geometryScale, draw.vertices + vertex * 4,
                vectors + vectorIndex * 4);
            draw.uv[vertex * 2] =
                (uvTable[uvIndex * 2] - 0.5f) * g_effectUvAspectScale + 0.5f;
            draw.uv[vertex * 2 + 1] =
                (uvTable[uvIndex * 2 + 1] - 0.5f) * g_effectUvAspectScale +
                0.5f + (1.0f - P18_F32(pvars, 0x70) * P18_F32(config, 0x5C));
        }
        vaFastDrawQuadReal_Metropolis(draw.vertices, pvars, 0);
    }
}
