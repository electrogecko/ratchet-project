/* shelf-compile-profile: shared */

#include "uya_overlay_types.h"

typedef struct ModeOverlayStateTable_Metropolis {
    unsigned char pad0[0x16C];
    int f16c;
    unsigned char pad1[0x0C];
    int f17c;
} ModeOverlayStateTable_Metropolis;

extern void (*D_001D7960)(void);
extern ModeOverlayStateTable_Metropolis g_modeOverlayStateTable_Metropolis;

void modeOverlayEnterState1AfterCallback_Metropolis(void)
{
    if (D_001D7960 != 0) {
        D_001D7960();
        D_001D7960 = 0;
    }
    if (g_modeOverlayStateTable_Metropolis.f16c == 0) {
        g_modeOverlayStateTable_Metropolis.f17c = 1;
    }
    *(int *)0x240578 = 1;
}
