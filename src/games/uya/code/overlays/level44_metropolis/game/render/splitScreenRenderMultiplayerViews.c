typedef void (*Selector)(void);
extern int D_00242A94, D_002412A8, D_002490A0;
extern char *D_00249074, *D_002490D8[];
extern Selector D_002480C0[4];
extern int D_002480D0[4];
extern char func_00438270[];
extern void splitScreenSelectViewSlot1_Metropolis(void);
extern void splitScreenSelectViewSlot2_Metropolis(void);
extern void splitScreenSelectViewSlot3_Metropolis(void);
extern int D_001D5A0C, D_001DC7B4;
extern unsigned long D_00240380;
extern int D_00240484, *D_002412A0, D_00242B80, D_002481C4, D_00248048;
extern int D_001A5990[];
#define TIMER (*(volatile int *)0x10000800)
#define BLACK 0x80000000UL
extern void gfxWaitFrameDmaMask_Metropolis(int);
extern void gfxResetFrameDmaDoubleBuffer_Metropolis(void);
extern void func_193680(void);
extern void renderFlushClipVolumeQueue_Metropolis(void);
extern void splitScreenRankViewSlotsByFrameAge_Metropolis(int, int *);
extern void splitScreenRenderViewSlot_Metropolis(int, int, int, int);
extern void fontInvalidateGsTextureCache_Metropolis(void);
extern void effectClearQueuedScreenSprites_Metropolis(int);
extern void renderApplyViewportLayout_Metropolis(int);
extern void renderEmitBaseVu1GsState_Metropolis(void);
extern void vaVU0_addGSRegister_Metropolis(int, int);
extern void renderDrawSolidRect_Metropolis(int, int, int, int, unsigned long);
extern void vaSetupGifPaging_Metropolis(int);
extern int vaModeIsPendingChange_Metropolis(int);
extern void uiEngineRenderSelectedGroup_Metropolis(int);
extern void vaDoGifPaging_Metropolis(void);
extern void gfxFlushFrameDmaBuffer_Metropolis(void);
extern void gfxSwapFrameDmaBuffer_Metropolis(void);
extern void vaModeTickPostChangeCooldown_Metropolis(void);
extern void splitScreenRenderGameplayPass_Metropolis(void);
extern void func_139E08(int);
extern void cameraUpdateAllPlayersAndDefaultView_Metropolis(void);
extern void vaModeApplyPendingChange_Metropolis(void);
extern void renderQueueOverlayDrawEnvPacket_Metropolis(void);
extern void renderQueueClearAndDefaultGifState_Metropolis(int);
extern void renderQueueMainDrawEnvPacket_Metropolis(void);

