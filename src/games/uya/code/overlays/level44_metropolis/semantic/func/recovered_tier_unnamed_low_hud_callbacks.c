/* Recovered HUD status, health, and radar callbacks.
 * (Task 22 semantic reconstruction -- not linked).
 */
#include "uya_overlay_types.h"

extern int g_radarInsetCountdown_Metropolis;        /* -18168($gp) = 0x00249C18 */
extern int g_playerScoreValues_Metropolis[];        /* -18096($gp) */
extern signed char g_playerScoreDirty_Metropolis[]; /* -18080($gp) */
extern int g_playerRespawnCountdown_Metropolis[];   /* -18968($gp) */
extern void *g_playerMobies_Metropolis[];           /* -18944($gp) */
extern int *DAT_002412a0;                           /* Splitscreen mode */
extern unsigned int DAT_00243848[];
extern unsigned int DAT_00243858[];
extern unsigned int DAT_00243868[];
extern signed char g_playerStatusGroupDirty_Metropolis[]; /* 0x002437A8 */

extern void vaWidgetSetFrameContainerFlags_Metropolis(int id, int mask, int on);
extern void *uiGetPlayerScoreStatusHudHandle_Metropolis(int playerIndex);
extern int uiHandleStateIsActive_Metropolis(void *handle);
extern int uiGetPlayerLocalIndex_Metropolis(void);
extern void uiUpdatePlayerReticle_Metropolis(void);
extern void uiSetWidgetNormalizedPositionAndScale_Metropolis(int widgetId, float x, float y);
extern void uiSelectActiveGroup_Metropolis(int groupIndex);
extern void vaWidgetSetTexture_Metropolis(int widgetId, int textureId);
extern void vaWidgetSetColor_Metropolis(int widgetId, unsigned int color);
extern void *levelGetTextureProviderBase_Metropolis(void);
extern void vaWidgetSetFrameTexture_Metropolis(int widgetId, void *provider, int slot);
extern void vaWidgetSetFrameTextureHandle_Metropolis(int widgetId, int handle);

/* func_004A3370  0x004a3370  72 bytes / 18 instructions
 * proposed : uiUpdateRadarInsetHud  == func_004A3370 0x4a3370
 * contract : () -> void
 * confidence: high
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 * evidence : registered as update callback for radar inset handle 0x248ac0 in uiGetRadarInsetHudHandle_Metropolis (0x4a33d8)
 *
 * ## RADAR INSET HUD UPDATE CALLBACK
 *
 * Decrements the radar inset countdown timer. When it expires, triggers a frame container
 * flag update on widget 0x80000 (disabling container flags).
 */
void uiUpdateRadarInsetHud_Metropolis(void)
{
    if (g_radarInsetCountdown_Metropolis != 0) {
        g_radarInsetCountdown_Metropolis--;
    } else {
        vaWidgetSetFrameContainerFlags_Metropolis(0x80000, 1, 0);
    }
}

/* func_004A4AC0  0x004a4ac0  128 bytes / 32 instructions
 * proposed : uiSetPlayerScoreStatusValue  == func_004A4AC0 0x4a4ac0
 * contract : (int playerIndex, int scoreValue) -> void
 * confidence: high
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 * evidence : called by matchHudUpdateTeamStatusAndTimer_Metropolis to update player score panels
 *
 * ## SETS PLAYER SCORE STATUS VALUE AND ENABLES SCORE CONTAINER
 *
 * Queries the player's score status HUD handle. If active, stores the score value, clears
 * the dirty state, and activates widget frame container 0x30000.
 */
void uiSetPlayerScoreStatusValue_Metropolis(int playerIndex, int scoreValue)
{
    void *handle = uiGetPlayerScoreStatusHudHandle_Metropolis(playerIndex);
    if (uiHandleStateIsActive_Metropolis(handle) == 1) {
        g_playerScoreValues_Metropolis[playerIndex] = scoreValue;
        g_playerScoreDirty_Metropolis[playerIndex] = 0;
        vaWidgetSetFrameContainerFlags_Metropolis(0x30000, 1, 1);
    }
}

