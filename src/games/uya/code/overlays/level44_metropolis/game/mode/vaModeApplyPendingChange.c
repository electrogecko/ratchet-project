#include "metropolis_quadword.h"

extern int g_modeCurrentGameplayMode_Metropolis, g_modeOverlayCurrentStreamState_Metropolis;
extern int D_001D71FC, D_0024355C;
extern int *D_002412A0;
extern int D_001D7204, D_00243560, D_00243564, D_00243EE8;
extern unsigned char *D_0024356C;
extern float D_00259A30[];
extern unsigned char *D_0025B9AC[], *D_00240400, *D_002403FC;
extern void modeOverlayExitToGameplay_Metropolis(void);
extern void modeResumeAfterLevelStream_Metropolis(void);
extern void cameraRequestProjectionScaleTransition_Metropolis(int index, float scale, float x, float y, float z, int frames, int mode);
extern void renderRefreshProjectionScalars_Metropolis(void);
extern void vaExitMode7OverlayFreeze_Metropolis(void);
extern void mode8Exit_Metropolis(void);
extern void mode11ExitNoop_Metropolis(void);
extern void mode10ExitNoop_Metropolis(void);
extern void mode12ExitNoop_Metropolis(void);
extern void mode4PageCarouselLeaveThunk_Metropolis(void);
extern void renderStepBlackFadeFrames_Metropolis(int value);
extern void ResetTieLightingCache_Metropolis(void);
extern void vaModeSetPostChangeCooldown_Metropolis(int value);
extern void modeOverlayEnterState_Metropolis(int arg, int flags);
extern void modeRequestLevelStreamByIndex_Metropolis(int value);
extern void vaEnterMode7OverlayFreeze_Metropolis(int arg, int flags);
/* This empty entry receives no explicit argument from the dispatcher. */
extern void mode8Enter_Metropolis();
extern void mode11EnterNoop_Metropolis(void);
extern void mode10EnterNoop_Metropolis(void);
extern void memClearBlock16_Metropolis(UyaQuadword *p, int size);
extern void mode12EnterNoop_Metropolis(void);
extern void uiStartModeChangePrompt_Metropolis(int value);
extern void mode4PageCarouselEnterThunk_Metropolis(void);

void vaModeApplyPendingChange_Metropolis(void)
{
    D_001D71FC = g_modeCurrentGameplayMode_Metropolis;
    if (g_modeOverlayCurrentStreamState_Metropolis == -2)
        return;
    if (D_0024355C > 0) {
        D_0024355C--;
        return;
    }

    switch (g_modeCurrentGameplayMode_Metropolis) {
    case 4: modeOverlayExitToGameplay_Metropolis(); break;
    case 1:
        modeResumeAfterLevelStream_Metropolis();
        D_00259A30[0] = 0.62f;
        cameraRequestProjectionScaleTransition_Metropolis(0, 1.1100293f, 0.005f, 0.2f, 0.0f, 0, 3);
        renderRefreshProjectionScalars_Metropolis();
        break;
    case 7: vaExitMode7OverlayFreeze_Metropolis(); break;
    case 8: mode8Exit_Metropolis(); break;
    case 11: mode11ExitNoop_Metropolis(); break;
    case 10: mode10ExitNoop_Metropolis(); break;
    case 12: mode12ExitNoop_Metropolis(); break;
    case 9: mode4PageCarouselLeaveThunk_Metropolis(); break;
    case 17:
        D_001D7204 = *D_002412A0 - 1;
        renderStepBlackFadeFrames_Metropolis(2);
        ResetTieLightingCache_Metropolis();
        break;
    /* The exit and entry tables each cover modes 0 through 18. */
    case 0:
    case 18:
        break;
    }

    vaModeSetPostChangeCooldown_Metropolis(10);
    {
        register int mode __asm__("$3") = g_modeOverlayCurrentStreamState_Metropolis;
        switch (mode) {
        case 4: modeOverlayEnterState_Metropolis(D_00243560, D_00243564); break;
        case 1: modeRequestLevelStreamByIndex_Metropolis(D_00243564); break;
        case 7: {
            int arg = D_00243EE8;
            if (D_00243560) arg = D_00243560;
            vaEnterMode7OverlayFreeze_Metropolis(arg, D_00243564); break;
        }
        case 8: mode8Enter_Metropolis(); break;
        case 11: mode11EnterNoop_Metropolis(); break;
        case 10: mode10EnterNoop_Metropolis(); break;
        case 12: {
            unsigned char *end = D_0025B9AC[0];
            D_00240400 = end;
            D_002403FC = D_00240400 - 0x300000;
            memClearBlock16_Metropolis((UyaQuadword *)D_002403FC, 0x300000);
            mode12EnterNoop_Metropolis();
            break;
        }
        case 18: uiStartModeChangePrompt_Metropolis(D_00243560); break;
        case 9: mode4PageCarouselEnterThunk_Metropolis(); break;
        case 0:
            break;
        }
    }

    if (D_0024356C)
        *D_0024356C = 1;
    g_modeCurrentGameplayMode_Metropolis = g_modeOverlayCurrentStreamState_Metropolis;
    g_modeOverlayCurrentStreamState_Metropolis = -2;
    D_0024356C = 0;
}
