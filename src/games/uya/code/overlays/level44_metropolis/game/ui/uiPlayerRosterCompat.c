/* shelf-compile-profile: opt_stack */

/* UI Subsystem: Player Roster Compatibility Dispatchers
 *
 * Dispatches player roster prompt, primary/secondary flags, HUD requests,
 * and visibility state based on uiUseNewPlayerRosterBackend_Metropolis.
 */

int uiUseNewPlayerRosterBackend_Metropolis(void);
void uiSetPlayerRosterPromptFlag_Metropolis(int playerIndex, int enabled);
void uiLegacySetPlayerRosterPromptFlag_Metropolis(int playerIndex, int enabled);
void uiSetPlayerRosterPrimaryFlag_Metropolis(int playerIndex, int enabled);
void uiLegacySetPlayerRosterPrimaryFlag_Metropolis(int playerIndex, int enabled);
int uiGetPlayerRosterSecondaryFlag_Metropolis(int playerIndex);
int uiLegacyGetPlayerRosterSecondaryFlag_Metropolis(int playerIndex);
void uiSetPlayerRosterSecondaryFlag_Metropolis(int playerIndex, int enabled);
void uiLegacySetPlayerRosterSecondaryFlag_Metropolis(int playerIndex, int enabled);
int uiHasPlayerRosterHudRequest_Metropolis(int playerIndex);
int uiLegacyHasPlayerRosterHudRequest_Metropolis(int playerIndex);
void uiUpdatePlayerRosterHudVisibility_Metropolis(int playerIndex, int visibleFrames);
void uiLegacyUpdatePlayerRosterHudVisibility_Metropolis(int playerIndex, int visibleFrames);

void uiSetPlayerRosterPromptFlagCompat_Metropolis(int playerIndex, int enabled)
{
    if (uiUseNewPlayerRosterBackend_Metropolis())
        uiSetPlayerRosterPromptFlag_Metropolis(playerIndex, enabled);
    else
        uiLegacySetPlayerRosterPromptFlag_Metropolis(playerIndex, enabled);
}

void uiSetPlayerRosterPrimaryFlagCompat_Metropolis(int playerIndex, int enabled)
{
    if (uiUseNewPlayerRosterBackend_Metropolis())
        uiSetPlayerRosterPrimaryFlag_Metropolis(playerIndex, enabled);
    else
        uiLegacySetPlayerRosterPrimaryFlag_Metropolis(playerIndex, enabled);
}

int uiGetPlayerRosterSecondaryFlagCompat_Metropolis(int playerIndex)
{
    if (uiUseNewPlayerRosterBackend_Metropolis())
        return uiGetPlayerRosterSecondaryFlag_Metropolis(playerIndex);
    return uiLegacyGetPlayerRosterSecondaryFlag_Metropolis(playerIndex);
}

void uiSetPlayerRosterSecondaryFlagCompat_Metropolis(int playerIndex, int enabled)
{
    if (uiUseNewPlayerRosterBackend_Metropolis())
        uiSetPlayerRosterSecondaryFlag_Metropolis(playerIndex, enabled);
    else
        uiLegacySetPlayerRosterSecondaryFlag_Metropolis(playerIndex, enabled);
}

int uiHasPlayerRosterHudRequestCompat_Metropolis(int playerIndex)
{
    if (uiUseNewPlayerRosterBackend_Metropolis())
        return uiHasPlayerRosterHudRequest_Metropolis(playerIndex);
    return uiLegacyHasPlayerRosterHudRequest_Metropolis(playerIndex);
}

void uiUpdatePlayerRosterHudVisibilityCompat_Metropolis(int playerIndex, int visibleFrames)
{
    if (uiUseNewPlayerRosterBackend_Metropolis())
        uiUpdatePlayerRosterHudVisibility_Metropolis(playerIndex, visibleFrames);
    else
        uiLegacyUpdatePlayerRosterHudVisibility_Metropolis(playerIndex, visibleFrames);
}
