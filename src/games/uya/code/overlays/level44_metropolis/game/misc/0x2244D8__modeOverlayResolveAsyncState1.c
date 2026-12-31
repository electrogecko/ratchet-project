// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D7958
struct SaveState
{
    char pad0[0x24];
    int f24;
    char pad28[0x134];
    int f15c;
    int f160;
    int f164;
    int f168;
    int f16c;
};

extern struct SaveState D_1A4560;
extern int D_00240578;
extern int D_0024057C;
extern void (*D_001D7958)(void);

void modeOverlayResolveAsyncState1_Metropolis(void)
{
    D_0024057C &= ~2;
    if (D_1A4560.f15c != 2) return;
    if (D_1A4560.f164 >= 0) return;
    if (D_1A4560.f16c != 0 || D_1A4560.f24 != 0)
    {
        D_0024057C |= 0x40;
        D_00240578 = 0x18;
    }
    else
    {
        D_00240578 = 1;
    }
    if (D_001D7958 != 0)
    {
        D_001D7958();
        D_001D7958 = 0;
    }
}
