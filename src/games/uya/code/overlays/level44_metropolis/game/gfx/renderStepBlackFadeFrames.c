extern unsigned int D_00248048;
extern unsigned int *D_00249150;
extern char D_1A3AC0[];
extern void gfxWaitFrameDmaMask_Metropolis(int value);
extern void func_139E08(int value);
extern void gfxResetFrameDmaDoubleBuffer_Metropolis(void);
extern void renderQueueMainDrawEnvPacket_Metropolis(void);
extern void renderQueueBlendStatePreset_Metropolis(int value);
extern void renderQueueOverlayDrawEnvPacket_Metropolis(void);
extern void vaVU0_addGSRegister_Metropolis(int reg, unsigned long value);
extern void gfxFlushFrameDmaBuffer_Metropolis(void);
extern void gfxSwapFrameDmaBuffer_Metropolis(void);

void renderStepBlackFadeFrames_Metropolis(int frames)
{
    int i;
    register unsigned int frame __asm__("$3");

    gfxWaitFrameDmaMask_Metropolis(1);
    func_139E08(0);
    frame = D_00248048;
    D_00248048 = frame + 1;
    gfxResetFrameDmaDoubleBuffer_Metropolis();

    /* Retail advances the counter before and after any fade frames. */
    for (i = frames - 1; i >= 0; i--) {
        renderQueueMainDrawEnvPacket_Metropolis();
        renderQueueBlendStatePreset_Metropolis(1);
        renderQueueOverlayDrawEnvPacket_Metropolis();
        vaVU0_addGSRegister_Metropolis(66, 0x8000000044UL);
        vaVU0_addGSRegister_Metropolis(1, (unsigned long)(128 - (i * 128) / (i + 1)) << 24);
        D_00249150[0] = 0x30000014U;
        D_00249150[1] = (unsigned int)D_1A3AC0;
        D_00249150[2] = 0;
        D_00249150[3] = 0x50000014U;
        D_00249150 += 4;
        gfxWaitFrameDmaMask_Metropolis(1);
        func_139E08(0);
        frame = D_00248048;
        D_00248048 = frame + 1;
        gfxFlushFrameDmaBuffer_Metropolis();
        gfxSwapFrameDmaBuffer_Metropolis();
    }

    gfxWaitFrameDmaMask_Metropolis(1);
    func_139E08(0);
    frame = D_00248048;
    D_00248048 = frame + 1;
    gfxResetFrameDmaDoubleBuffer_Metropolis();
    renderQueueMainDrawEnvPacket_Metropolis();
    renderQueueBlendStatePreset_Metropolis(1);
}
