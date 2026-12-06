/* Flux-rifle fullscreen effect-texture setup
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int g_renderScreenWidth_Metropolis;                 /* 0x240480 */
extern int g_renderScreenHeight_Metropolis;                /* 0x240484 */
extern int *g_playerCount_Metropolis;                      /* 0x2412a0 */
extern int D_241520;                                       /* 0x241520 */
extern int D_1FC5D8;                                       /* 0x1fc5d8 */
extern int D_247368;                                       /* 0x247368 */
extern int D_24736C;                                       /* 0x24736c */
extern int D_247370;                                       /* 0x247370 */
extern int D_247374;                                       /* 0x247374 */
extern int D_247378;                                       /* 0x247378 */
extern int D_24737C;                                       /* 0x24737c */
extern int D_247380;                                       /* 0x247380 */
extern int D_247384;                                       /* 0x247384 */
extern int D_247388;                                       /* 0x247388 */
extern int D_24738C;                                       /* 0x24738c */
extern int D_247390;                                       /* 0x247390 */
extern int D_247394;                                       /* 0x247394 */
extern int D_247398;                                       /* 0x247398 */
extern int D_24739C;                                       /* 0x24739c */
extern int D_2473A0;                                       /* 0x2473a0 */
extern int D_2473C4;                                       /* 0x2473c4 */
extern int D_2473C8;                                       /* 0x2473c8 */
extern int D_2473CC;                                       /* 0x2473cc */

extern void gfxEmitExtendedGifStatePacket_Metropolis(void);
extern void gfxEmitOverlayFullscreenMask_Metropolis(void);
extern void vaVU0_addGSRegister_Metropolis(
    int registerIndex, unsigned long long value);
extern unsigned long long vaGetEffectTex_Metropolis(int textureId);
extern void renderDrawEffectQuad_Metropolis(
    int x, int y, int width, int height,
    int u, int v, int uWidth, int vHeight,
    unsigned long long primState, unsigned long long texture);

#define FLUX_RIFLE_PACK_GS42(lane0, lane1, lane2, lane3) \
    ((unsigned long long)(long long)(lane0) | \
     ((unsigned long long)(long long)(lane1) << 2) | \
     ((unsigned long long)(long long)(lane2) << 4) | \
     ((unsigned long long)(long long)(lane3) << 6) | \
     0x8000000000ULL)

/* fluxRifleDrawSetupSingleViewEffectTex_Metropolis  204 instructions
 * contract : emit the single-view base quadrants, configured overlay quadrants,
 *            and final fullscreen effect texture
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : packed GS lanes are intentionally unmasked; the override mutates
 *            three shared effect globals before substituting its dimensions
 *
 * ## EACH BASE QUADRANT FETCHES TEXTURE 0X46 AGAIN; THE OVERLAY REUSES ONE FETCH
 */
