// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
// shelf-hoist-only: D_001D4CEC D_001D5BCC

typedef struct {
    unsigned char pad[24];
    short pending;
    unsigned char rest[322];
    int state;
    int unused;
    int request;
    int gap[5];
    int active;
} Transition;

typedef struct {
    int reserved[36];
    int handles[6];
} Slots;

extern int D_25B840[], D_25BA00[];
extern unsigned char D_2257E0[];
extern Slots D_1FE1A0;
extern Transition D_1A4560;
extern int D_002481EC, D_0024057C, D_001D4CEC, D_002481C0, D_001D5BCC;
extern void memFill32_Metropolis(void *dst, int fill, int count);
extern int vaModeRequestChange_Metropolis(int mode, int push, int arg, int flags, unsigned char *done);
extern void vaModeApplyPendingChange_Metropolis(void);
extern void func_1264E0(int value);
extern void func_194CB8(int a, int b, int c, int d, int e);
extern void func_194760(void);
extern int func_193680(void);
extern void soundResetRuntimeState_Metropolis(void);
extern void vaStopTrackFunc_Metropolis(void);
extern void func_193C70(int value);
extern void func_193C40(void);
extern void uiMenuUpdateTransitionState_Metropolis(void);
extern void modeOverlayDispatchCurrentState_Metropolis(void);
extern void func_194C78(void *callback);
extern short assetPumpTransfersUntilIdle_Metropolis(int value);
extern void func_195AE8(void);
extern void renderStepBlackFadeFrames_Metropolis(int value);
extern void levelLoadKickTransitionPackageTransfer_Metropolis(void);
extern int func_194B28(int value);
extern void gfxRemoveDmaInterruptHandlers_Metropolis(void);

void levelUnloadCurrentSceneFallback_Metropolis(void)
{
    int i;

    memFill32_Metropolis(D_25B840, -1, 128);
    vaModeRequestChange_Metropolis(6, 2, 0, 0, 0);
    vaModeApplyPendingChange_Metropolis();
    D_25BA00[4] |= 0x80000000;
    func_1264E0(0);
    func_194CB8(2, 0, 0, 0, 0);
    func_194760();
    func_193680();
    soundResetRuntimeState_Metropolis();
    vaStopTrackFunc_Metropolis();

    D_2257E0[7] = 1;
    for (i = 0; i < 6; i++) {
        if (D_1FE1A0.handles[i]) {
            func_193C70(D_1FE1A0.handles[i]);
            func_193C40();
            D_002481EC = 0;
            D_1FE1A0.handles[i] = 0;
        }
    }

    /* Dispatch until both the current state and pending request settle. */
    while (D_1A4560.state >= 3 || D_1A4560.request >= 0) {
        uiMenuUpdateTransitionState_Metropolis();
        modeOverlayDispatchCurrentState_Metropolis();
    }
    if (D_1A4560.active)
        D_1A4560.active = 0;
    if (D_1A4560.pending >= 0)
        D_1A4560.pending = -1;

    D_001D4CEC = D_0024057C & ~0x200;
    func_194C78(0);
    {
        register unsigned char *flags __asm__("$3") = D_2257E0;
        flags[7] = 0;
    }
    assetPumpTransfersUntilIdle_Metropolis(1);
    while (func_193680())
        func_195AE8();

    D_2257E0[7] = 1;
    renderStepBlackFadeFrames_Metropolis(6);
    D_001D5BCC = D_002481C0;
    levelLoadKickTransitionPackageTransfer_Metropolis();
    func_194B28(0);
    D_2257E0[7] = 0;
    gfxRemoveDmaInterruptHandlers_Metropolis();
}
