// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
// shelf-hoist-only: D_001DA121 D_001DDA30 D_001DA114

typedef struct {
    unsigned char pad[348];
    int state;
    int unused;
    int request;
} Transition;

extern Transition D_1A4560;
extern unsigned char D_2257E0[];
extern int D_0024040C;
extern unsigned char D_001DA121;
extern int D_001DDA30;
extern void (*D_001DA114)(void);
extern void func_1264E0(int value);
extern void func_139E08(int value);
extern void func_195AE8(void);
extern void uiMenuUpdateTransitionState_Metropolis(void);
extern void modeOverlayDispatchCurrentState_Metropolis(void);
extern int levelLoadAdvanceStagedBootstrap_Metropolis(void);
extern void func_193C70(int value);
extern int func_193680(void);
extern void func_193C40(void);
extern void func_194C78(void *callback);
extern int func_194B28(int value);
extern void gfxRemoveDmaInterruptHandlers_Metropolis(void);
extern void renderResetPerFrameToggles_Metropolis(void);

void levelFinalizeSceneTransition_Metropolis(void)
{
    /* Keep this absolute clear after the flag load and out of the branch
       delay slot. Its address expansion needs two instructions. */
    __asm__ volatile ("sw $0,%0" : "=m"(D_0024040C) : "r"(D_001DA121));
    while (!D_001DA121) {
        func_1264E0(0);
        func_139E08(0);
        func_195AE8();
        uiMenuUpdateTransitionState_Metropolis();
        modeOverlayDispatchCurrentState_Metropolis();
        D_001DA121 = levelLoadAdvanceStagedBootstrap_Metropolis() != 0;
    }

    while (D_1A4560.state != 2 || D_1A4560.request >= 0) {
        func_1264E0(0);
        func_139E08(0);
        uiMenuUpdateTransitionState_Metropolis();
        modeOverlayDispatchCurrentState_Metropolis();
        func_195AE8();
    }

    if (D_001DDA30)
        func_193C70(D_001DDA30);
    while (func_193680())
        func_195AE8();
    func_193C40();
    func_194C78(0);
    /* Both calls occur in retail. */
    func_194B28(0);
    func_194B28(0);
    D_2257E0[7] = 0;
    gfxRemoveDmaInterruptHandlers_Metropolis();
    if (D_001DA114)
        D_001DA114();
    renderResetPerFrameToggles_Metropolis();
}