/* func_0049BB38  0x0049bb38  684 bytes / 171 instructions
 * proposed : uiUpdatePlayerHealthOrShieldHud  == func_0049BB38 0x49bb38
 * contract : () -> void
 * confidence: high
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 * evidence : updates player health, shield, and reticle layout during gameplay
 *
 * ## PLAYER HEALTH AND SHIELD HUD UPDATE CALLBACK
 *
 * Checks active player local index and moby state. If inactive, hides health widgets 0x90003..5.
 * If active, computes normalized health ratio, configures widgets 0x90003..5, updates reticle,
 * and positions the player HUD element based on screen aspect/splitscreen mode.
 */
void uiUpdatePlayerHealthOrShieldHud_Metropolis(void)
{
    int playerIdx = uiGetPlayerLocalIndex_Metropolis();
    int *countdown = &g_playerRespawnCountdown_Metropolis[playerIdx];

    if (*countdown == 0) {
        vaWidgetSetFrameContainerFlags_Metropolis(0x90003, 1, 0);
    } else {
        void *playerMoby = g_playerMobies_Metropolis[playerIdx];
        (*countdown)--;

        if (playerMoby != (void *)0 && *(int *)((char *)playerMoby + 0x2528) != 0) {
            float curHealth = *(float *)((char *)playerMoby + 0x308);
            float maxHealth = *(float *)((char *)playerMoby + 0x30c);
            float ratio = (maxHealth != 0.0f) ? (curHealth / maxHealth) : 0.0f;

            vaWidgetSetFrameContainerFlags_Metropolis(0x90003, 1, 0);
            vaWidgetSetFrameContainerFlags_Metropolis(0x90004, 1, 0);
            vaWidgetSetFrameContainerFlags_Metropolis(0x90005, 1, 0);

            if (DAT_002412a0 != (int *)0 && *DAT_002412a0 == 2) {
                uiSetWidgetNormalizedPositionAndScale_Metropolis(0x90006, ratio * 0.28f, 0.07f);
            } else {
                uiSetWidgetNormalizedPositionAndScale_Metropolis(0x90006, ratio * 0.28f, 0.048f);
            }
        } else {
            vaWidgetSetFrameContainerFlags_Metropolis(0x90003, 1, 1);
            vaWidgetSetFrameContainerFlags_Metropolis(0x90004, 1, 1);
            vaWidgetSetFrameContainerFlags_Metropolis(0x90005, 1, 1);
            uiUpdatePlayerReticle_Metropolis();

            if (DAT_002412a0 != (int *)0 && *DAT_002412a0 == 2) {
                uiSetWidgetNormalizedPositionAndScale_Metropolis(0x90006, 0.28f, 0.07f);
            } else {
                uiSetWidgetNormalizedPositionAndScale_Metropolis(0x90006, 0.28f, 0.048f);
            }
        }
    }
}

/* func_0049EF38  0x0049ef38  1060 bytes / 265 instructions
 * proposed : uiSetPlayerStatusSlot  == func_0049EF38 0x49ef38
 * contract : (int textureId, int useAltColor, int slotIndex, int playerIndex) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : called by matchHudUpdateTeamStatusAndTimer_Metropolis and uiEnterPlayerStatusHud_Metropolis
 *
 * ## SETS PLAYER STATUS BADGE SLOT TEXTURE AND COLOR
 *
 * Selects the player's active widget group. If textureId is negative, enables badges 0x20014..16
 * and disables individual item slots. If non-negative, sets the slot's texture, selects primary
 * or alternate color, and toggles frame container visibility.
 */
