/* shelf-compile-profile: shared */

#include "uya_overlay_types.h"

typedef struct SessionHostTable_Metropolis {
    unsigned char pad0[0x12C];
    int count;
    unsigned char pad1[0x18];
    int hosts[16];
} SessionHostTable_Metropolis;

extern SessionHostTable_Metropolis g_sessionHostTable_Metropolis;

int guberIsHostInSessionList_Metropolis(int peer)
{
    int i;

    for (i = 0; i < g_sessionHostTable_Metropolis.count; i++) {
        if (g_sessionHostTable_Metropolis.hosts[i] == peer) {
            return 1;
        }
    }
    return 0;
}
