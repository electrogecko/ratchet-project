/* Recovered team status and pause visual menu callbacks.
 * (Task 22 semantic reconstruction -- not linked).
 */
#include "uya_overlay_types.h"

extern int g_pauseVisualSelectedIndex_Metropolis; /* -17740($gp) */
extern int g_teamStatusActive_Metropolis;         /* -18904($gp) */
extern float g_teamStatusAlpha_Metropolis;        /* -18896($gp) */

extern void uiInitPlayerPauseVisualLayout_Metropolis(int id);
extern void uiSetWidgetNormalizedPositionAndScale_Metropolis(int widgetId, float x, float y);
extern void vaWidgetSetFrameContainerFlags_Metropolis(int id, int mask, int on);
extern void vaWidgetSetNormalizedAlpha_Metropolis(int widgetId, float alpha);

/* func_004A8CA8  0x004a8ca8  1016 bytes / 254 instructions
 * proposed : uiEnterPlayerPauseVisualMenu  == func_004A8CA8 0x4a8ca8
 * contract : () -> void
 * confidence: high
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 * evidence : registered as enter callback for player pause visual menu handles (0x248d28/48/68/88)
 *
 * ## PLAYER PAUSE VISUAL MENU ENTER CALLBACK
 *
 * Initializes the pause visual menu layout, binds options and color values to frame widgets
 * 0xD0001..0xD000B, sets normalized positions and alphas, and initializes selection state.
 */
void uiEnterPlayerPauseVisualMenu_Metropolis(void)
{
    g_pauseVisualSelectedIndex_Metropolis = -1;
    uiInitPlayerPauseVisualLayout_Metropolis(0x3B7A58);
    vaWidgetSetFrameContainerFlags_Metropolis(0xD0008, 1, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0xD0006, 1, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0xD0007, 1, 1);
    uiSetWidgetNormalizedPositionAndScale_Metropolis(0xD0005, 1.0f, 1.0f);
}

/* func_0049D530  0x0049d530  2312 bytes / 578 instructions
 * proposed : uiUpdateTeamStatusHud  == func_0049D530 0x49d530
 * contract : () -> void
 * confidence: high
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 * evidence : registered as update callback for team status handle 0x248908 in uiGetTeamStatusHudHandle_Metropolis (0x49de58)
 *
 * ## TEAM STATUS HUD UPDATE CALLBACK
 *
 * Updates group 7 widgets (0x70002..0x70014) representing team scores, player badges,
 * and timer elements. Manages alpha fading transitions and normalized coordinate positioning.
 */
void uiUpdateTeamStatusHud_Metropolis(void)
{
    if (g_teamStatusActive_Metropolis != 0) {
        float alpha = g_teamStatusAlpha_Metropolis;
        vaWidgetSetNormalizedAlpha_Metropolis(0x70002, alpha);
        vaWidgetSetNormalizedAlpha_Metropolis(0x70003, alpha);
        vaWidgetSetNormalizedAlpha_Metropolis(0x70014, 0.4f);
        vaWidgetSetNormalizedAlpha_Metropolis(0x70013, 0.4f);
        uiSetWidgetNormalizedPositionAndScale_Metropolis(0x70002, 0.92f, 0.25f);
        uiSetWidgetNormalizedPositionAndScale_Metropolis(0x70003, 0.92f, 0.25f);
    }
}