void uiSetPlayerStatusSlot_Metropolis(
    int textureId, int useAltColor, int slotIndex, int playerIndex)
{
    unsigned int widgetIds[3];
    unsigned int primaryColors[3];
    unsigned int altColors[3];

    widgetIds[0] = DAT_00243848[0];
    widgetIds[1] = DAT_00243848[1];
    widgetIds[2] = DAT_00243848[2];

    primaryColors[0] = DAT_00243858[0];
    primaryColors[1] = DAT_00243858[1];
    primaryColors[2] = DAT_00243858[2];

    altColors[0] = DAT_00243868[0];
    altColors[1] = DAT_00243868[1];
    altColors[2] = DAT_00243868[2];

    if (playerIndex >= 0) {
        uiSelectActiveGroup_Metropolis(playerIndex);
    }

    if (textureId < 0) {
        if (g_playerStatusGroupDirty_Metropolis[playerIndex] == 0) {
            vaWidgetSetFrameContainerFlags_Metropolis(0x20014, 1, 1);
            vaWidgetSetFrameContainerFlags_Metropolis(0x20015, 1, 1);
            vaWidgetSetFrameContainerFlags_Metropolis(0x20016, 1, 1);

            if (DAT_002412a0 != (int *)0 && *DAT_002412a0 == 1) {
                void *provider = levelGetTextureProviderBase_Metropolis();
                vaWidgetSetFrameTexture_Metropolis(0x20004, provider, 0x62);
                vaWidgetSetFrameTexture_Metropolis(0x20003, provider, 0x63);
            }

            vaWidgetSetFrameContainerFlags_Metropolis(0x20010, 1, 0);
            vaWidgetSetFrameContainerFlags_Metropolis(0x20011, 1, 0);
            vaWidgetSetFrameContainerFlags_Metropolis(0x20012, 1, 0);
            vaWidgetSetFrameContainerFlags_Metropolis(0x20007, 1, 0);
            vaWidgetSetFrameContainerFlags_Metropolis(0x20008, 1, 0);
            vaWidgetSetFrameContainerFlags_Metropolis(0x20009, 1, 0);
            vaWidgetSetFrameContainerFlags_Metropolis(0x2000A, 1, 0);

            g_playerStatusGroupDirty_Metropolis[playerIndex] = 1;
        }
    } else {
        int targetWidget = widgetIds[slotIndex];
        vaWidgetSetTexture_Metropolis(targetWidget, textureId);

        if (useAltColor == 0) {
            vaWidgetSetColor_Metropolis(targetWidget, primaryColors[slotIndex]);
        } else {
            vaWidgetSetColor_Metropolis(targetWidget, altColors[slotIndex]);
        }

        if (textureId == 0) {
            vaWidgetSetFrameContainerFlags_Metropolis(targetWidget, 1, 0);
        } else {
            if (g_playerStatusGroupDirty_Metropolis[playerIndex] != 0) {
                vaWidgetSetFrameContainerFlags_Metropolis(0x20014, 1, 0);
                vaWidgetSetFrameContainerFlags_Metropolis(0x20015, 1, 0);
                vaWidgetSetFrameContainerFlags_Metropolis(0x20016, 1, 0);
                vaWidgetSetFrameContainerFlags_Metropolis(0x20017, 1, 0);
                vaWidgetSetFrameContainerFlags_Metropolis(0x20018, 1, 0);

                if (DAT_002412a0 != (int *)0 && *DAT_002412a0 == 1) {
                    void *provider = levelGetTextureProviderBase_Metropolis();
                    vaWidgetSetFrameTexture_Metropolis(0x20004, provider, 0x1F);
                    vaWidgetSetFrameTexture_Metropolis(0x20003, provider, 0x20);
                }

                vaWidgetSetFrameContainerFlags_Metropolis(0x20010, 1, 1);
                vaWidgetSetFrameContainerFlags_Metropolis(0x20011, 1, 1);
                vaWidgetSetFrameContainerFlags_Metropolis(0x20012, 1, 1);
                vaWidgetSetFrameContainerFlags_Metropolis(0x20007, 1, 1);
                vaWidgetSetFrameContainerFlags_Metropolis(0x20008, 1, 1);
                vaWidgetSetFrameContainerFlags_Metropolis(0x20009, 1, 1);
                vaWidgetSetFrameContainerFlags_Metropolis(0x2000A, 1, 1);

                g_playerStatusGroupDirty_Metropolis[playerIndex] = 0;
            }
            vaWidgetSetFrameContainerFlags_Metropolis(targetWidget, 1, 1);
        }
    }
}
