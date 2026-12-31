#include "metropolis_hud_callbacks.h"

extern void uiUpdatePlayerHudBundles_Metropolis(void);

void uiRunHudUpdateCallbacks_Metropolis(void)
{
    int i, handled;

    if (D_00248398 || !D_00242BD0)
        return;
    if (D_00242BD0->first.update && D_00242BD0->first.update())
        return;

    handled = 0;
    for (i = 0; i < 4; i++) {
        if (D_00242BD0->group[i].update)
            handled |= HUD_PAIR(group, i)->update();
    }
    if (handled)
        return;

    for (i = 0; i < 3; i++) {
        if (D_00242BD0->extra[i].update)
            handled |= HUD_PAIR(extra, i)->update();
    }
    if (handled)
        return;

    if (D_00242BD0) {
        D_00242BD0->update();
        uiUpdatePlayerHudBundles_Metropolis();
    }
}
