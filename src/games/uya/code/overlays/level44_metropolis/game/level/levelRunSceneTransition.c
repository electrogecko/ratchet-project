// shelf-compile-profile: g8_opt_stack_ps2eeas
// shelf-hoist-only: D_001DA120 D_001DA121 D_001DA140 D_001DA144 D_001DC7B8 D_001DC984

extern int D_002481C0, D_00248048, D_00244000, D_00240408;
extern unsigned char D_001DA120, D_001DA121, D_001DA144;
extern int D_001DC984, D_001DC7B8;
extern float D_001DA140;
extern void func_195AE8(void);
extern void levelUnloadCurrentSceneFallback_Metropolis(void);
extern int levelPrepareSceneTransition_Metropolis(void);
extern void renderResetPerFrameToggles_Metropolis(void);
extern void padUpdateAllControllers_Metropolis(void);
extern int levelTickSceneLoadCallbacks_Metropolis(int value);
extern void collisionCellRefreshForOcclusion_Metropolis(void);
extern void levelRenderLoadingFrameTail_Metropolis(void);
extern void uiMenuUpdateTransitionState_Metropolis(void);
extern void modeOverlayDispatchCurrentState_Metropolis(void);
extern void gfxWaitFrameDmaMask_Metropolis(int value);
extern void func_139E08(int value);
extern int levelLoadAdvanceStagedBootstrap_Metropolis(void);
extern void gfxFlushFrameDmaBuffer_Metropolis(void);
extern void gfxSwapFrameDmaBuffer_Metropolis(void);
extern void renderQueueOverlayDrawEnvPacket_Metropolis(void);
extern void levelEmitLoadingClearGifState_Metropolis(void);
extern void renderQueueClearAndDefaultGifState_Metropolis(int value);
extern void renderQueueMainDrawEnvPacket_Metropolis(void);
extern void renderQueueBlendStatePreset_Metropolis(int value);
extern void renderStepBlackFadeFrames_Metropolis(int value);
extern void levelFinalizeSceneTransition_Metropolis(void);

int levelRunSceneTransition_Metropolis(void)
{
    int done;
    register int level __asm__("$3");
    register int frame __asm__("$3");

    func_195AE8();
    level = D_002481C0;
    if (level < 0) {
        levelUnloadCurrentSceneFallback_Metropolis();
        return 1;
    }
    done = 0;
    func_195AE8();
    levelPrepareSceneTransition_Metropolis();
    func_195AE8();
    D_001DA120 = 0;
    D_001DA121 = 0;
    /* Queue the initial frame before the first loading tick. */
    goto flush;
    do {
        renderResetPerFrameToggles_Metropolis();
        padUpdateAllControllers_Metropolis();
        func_195AE8();
        done = levelTickSceneLoadCallbacks_Metropolis(D_001DA120);
        D_001DC984 = 0;
        collisionCellRefreshForOcclusion_Metropolis();
        levelRenderLoadingFrameTail_Metropolis();
        uiMenuUpdateTransitionState_Metropolis();
        modeOverlayDispatchCurrentState_Metropolis();
        gfxWaitFrameDmaMask_Metropolis(1);
        func_139E08(0);

        /* The GP-relative store advances the same runtime counter. */
        frame = D_00248048;
        D_001DC7B8 = frame + 1;
        if (!D_00244000)
            D_001DA121 = levelLoadAdvanceStagedBootstrap_Metropolis() != 0;
        D_001DA120 = D_00240408 >= 2;
flush:
        gfxFlushFrameDmaBuffer_Metropolis();
        gfxSwapFrameDmaBuffer_Metropolis();
        renderQueueOverlayDrawEnvPacket_Metropolis();
        if (D_001DA144)
            levelEmitLoadingClearGifState_Metropolis();
        else
            renderQueueClearAndDefaultGifState_Metropolis(1);
        renderQueueMainDrawEnvPacket_Metropolis();
        renderQueueBlendStatePreset_Metropolis(0);
    } while (!done);
    gfxWaitFrameDmaMask_Metropolis(1);
    func_139E08(0);
    if (D_001DA140 > 0.0f)
        renderStepBlackFadeFrames_Metropolis(2);
    levelFinalizeSceneTransition_Metropolis();
    return 1;
}
