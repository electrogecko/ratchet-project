/* shelf-compile-profile: opt_stack_nosplit */
typedef struct {
    int f0;
    void* f4;
    int f8;
    int fc;
    int f10;
    int f14;
    int f18;
    int f1c;
} HudProvider;
extern void* D_002439C8;
HudProvider* uiInitStreamingHudImageProvider_Metropolis(HudProvider* a0) {
    a0->f0 = 1;
    a0->f4 = &D_002439C8;
    a0->f8 = 0;
    a0->fc = 0;
    a0->f10 = 0;
    a0->f14 = 0;
    a0->f18 = 0;
    a0->f1c = 0;
    return a0;
}
