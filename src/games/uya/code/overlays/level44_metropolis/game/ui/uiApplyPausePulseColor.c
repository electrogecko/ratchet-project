/* shelf-compile-profile: g8_opt_stack */
/* Subsystem: ui | Shelf: uiApplyPausePulseColor */

#include "uya_overlay_types.h"

extern float g_pausePulsePosition_Metropolis;
extern unsigned int vaColorLerpFunc_Metropolis(float t, unsigned int a, unsigned int b);
extern void vaWidgetSetColor_Metropolis(int widgetId, unsigned int color);

void uiApplyPausePulseColor_Metropolis(int widgetId) {
    vaWidgetSetColor_Metropolis(
        widgetId,
        vaColorLerpFunc_Metropolis(g_pausePulsePosition_Metropolis, 0x20000000, 0x402299de)
    );
}
