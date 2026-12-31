// shelf-compile-profile: g8_opt_stack_eeas_loop6_g1
// shelf-hoist-only: D_001D8218 D_001D81F8

extern unsigned char D_001D8218[4];
extern float D_001D81F8;
extern int *D_002412A0;
extern const char D_00248C20[], D_00248C28[];
extern int uiGetActiveGroupIndex_Metropolis(void);
extern void uiMenuLifecycleNoop_Metropolis(int active);
extern int uiEnsureFrameWidget30_Metropolis(int id);
extern int uiEnsureFrameWidget48_Metropolis(int id);
extern int uiEnsureFrameWidget54_Metropolis(int id);
extern int uiEnsureTextWidget64_Metropolis(int id);
extern void *levelGetTextureProviderBase_Metropolis(void);
extern int vaWidgetSetFrameTexture_Metropolis(int id, void *source, int index);
extern int vaWidgetSetPosition_Metropolis(int id, float x, float y);
extern int vaWidgetSetColor_Metropolis(int id, int color);
extern int vaWidgetSetScale_Metropolis(int id, float x, float y);
extern int vaWidgetSetFrameContainerFlags_Metropolis(int id, int flags, int set);
extern int vaWidgetSetAlignmentFlags_Metropolis(int id, int x, int y);
extern int vaWidgetSetTexture_Metropolis(int id, int texture);
extern int vaWidgetSetDropShadowOffset_Metropolis(int id, float x, float y);
extern int vaWidgetSetTextFontMode_Metropolis(int id, int mode);
extern int vaWidgetSetText_Metropolis(int id, const char *text);
extern int vaAddFrameToContainer_Metropolis(int parent, int child);
extern void vaSetLayerInActiveGroup_Metropolis(int layer, int id);
extern void uiSetMenuHandleState_Metropolis(int handle, int state);