void fluxRifleDrawSetupSingleViewEffectTex_Metropolis(void)
{
    unsigned long long texture;
    unsigned long long state;
    int width;
    int height;
    int halfWidth;
    int halfHeight;

    gfxEmitExtendedGifStatePacket_Metropolis();
    width = g_renderScreenWidth_Metropolis;
    height = g_renderScreenHeight_Metropolis;
    if (D_241520 != 0) {
        D_2473CC = -1;
        D_24739C = 0xEC;
        D_2473A0 = 0xF0;
        width = D_2473C4;
        height = D_2473C8;
    }

    vaVU0_addGSRegister_Metropolis(0x47, 0x513F1ULL);
    state = 0x50101010ULL;
    halfWidth = (int)((float)width * 0.5f);
    halfHeight = (int)((float)height * 0.5f);

    texture = vaGetEffectTex_Metropolis(0x46);
    renderDrawEffectQuad_Metropolis(
        0, 0, halfWidth, halfHeight, 0, 0, 0x7F, 0x7F,
        state, texture);
    texture = vaGetEffectTex_Metropolis(0x46);
    renderDrawEffectQuad_Metropolis(
        width, 0, -halfWidth, halfHeight, 0, 0, 0x7F, 0x7F,
        state, texture);
    texture = vaGetEffectTex_Metropolis(0x46);
    renderDrawEffectQuad_Metropolis(
        0, height, halfWidth, -halfHeight, 0, 0, 0x7F, 0x7F,
        state, texture);
    texture = vaGetEffectTex_Metropolis(0x46);
    renderDrawEffectQuad_Metropolis(
        width, height, -halfWidth, -halfHeight, 0, 0, 0x7F, 0x7F,
        state, texture);

    vaVU0_addGSRegister_Metropolis(
        0x42, FLUX_RIFLE_PACK_GS42(
            D_247374, D_247378, D_24737C, D_247380));
    texture = vaGetEffectTex_Metropolis(D_247368);
    state = (unsigned long long)(long long)D_24736C;
    renderDrawEffectQuad_Metropolis(
        0, 0, halfWidth, halfHeight, 0, 0, 0xFF, 0xFF,
        state, texture);
    renderDrawEffectQuad_Metropolis(
        width, 0, -halfWidth, halfHeight, 0, 0, 0xFF, 0xFF,
        state, texture);
    renderDrawEffectQuad_Metropolis(
        0, height, halfWidth, -halfHeight, 0, 0, 0xFF, 0xFF,
        state, texture);
    renderDrawEffectQuad_Metropolis(
        width, height, -halfWidth, -halfHeight, 0, 0, 0xFF, 0xFF,
        state, texture);

    vaVU0_addGSRegister_Metropolis(
        0x42, FLUX_RIFLE_PACK_GS42(
            D_247384, D_247388, D_24738C, D_247390));
    texture = vaGetEffectTex_Metropolis(D_2473CC);
    renderDrawEffectQuad_Metropolis(
        0, 0, width, height,
        D_247394, D_247398, D_24739C, D_2473A0,
        (unsigned long long)(long long)D_247370, texture);
}

/* fluxRifleDrawSetupEffectTex_Metropolis  309 instructions
 * contract : route one-player rendering to the single-view setup; otherwise
 *            draw live-dimension quadrants and restore the shared GS register
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : all six caller-provided lanes are genuinely ignored; a second
 *            player-count read can enter the one-player overlay after callbacks
 *            mutate the global; every quadrant intentionally rereads dimensions
 *
 * ## THE INTERNAL ONE-PLAYER ARM IS REACHABLE ONLY IF PLAYER COUNT CHANGES MID-CALL
 */
