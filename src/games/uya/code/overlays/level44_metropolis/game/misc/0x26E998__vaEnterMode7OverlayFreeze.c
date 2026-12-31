// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
// shelf-hoist-only: D_001D8658 D_001D865C
struct Moby
{
    char pad0[0x34];
    unsigned short f34;
    char pad36[0xCA];
};

extern int D_001D8658;
extern int D_001D865C;
extern int renderDeferredCallbackCount_Metropolis;
extern struct Moby *D_002485DC;
extern struct Moby *D_002485E4;
extern void vaModeRequestChange_Metropolis(int, int, int, int, int);
extern void renderSetScreenClearRgb_Metropolis(int, int, int);

void vaEnterMode7OverlayFreeze_Metropolis(int a0, int a1)
{
    struct Moby *m;
    vaModeRequestChange_Metropolis(7, 1, 0, 0, 0);
    D_001D865C = a1;
    D_001D8658 = a0;
    renderDeferredCallbackCount_Metropolis = 0;
    renderSetScreenClearRgb_Metropolis(0, 0, 0);
    for (m = D_002485DC; m < D_002485E4; m++)
    {
        m->f34 |= 0x80;
    }
}