void uiEnterPlayerScoreStatusHud_Metropolis(int handle)
{
    int id;

    D_001D8218[uiGetActiveGroupIndex_Metropolis()] = 1;
    uiMenuLifecycleNoop_Metropolis(1);
    uiEnsureFrameWidget30_Metropolis(0x30000);
    uiEnsureFrameWidget30_Metropolis(0x3000c);
    uiEnsureFrameWidget48_Metropolis(0x30001);
    uiEnsureFrameWidget48_Metropolis(0x30002);
    uiEnsureFrameWidget48_Metropolis(0x30003);
    uiEnsureFrameWidget48_Metropolis(0x3000d);
    uiEnsureFrameWidget48_Metropolis(0x3000e);
    uiEnsureFrameWidget54_Metropolis(0x30004);
    uiEnsureFrameWidget54_Metropolis(0x30005);
    uiEnsureFrameWidget54_Metropolis(0x30006);
    uiEnsureFrameWidget54_Metropolis(0x30007);
    uiEnsureFrameWidget54_Metropolis(0x30008);
    uiEnsureFrameWidget54_Metropolis(0x30009);
    uiEnsureFrameWidget54_Metropolis(0x3000a);
    uiEnsureFrameWidget54_Metropolis(0x3000b);
    uiEnsureFrameWidget54_Metropolis(0x3000f);
    uiEnsureFrameWidget54_Metropolis(0x30010);
    uiEnsureFrameWidget54_Metropolis(0x30011);
    uiEnsureFrameWidget54_Metropolis(0x30012);
    uiEnsureFrameWidget54_Metropolis(0x30013);
    uiEnsureTextWidget64_Metropolis(0x30014);
    uiEnsureTextWidget64_Metropolis(0x30015);
    uiEnsureTextWidget64_Metropolis(0x30016);
    uiEnsureTextWidget64_Metropolis(0x30017);

    vaWidgetSetFrameTexture_Metropolis(0x30001, levelGetTextureProviderBase_Metropolis(), 47);
    vaWidgetSetFrameTexture_Metropolis(0x30002, levelGetTextureProviderBase_Metropolis(), 48);
    vaWidgetSetFrameTexture_Metropolis(0x30003, levelGetTextureProviderBase_Metropolis(), 49);
    vaWidgetSetFrameTexture_Metropolis(0x3000d, levelGetTextureProviderBase_Metropolis(), 36);
    vaWidgetSetFrameTexture_Metropolis(0x3000e, levelGetTextureProviderBase_Metropolis(), 35);

    if (*D_002412A0 > 2) {
        vaWidgetSetPosition_Metropolis(0x30001, 0.865f, 0.93f);
        vaWidgetSetPosition_Metropolis(0x30002, 0.865f, 0.93f);
        vaWidgetSetPosition_Metropolis(0x30003, 0.865f, 0.93f);
    } else {
        vaWidgetSetPosition_Metropolis(0x30001, 0.865f, 0.83f);
        vaWidgetSetPosition_Metropolis(0x30002, 0.865f, 0.83f);
        vaWidgetSetPosition_Metropolis(0x30003, 0.865f, 0.83f);
    }

    vaWidgetSetColor_Metropolis(0x30001, 0x332299de);
    vaWidgetSetColor_Metropolis(0x30002, 0x331465b7);
    vaWidgetSetColor_Metropolis(0x30003, 0x331465b7);
    vaWidgetSetScale_Metropolis(0x30001, 1.75f, 1.75f);
    vaWidgetSetScale_Metropolis(0x30002, 1.75f, 1.75f);
    vaWidgetSetScale_Metropolis(0x30003, 1.75f, 1.75f);

    for (id = 0x30004; id <= 0x3000B; id++) {
        vaWidgetSetScale_Metropolis(id, 0.03f, D_001D81F8 * 0.03f);
        vaWidgetSetFrameContainerFlags_Metropolis(id, 1, 0);
        vaWidgetSetAlignmentFlags_Metropolis(id, 3, 3);
        vaWidgetSetTexture_Metropolis(id, 0xED35);
    }

    vaWidgetSetPosition_Metropolis(0x3000f, 0.925f, 0.095f);
    vaWidgetSetPosition_Metropolis(0x3000d, 0.5f, 0.5f);
    vaWidgetSetPosition_Metropolis(0x3000e, 0.5f, 0.5f);
    vaWidgetSetPosition_Metropolis(0x30011, 0.375f, -0.405f);
    vaWidgetSetPosition_Metropolis(0x30010, 0.375f, -0.43f);
    vaWidgetSetPosition_Metropolis(0x30012, 0.83f, 0.08f);
    vaWidgetSetPosition_Metropolis(0x30013, 0.74f, 0.08f);
    vaWidgetSetPosition_Metropolis(0x30014, 0.825f, 0.062f);
    vaWidgetSetPosition_Metropolis(0x30015, 0.74f, 0.062f);
    vaWidgetSetPosition_Metropolis(0x30016, 0.77f, 0.12f);
    vaWidgetSetPosition_Metropolis(0x30017, 0.78f, 0.06f);

    vaWidgetSetFrameContainerFlags_Metropolis(0x3000d, 1, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x3000e, 1, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x3000f, 1, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x30011, 1, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x30010, 1, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x30014, 1, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x30015, 1, 1);

    vaWidgetSetScale_Metropolis(0x3000d, 1.0f, 1.0f);
    vaWidgetSetScale_Metropolis(0x3000e, 1.0f, 1.0f);
    vaWidgetSetScale_Metropolis(0x3000f, 0.06f, 0.06f);
    vaWidgetSetScale_Metropolis(0x30012, 0.073f, 0.055f);
    vaWidgetSetScale_Metropolis(0x30013, 0.073f, 0.055f);
    vaWidgetSetScale_Metropolis(0x30014, 0.7f, 0.75f);
    vaWidgetSetScale_Metropolis(0x30015, 0.7f, 0.75f);
    vaWidgetSetScale_Metropolis(0x30016, 0.55f, 0.7f);
    vaWidgetSetScale_Metropolis(0x30017, 0.6f, 0.7f);

    vaWidgetSetColor_Metropolis(0x3000d, 0x331465b7);
    vaWidgetSetColor_Metropolis(0x3000e, 0x332299de);
    vaWidgetSetColor_Metropolis(0x3000f, 0x706ec8ff);
    vaWidgetSetColor_Metropolis(0x30011, 0x600000ff);
    vaWidgetSetColor_Metropolis(0x30010, 0x60ff0000);
    vaWidgetSetColor_Metropolis(0x30012, 0x600000ff);
    vaWidgetSetColor_Metropolis(0x30013, 0x60ff0000);
    vaWidgetSetColor_Metropolis(0x30014, 0x8066ccff);
    vaWidgetSetColor_Metropolis(0x30015, 0x8066ccff);
    vaWidgetSetColor_Metropolis(0x30016, 0x8066ccff);
    vaWidgetSetColor_Metropolis(0x30017, 0x8066ccff);

    vaWidgetSetDropShadowOffset_Metropolis(0x30014, 0.003f, 0.003f);
    vaWidgetSetTextFontMode_Metropolis(0x30014, 2);
    vaWidgetSetText_Metropolis(0x30014, D_00248C20);
    vaWidgetSetAlignmentFlags_Metropolis(0x30014, 3, 3);
    /* Retail repeats these settings on 0x30014 around the second text assignment. */
    vaWidgetSetDropShadowOffset_Metropolis(0x30014, 0.003f, 0.003f);
    vaWidgetSetTextFontMode_Metropolis(0x30014, 2);
    vaWidgetSetText_Metropolis(0x30015, D_00248C28);
    vaWidgetSetAlignmentFlags_Metropolis(0x30014, 3, 3);
    vaWidgetSetAlignmentFlags_Metropolis(0x30011, 2, 3);
    vaWidgetSetAlignmentFlags_Metropolis(0x30010, 2, 3);

    vaAddFrameToContainer_Metropolis(0x30000, 0x30002);
    vaAddFrameToContainer_Metropolis(0x30000, 0x30001);
    vaAddFrameToContainer_Metropolis(0x30000, 0x30003);
    vaAddFrameToContainer_Metropolis(0x30000, 0x30016);
    vaAddFrameToContainer_Metropolis(0x30000, 0x30017);
    vaAddFrameToContainer_Metropolis(0x30000, 0x3000c);
    vaAddFrameToContainer_Metropolis(0x3000c, 0x3000d);
    vaAddFrameToContainer_Metropolis(0x3000c, 0x3000e);
    vaAddFrameToContainer_Metropolis(0x3000c, 0x3000f);
    vaAddFrameToContainer_Metropolis(0x3000c, 0x30011);
    vaAddFrameToContainer_Metropolis(0x3000c, 0x30010);
    vaAddFrameToContainer_Metropolis(0x3000c, 0x30012);
    vaAddFrameToContainer_Metropolis(0x3000c, 0x30013);
    vaAddFrameToContainer_Metropolis(0x3000c, 0x30014);
    vaAddFrameToContainer_Metropolis(0x3000c, 0x30015);
    for (id = 0x30004; id <= 0x3000B; id++)
        vaAddFrameToContainer_Metropolis(0x30000, id);
    vaSetLayerInActiveGroup_Metropolis(21, 0x30000);
    uiSetMenuHandleState_Metropolis(handle, 1);
    uiMenuLifecycleNoop_Metropolis(0);
}
