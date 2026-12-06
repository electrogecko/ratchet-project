/* shelf-compile-profile: g8_opt_stack */
#include "uya_overlay_types.h"

extern int D_001D9700;
extern int D_001D9704;
extern int D_001D9708;
extern int D_001D970C;
extern int D_001D9710;

void memClear_Metropolis(int, int);

void levelSetupStreamingCopyBuffers_Metropolis(int a0, int a1, int a2, int a3) {
    a0 = (a0 + 63) & ~63;
    a2 = (a2 + 63) & ~63;
    D_001D9708 = a2;
    D_001D970C = a3;
    D_001D9700 = a0;
    D_001D9704 = a1;
    D_001D9710 = 0;
    memClear_Metropolis(a0, a1);
    memClear_Metropolis(D_001D9708, D_001D970C);
}