void fluxRifleDrawSetupEffectTex_Metropolis(
    const float *ignoredPosition, int ignoredTextureId,
    float ignoredScale, float ignoredArg1, float ignoredArg2,
    float ignoredAlpha)
{
    unsigned long long texture;
    unsigned long long state;
    int width;
    int height;
    int halfWidth;
    int halfHeight;

    (void)ignoredPosition;
    (void)ignoredTextureId;
    (void)ignoredScale;
    (void)ignoredArg1;
    (void)ignoredArg2;
    (void)ignoredAlpha;

    if (*g_playerCount_Metropolis == 1) {
        fluxRifleDrawSetupSingleViewEffectTex_Metropolis();
        return;
    }

    gfxEmitExtendedGifStatePacket_Metropolis();
    vaVU0_addGSRegister_Metropolis(
        0x4E,
        (unsigned long long)(long long)(D_1FC5D8 >> 13) |
            0x101000000ULL);
    state = 0x2F202020ULL;

    texture = vaGetEffectTex_Metropolis(0x46);
    width = g_renderScreenWidth_Metropolis;
    height = g_renderScreenHeight_Metropolis;
    halfWidth = (int)((float)width * 0.5f);
    halfHeight = (int)((float)height * 0.5f);
    renderDrawEffectQuad_Metropolis(
        0, 0, halfWidth, halfHeight, 0, 0, 0x7F, 0x7F,
        state, texture);

    texture = vaGetEffectTex_Metropolis(0x46);
    width = g_renderScreenWidth_Metropolis;
    height = g_renderScreenHeight_Metropolis;
    halfWidth = (int)((float)width * 0.5f);
    halfHeight = (int)((float)height * 0.5f);
    renderDrawEffectQuad_Metropolis(
        width, 0, -halfWidth, halfHeight, 0, 0, 0x7F, 0x7F,
        state, texture);

    texture = vaGetEffectTex_Metropolis(0x46);
    width = g_renderScreenWidth_Metropolis;
    height = g_renderScreenHeight_Metropolis;
    halfWidth = (int)((float)width * 0.5f);
    halfHeight = (int)((float)height * 0.5f);
    renderDrawEffectQuad_Metropolis(
        0, height, halfWidth, -halfHeight, 0, 0, 0x7F, 0x7F,
        state, texture);

    texture = vaGetEffectTex_Metropolis(0x46);
    width = g_renderScreenWidth_Metropolis;
    height = g_renderScreenHeight_Metropolis;
    halfWidth = (int)((float)width * 0.5f);
    halfHeight = (int)((float)height * 0.5f);
    renderDrawEffectQuad_Metropolis(
        width, height, -halfWidth, -halfHeight, 0, 0, 0x7F, 0x7F,
        state, texture);

    if (*g_playerCount_Metropolis == 1) {
        vaVU0_addGSRegister_Metropolis(
            0x42, FLUX_RIFLE_PACK_GS42(
                D_247374, D_247378, D_24737C, D_247380));
        gfxEmitOverlayFullscreenMask_Metropolis();
        texture = vaGetEffectTex_Metropolis(D_247368);
        state = (unsigned long long)(long long)D_24736C;

        width = g_renderScreenWidth_Metropolis;
        height = g_renderScreenHeight_Metropolis;
        halfWidth = (int)((float)width * 0.5f);
        halfHeight = (int)((float)height * 0.5f);
        renderDrawEffectQuad_Metropolis(
            0, 0, halfWidth, halfHeight, 0, 0, 0xFF, 0xFF,
            state, texture);

        width = g_renderScreenWidth_Metropolis;
        height = g_renderScreenHeight_Metropolis;
        halfWidth = (int)((float)width * 0.5f);
        halfHeight = (int)((float)height * 0.5f);
        renderDrawEffectQuad_Metropolis(
            width, 0, -halfWidth, halfHeight, 0, 0, 0xFF, 0xFF,
            state, texture);

        width = g_renderScreenWidth_Metropolis;
        height = g_renderScreenHeight_Metropolis;
        halfWidth = (int)((float)width * 0.5f);
        halfHeight = (int)((float)height * 0.5f);
        renderDrawEffectQuad_Metropolis(
            0, height, halfWidth, -halfHeight, 0, 0, 0xFF, 0xFF,
            state, texture);

        width = g_renderScreenWidth_Metropolis;
        height = g_renderScreenHeight_Metropolis;
        halfWidth = (int)((float)width * 0.5f);
        halfHeight = (int)((float)height * 0.5f);
        renderDrawEffectQuad_Metropolis(
            width, height, -halfWidth, -halfHeight, 0, 0, 0xFF, 0xFF,
            state, texture);

        vaVU0_addGSRegister_Metropolis(
            0x42, FLUX_RIFLE_PACK_GS42(
                D_247374, D_247378, D_24737C, D_247380));
        vaVU0_addGSRegister_Metropolis(
            0x42, FLUX_RIFLE_PACK_GS42(
                D_247384, D_247388, D_24738C, D_247390));
        texture = vaGetEffectTex_Metropolis(-7);
        width = g_renderScreenWidth_Metropolis;
        height = g_renderScreenHeight_Metropolis;
        renderDrawEffectQuad_Metropolis(
            0, 0, width, height,
            D_247394, D_247398, width - 20, height - 20,
            (unsigned long long)(long long)D_247370, texture);
    }

    vaVU0_addGSRegister_Metropolis(
        0x4E,
        (unsigned long long)(long long)(D_1FC5D8 >> 13) |
            0x01000000ULL);
}
