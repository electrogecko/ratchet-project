// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D81D4

extern unsigned char D_001D81D4;
extern void uiMenuLifecycleNoop_Metropolis(int active);
extern void vaCreateWidgetFrameContainer_Metropolis(void *owner);
extern int uiEnsureFrameWidget30_Metropolis(int frame);
extern int uiEnsureTextWidget64_Metropolis(int frame);
extern int vaWidgetSetFrameContainerFlags_Metropolis(int frame, int flags, int set);
extern char *vaUiMsgStringFunc_Metropolis(int id);
extern int vaWidgetSetText_Metropolis(int frame, const char *text);
extern int vaWidgetSetColor_Metropolis(int frame, int color);
extern int vaWidgetSetPosition_Metropolis(int frame, float x, float y);
extern int vaAddFrameToContainer_Metropolis(int parent, int child);
extern void vaSetLayerInActiveGroup_Metropolis(int layer, int frame);
extern void uiSetMenuHandleState_Metropolis(int handle, int state);
extern void uiHidePlayerRosterHud_Metropolis(void);

void uiEnterPlayerRosterHud_Metropolis(int handle)
{
    int i;

    D_001D81D4 = 1;
    uiMenuLifecycleNoop_Metropolis(1);
    vaCreateWidgetFrameContainer_Metropolis((void *)0x60000);
    uiEnsureFrameWidget30_Metropolis(0x60001);
    uiEnsureFrameWidget30_Metropolis(0x60002);
    uiEnsureFrameWidget30_Metropolis(0x60003);
    uiEnsureFrameWidget30_Metropolis(0x60004);

    uiEnsureTextWidget64_Metropolis(0x60005);
    vaWidgetSetFrameContainerFlags_Metropolis(0x60005, 1, 0);
    vaWidgetSetFrameContainerFlags_Metropolis(0x60005, 64, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x60005, 8192, 1);
    vaWidgetSetText_Metropolis(0x60005, vaUiMsgStringFunc_Metropolis(4914));
    vaWidgetSetColor_Metropolis(0x60005, 0x8066CCFF);
    vaWidgetSetPosition_Metropolis(0x60005, 0.28f, 0.25f);
    vaAddFrameToContainer_Metropolis(0x60001, 0x60005);

    uiEnsureTextWidget64_Metropolis(0x60006);
    vaWidgetSetFrameContainerFlags_Metropolis(0x60006, 1, 0);
    vaWidgetSetFrameContainerFlags_Metropolis(0x60006, 64, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x60006, 8192, 1);
    vaWidgetSetText_Metropolis(0x60006, vaUiMsgStringFunc_Metropolis(4918));
    vaWidgetSetColor_Metropolis(0x60006, 0x8066CCFF);
    vaWidgetSetPosition_Metropolis(0x60006, 0.62f, 0.25f);
    vaAddFrameToContainer_Metropolis(0x60001, 0x60006);

    uiEnsureTextWidget64_Metropolis(0x60007);
    vaWidgetSetFrameContainerFlags_Metropolis(0x60007, 1, 0);
    vaWidgetSetFrameContainerFlags_Metropolis(0x60007, 64, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x60007, 8192, 1);
    vaWidgetSetText_Metropolis(0x60007, vaUiMsgStringFunc_Metropolis(4919));
    vaWidgetSetColor_Metropolis(0x60007, 0x8066CCFF);
    vaWidgetSetPosition_Metropolis(0x60007, 0.83f, 0.25f);
    vaAddFrameToContainer_Metropolis(0x60001, 0x60007);

    /* One entry per column for each of the sixteen roster slots. */
    for (i = 0; i < 16; i++) {

        uiEnsureTextWidget64_Metropolis(0x60008 + i);
        vaWidgetSetFrameContainerFlags_Metropolis(0x60008 + i, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x60008 + i, 64, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(0x60008 + i, 8192, 1);
        vaWidgetSetColor_Metropolis(0x60008 + i, 0x8066CCFF);
        vaAddFrameToContainer_Metropolis(0x60002, 0x60008 + i);

        uiEnsureTextWidget64_Metropolis(0x60018 + i);
        vaWidgetSetFrameContainerFlags_Metropolis(0x60018 + i, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x60018 + i, 64, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(0x60018 + i, 8192, 1);
        vaWidgetSetColor_Metropolis(0x60018 + i, 0x8066CCFF);
        vaAddFrameToContainer_Metropolis(0x60003, 0x60018 + i);

        uiEnsureTextWidget64_Metropolis(0x60028 + i);
        vaWidgetSetFrameContainerFlags_Metropolis(0x60028 + i, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x60028 + i, 64, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(0x60028 + i, 8192, 1);
        vaWidgetSetColor_Metropolis(0x60028 + i, 0x8066CCFF);
        vaAddFrameToContainer_Metropolis(0x60004, 0x60028 + i);
    }

    uiEnsureTextWidget64_Metropolis(0x60038);
    vaWidgetSetFrameContainerFlags_Metropolis(0x60038, 1, 0);
    vaWidgetSetFrameContainerFlags_Metropolis(0x60038, 64, 1);
    vaWidgetSetText_Metropolis(0x60038, vaUiMsgStringFunc_Metropolis(4773));
    vaWidgetSetColor_Metropolis(0x60038, 0x8066CCFF);
    vaWidgetSetPosition_Metropolis(0x60038, 0.5f, 0.8438f);
    vaAddFrameToContainer_Metropolis(0x60001, 0x60038);

    vaAddFrameToContainer_Metropolis(0x60000, 0x60001);
    vaAddFrameToContainer_Metropolis(0x60000, 0x60002);
    vaAddFrameToContainer_Metropolis(0x60000, 0x60003);
    vaAddFrameToContainer_Metropolis(0x60000, 0x60004);
    vaSetLayerInActiveGroup_Metropolis(24, 0x60000);
    uiSetMenuHandleState_Metropolis(handle, 1);
    uiHidePlayerRosterHud_Metropolis();
    uiMenuLifecycleNoop_Metropolis(0);
}