void splitScreenRenderMultiplayerViews_Metropolis(void)
{
    int cutoff;
    register int test __asm__("$3");
    register int region __asm__("$4");
    register int ticks __asm__("$5");
    int order[4], triple[3];

    /* The identical setup arms retain the initial layout read and comparison constant. */
    if (D_00242A94 == 1) {
        D_002490D8[0] = D_00249074;
        D_002490D8[1] = D_00249074 + 0x80000;
        D_002490A0 = 0x8000;
    } else {
        D_002490D8[0] = D_00249074;
        D_002490D8[1] = D_00249074 + 0x80000;
        D_002490A0 = 0x8000;
    }
    D_002480C0[0] = (Selector)(func_00438270 + 8);
    D_002480C0[1] = splitScreenSelectViewSlot1_Metropolis;
    D_002480C0[2] = splitScreenSelectViewSlot2_Metropolis;
    D_002480C0[3] = splitScreenSelectViewSlot3_Metropolis;
    D_002480D0[0] = 0;
    D_002480D0[1] = 0;
    D_002480D0[2] = 0;
    D_002480D0[3] = 0;
    gfxWaitFrameDmaMask_Metropolis(1);
    gfxResetFrameDmaDoubleBuffer_Metropolis();
    D_00242B80 = 1;

    while (!D_002412A8 && D_00242A94) {
        D_00240380 += (unsigned)TIMER;
        TIMER = 0;
        D_001D5A0C = 1;
        func_193680();
        renderFlushClipVolumeQueue_Metropolis();
        D_001DC7B4 = 191;

        switch (D_00242A94) {
        case 1:
            splitScreenRankViewSlotsByFrameAge_Metropolis(2, order);
            splitScreenRenderViewSlot_Metropolis(order[0], order[0] + 1, 1, 0);
            fontInvalidateGsTextureCache_Metropolis();
            splitScreenRenderViewSlot_Metropolis(order[1], order[1] + 1, 0, 1);
            break;
        case 2:
            splitScreenRankViewSlotsByFrameAge_Metropolis(3, triple);
            splitScreenRenderViewSlot_Metropolis(triple[0], triple[0] + 3, 1, 0);
            fontInvalidateGsTextureCache_Metropolis();
            splitScreenRenderViewSlot_Metropolis(triple[1], triple[1] + 3, 0, 0);
            fontInvalidateGsTextureCache_Metropolis();
            splitScreenRenderViewSlot_Metropolis(triple[2], triple[2] + 3, 0, 1);
            break;
        case 3:
        default:
            splitScreenRankViewSlotsByFrameAge_Metropolis(4, order);
            splitScreenRenderViewSlot_Metropolis(order[0], order[0] + 6, 1, 0);
            fontInvalidateGsTextureCache_Metropolis();
            splitScreenRenderViewSlot_Metropolis(order[1], order[1] + 6, 0, 0);
            fontInvalidateGsTextureCache_Metropolis();
            splitScreenRenderViewSlot_Metropolis(order[2], order[2] + 6, 0, 0);
            fontInvalidateGsTextureCache_Metropolis();
            splitScreenRenderViewSlot_Metropolis(order[3], order[3] + 6, 0, 1);
            break;
        }
        effectClearQueuedScreenSprites_Metropolis(0);
        renderApplyViewportLayout_Metropolis(0);
        renderEmitBaseVu1GsState_Metropolis();
        vaVU0_addGSRegister_Metropolis(71,
                ({ register int gs __asm__("$5") = 0x33001; __asm__("" : "+r"(gs) : : "$4"); gs; }));

        {
            register int top __asm__("$4") = 0;

            if (D_00242A94 == 1) {
                renderDrawSolidRect_Metropolis(top, D_00240484 >> 1, 341, 512, BLACK);
                renderDrawSolidRect_Metropolis(D_00240484 >> 1, D_00240484, 0, 170, BLACK);
                renderDrawSolidRect_Metropolis((D_00240484 >> 1) - 1, D_00240484 >> 1, 0, 512, BLACK);
            } else if (D_00242A94 == 2) {
                renderDrawSolidRect_Metropolis(D_00240484 >> 1, D_00240484, 256, 512, BLACK);
                renderDrawSolidRect_Metropolis(0, D_00240484, 255, 256, BLACK);
                renderDrawSolidRect_Metropolis((D_00240484 >> 1) - 1, D_00240484 >> 1, 0, 512, BLACK);
            } else {
                __asm__ ("" : : : "memory");
                renderDrawSolidRect_Metropolis(top, D_00240484, 255, 256, BLACK);
                renderDrawSolidRect_Metropolis((D_00240484 >> 1) - 1, D_00240484 >> 1, 0, 512, BLACK);
            }
        }

        vaSetupGifPaging_Metropolis(0);
        if (!vaModeIsPendingChange_Metropolis(3)) {
            __asm__ ("" : : : "$5");
            vaVU0_addGSRegister_Metropolis(71,
                ({ register int gs __asm__("$5") = 0x33001; __asm__("" : "+r"(gs) : : "$4"); gs; }));
            fontInvalidateGsTextureCache_Metropolis();
            uiEngineRenderSelectedGroup_Metropolis(4);
        }
        vaDoGifPaging_Metropolis();
        gfxWaitFrameDmaMask_Metropolis(1);
        gfxFlushFrameDmaBuffer_Metropolis();
        gfxSwapFrameDmaBuffer_Metropolis();
        vaModeTickPostChangeCooldown_Metropolis();
        splitScreenRenderGameplayPass_Metropolis();
        if (*D_002412A0 >= 3)
            D_00242B80 ^= 1;
        effectClearQueuedScreenSprites_Metropolis(0);

        region = *D_001A5990;
        __asm__ ("" : "+r"(region));
        ticks = TIMER;
        cutoff = region ? 11520 : 9600;
        test = ticks < cutoff;
        if (test)
            func_139E08(0);
        splitScreenRenderGameplayPass_Metropolis();
        if (*D_002412A0 >= 3)
            D_00242B80 ^= 1;
        if (*D_002412A0 >= 2)
            cameraUpdateAllPlayersAndDefaultView_Metropolis();

        region = *D_001A5990;
        __asm__ ("" : "+r"(region));
        ticks = TIMER;
        cutoff = region ? 23040 : 19200;
        test = ticks > cutoff;
        if (test) {
            D_001D5A0C = 2;
            effectClearQueuedScreenSprites_Metropolis(0);
            splitScreenRenderGameplayPass_Metropolis();
            if (*D_002412A0 >= 3)
                D_00242B80 ^= 1;
            if (*D_002412A0 >= 2)
                cameraUpdateAllPlayersAndDefaultView_Metropolis();
        }

        D_002481C4++;
        vaModeApplyPendingChange_Metropolis();
        renderQueueOverlayDrawEnvPacket_Metropolis();
        renderQueueClearAndDefaultGifState_Metropolis(1);
        renderQueueMainDrawEnvPacket_Metropolis();
        gfxWaitFrameDmaMask_Metropolis(1);
        func_139E08(0);
        {
            register int num __asm__("$3") = D_00248048 + 1;

            D_00248048 = num;
        }
        gfxFlushFrameDmaBuffer_Metropolis();
        gfxSwapFrameDmaBuffer_Metropolis();
    }
}
