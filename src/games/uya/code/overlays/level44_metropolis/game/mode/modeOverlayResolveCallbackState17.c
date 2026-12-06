/* shelf-compile-profile: g8_opt_stack */

struct ModeOverlayStateTable_Metropolis {
    char pad0[24];
    short f18;
    char pad1[328 - 26];
    int f148;
    char pad2[348 - 332];
    int f15c;
    int pad3;
    int f164;
};

extern struct ModeOverlayStateTable_Metropolis g_modeOverlayStateTable_Metropolis;
extern void (*D_001D795C)(void);
extern unsigned short D_001D7968;

void modeOverlayResolveCallbackState17_Metropolis(void) {
    if (g_modeOverlayStateTable_Metropolis.f15c == 2 &&
        g_modeOverlayStateTable_Metropolis.f164 < 0) {
        if (D_001D795C != 0) {
            D_001D795C();
            D_001D795C = 0;
        }
        g_modeOverlayStateTable_Metropolis.f18 = D_001D7968;
        g_modeOverlayStateTable_Metropolis.f148 = 0;
        *(int *)0x00240578 = 23;
    }
}
