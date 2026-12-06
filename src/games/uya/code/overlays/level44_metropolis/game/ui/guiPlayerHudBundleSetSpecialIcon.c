/* shelf-compile-profile: opt_stack_nosplit */
extern unsigned char *D_002412E4;
extern unsigned int guiBuildPulsedLerpColor_Metropolis(int a0, int a1, int a2, int a3, int t0, int t1);
extern unsigned int *guiBehaviorGetColorPtr_Metropolis(void *a0);
extern float *guiAnimImageBehaviorGetTintPtr_Metropolis(void *a0);
extern void guiBehaviorSetVisibleFloat_Metropolis(void *a0, int a1);

void guiPlayerHudBundleSetSpecialIcon_Metropolis(unsigned char *a0, int a1, float f12) {
    void *sub;
    unsigned int *p;
    if ((*(int *)(D_002412E4 + 452) & 0xf000) != 0) {
        guiBuildPulsedLerpColor_Metropolis(0, 0, 1, 0, 1, 0);
    }
    sub = a0 + 1576;
    p = guiBehaviorGetColorPtr_Metropolis(sub);
    *p = guiBuildPulsedLerpColor_Metropolis(0x331465b7, 0x706ec8ff, 20, 0, 0, 0);
    *guiAnimImageBehaviorGetTintPtr_Metropolis(sub) = f12;
    guiBehaviorSetVisibleFloat_Metropolis(sub, a1);
}
