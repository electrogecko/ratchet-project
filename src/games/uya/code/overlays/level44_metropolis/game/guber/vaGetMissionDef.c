/* shelf-compile-profile: shared */
#include "uya_overlay_types.h"

extern char g_playerTable[];

void *vaGetMissionDef_Metropolis(int index) {
    return g_playerTable + index * 17664;
}
