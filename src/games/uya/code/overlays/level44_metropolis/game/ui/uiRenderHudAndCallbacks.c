#include "metropolis_hud_callbacks.h"

extern int D_002412A8;
extern float D_259980[];
extern void renderTickModeOverlayFadePulse_Metropolis(void);
extern void renderRefreshProjectionScalars_Metropolis(void);
extern void uiRenderPlayerHudBundle_Metropolis(void);

void uiRenderHudAndCallbacks_Metropolis(void)
{
    int i, handled;
    float saved;

    if (D_00248398)
        return;

    if (D_00242BD0) {
        renderTickModeOverlayFadePulse_Metropolis();
        handled = 0;
        if (D_00242BD0->first.render)
            handled = D_00242BD0->first.render() != 0;

        for (i = 0; i < 4; i++) {
            if (D_00242BD0->group[i].render)
                handled |= HUD_PAIR(group, i)->render();
        }
        for (i = 0; i < 3; i++) {
            if (D_00242BD0->extra[i].render)
                handled |= HUD_PAIR(extra, i)->render();
        }
        if (handled)
            return;
    }

    if (D_002412A8 == 17 || D_002412A8 == 0 || D_002412A8 == 5) {
        if (D_00242BD0) {
            D_00242BD0->render();
            saved = D_259980[44];
            D_259980[44] = 0.62f;
            renderRefreshProjectionScalars_Metropolis();
            uiRenderPlayerHudBundle_Metropolis();
            D_259980[44] = saved;
            renderRefreshProjectionScalars_Metropolis();
        }
    }
}
