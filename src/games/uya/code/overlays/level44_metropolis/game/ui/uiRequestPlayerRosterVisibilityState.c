#include "uya_overlay_types.h"

extern int g_1daeb0_3[2];

void uiRequestPlayerRosterVisibilityState_Metropolis(int playerIndex)
{
    if (g_1daeb0_3[playerIndex] == 0) {
        g_1daeb0_3[playerIndex] = 1;
    }
}
