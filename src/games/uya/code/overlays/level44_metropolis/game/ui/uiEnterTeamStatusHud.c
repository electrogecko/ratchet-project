// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D7EDC D_001D7EE0 D_001D7EE4

extern unsigned char D_001D7EDC;
extern float D_001D7EE0;
extern int D_001D7EE4;
extern const char D_00248938[8], D_00248940[8];
extern signed char *D_002417C0;
extern void uiMenuLifecycleNoop_Metropolis(int active);
extern int uiEnsureFrameWidget30_Metropolis(int id);
extern int uiEnsureFrameWidget48_Metropolis(int id);
extern int uiEnsureFrameWidget54_Metropolis(int id);
extern int uiEnsureTextWidget64_Metropolis(int id);
extern void *levelGetTextureProviderBase_Metropolis(void);
extern int vaWidgetSetFrameTexture_Metropolis(int id, void *source, int index);
extern int vaWidgetSetFrameTextureHandle_Metropolis(int id, float value);
extern int vaWidgetSetPosition_Metropolis(int id, float x, float y);
extern int vaWidgetSetScale_Metropolis(int id, float x, float y);
extern int vaWidgetSetColor_Metropolis(int id, int color);
extern int vaWidgetSetFrameContainerFlags_Metropolis(int id, int flags, int set);
extern int vaWidgetSetAlignmentFlags_Metropolis(int id, int x, int y);
extern int vaWidgetSetTexture_Metropolis(int id, int texture);
extern void uiUpdateTeamStatusPips_Metropolis(void);
extern int vaWidgetSetDropShadowOffset_Metropolis(int id, float x, float y);
extern int vaWidgetSetTextFontMode_Metropolis(int id, int mode);
extern int vaWidgetSetText_Metropolis(int id, const char *text);
extern int vaAddFrameToContainer_Metropolis(int parent, int child);
extern void vaSetLayerInActiveGroup_Metropolis(int layer, int id);
extern void uiSetMenuHandleState_Metropolis(int handle, int state);

void uiEnterTeamStatusHud_Metropolis(int handle)
{
    int i;
    float offset = -0.159f;

    D_001D7EDC = 1;
    uiMenuLifecycleNoop_Metropolis(1);
    uiEnsureFrameWidget30_Metropolis(0x70000);
    uiEnsureFrameWidget30_Metropolis(0x70001);
    uiEnsureFrameWidget30_Metropolis(0x70012);
    uiEnsureFrameWidget30_Metropolis(0x7001a);
    uiEnsureFrameWidget48_Metropolis(0x70002);
    uiEnsureFrameWidget48_Metropolis(0x70003);
    uiEnsureFrameWidget54_Metropolis(0x70007);
    uiEnsureFrameWidget54_Metropolis(0x70006);
    uiEnsureFrameWidget54_Metropolis(0x70005);
    uiEnsureFrameWidget54_Metropolis(0x70004);
    uiEnsureFrameWidget54_Metropolis(0x70008);
    uiEnsureFrameWidget54_Metropolis(0x70009);
    uiEnsureFrameWidget54_Metropolis(0x7000a);
    uiEnsureFrameWidget54_Metropolis(0x7000b);
    uiEnsureFrameWidget54_Metropolis(0x7000c);
    uiEnsureFrameWidget54_Metropolis(0x7000d);
    uiEnsureFrameWidget54_Metropolis(0x7000e);
    uiEnsureFrameWidget54_Metropolis(0x7000f);
    uiEnsureFrameWidget54_Metropolis(0x70010);
    uiEnsureFrameWidget54_Metropolis(0x70011);
    uiEnsureFrameWidget54_Metropolis(0x7001b);
    uiEnsureFrameWidget54_Metropolis(0x7001c);
    uiEnsureFrameWidget54_Metropolis(0x7001d);
    uiEnsureFrameWidget54_Metropolis(0x7001e);
    uiEnsureFrameWidget54_Metropolis(0x7001f);
    uiEnsureFrameWidget54_Metropolis(0x70020);
    uiEnsureFrameWidget54_Metropolis(0x70021);
    uiEnsureFrameWidget54_Metropolis(0x70022);
    uiEnsureFrameWidget48_Metropolis(0x70013);
    uiEnsureFrameWidget48_Metropolis(0x70014);
    uiEnsureFrameWidget54_Metropolis(0x70016);
    uiEnsureFrameWidget54_Metropolis(0x70017);
    uiEnsureFrameWidget54_Metropolis(0x70015);
    uiEnsureTextWidget64_Metropolis(0x70018);
    uiEnsureTextWidget64_Metropolis(0x70019);

    vaWidgetSetFrameTexture_Metropolis(0x70003, levelGetTextureProviderBase_Metropolis(), 96);
    vaWidgetSetFrameTexture_Metropolis(0x70002, levelGetTextureProviderBase_Metropolis(), 97);
    vaWidgetSetFrameTexture_Metropolis(0x70013, levelGetTextureProviderBase_Metropolis(), 0x90);
    vaWidgetSetFrameTexture_Metropolis(0x70014, levelGetTextureProviderBase_Metropolis(), 0x91);

    vaWidgetSetFrameTextureHandle_Metropolis(0x70002, D_001D7EE0);
    vaWidgetSetFrameTextureHandle_Metropolis(0x70003, D_001D7EE0);
    vaWidgetSetFrameTextureHandle_Metropolis(0x70013, 0.4f);
    vaWidgetSetFrameTextureHandle_Metropolis(0x70014, 0.4f);
    vaWidgetSetPosition_Metropolis(0x70002, 0.92f, 0.25f);
    vaWidgetSetPosition_Metropolis(0x70003, 0.92f, 0.25f);
    vaWidgetSetPosition_Metropolis(0x70008, 0.934f, 0.315f);
    vaWidgetSetPosition_Metropolis(0x70005, 0.95f, 0.256f);
    vaWidgetSetPosition_Metropolis(0x70004, 0.92300004f, 0.256f);
    vaWidgetSetPosition_Metropolis(0x7000a, 0.935f, 0.36f);
    vaWidgetSetPosition_Metropolis(0x70009, 0.935f, 0.36f);
    vaWidgetSetPosition_Metropolis(0x70007, 0.95f, 0.256f);
    vaWidgetSetPosition_Metropolis(0x70006, 0.92f, 0.256f);
    vaWidgetSetScale_Metropolis(0x70002, 1.0f, 1.0f);
    vaWidgetSetScale_Metropolis(0x70003, 1.0f, 1.0f);
    vaWidgetSetScale_Metropolis(0x70008, 0.044f, 0.044f);
    vaWidgetSetScale_Metropolis(0x70005, 0.016f, 0.184f);
    vaWidgetSetScale_Metropolis(0x70004, 0.016f, 0.184f);
    vaWidgetSetScale_Metropolis(0x70007, 0.022f, 0.184f);
    vaWidgetSetScale_Metropolis(0x70006, 0.022f, 0.184f);
    vaWidgetSetScale_Metropolis(0x7000a, 0.048f, 0.086f);
    vaWidgetSetScale_Metropolis(0x70009, 0.048f, 0.086f);

    vaWidgetSetColor_Metropolis(0x70002, 0x331465b7);
    vaWidgetSetColor_Metropolis(0x70003, 0x332299de);
    vaWidgetSetColor_Metropolis(0x70008, 0x706ec8ff);
    vaWidgetSetColor_Metropolis(0x70007, 0x63141527);
    vaWidgetSetColor_Metropolis(0x70006, 0x63141527);
    vaWidgetSetColor_Metropolis(0x70005, 0x400000ff);
    vaWidgetSetColor_Metropolis(0x70004, 0x40ff0000);
    vaWidgetSetColor_Metropolis(0x7000a, 0x40ff0000);
    vaWidgetSetColor_Metropolis(0x70009, 0x63141527);

    for (i = 0; i < 7; i++) {
        int pip = 0x7000B + i;
        vaWidgetSetFrameContainerFlags_Metropolis(pip, 1, 1);
        vaWidgetSetPosition_Metropolis(pip, 0.887f, offset + 0.25f);
        vaWidgetSetScale_Metropolis(pip, 0.02f, 0.03f);
        vaWidgetSetColor_Metropolis(pip, D_001D7EE4);
        offset += 0.041f;
    }

    vaWidgetSetAlignmentFlags_Metropolis(0x70007, 3, 2);
    vaWidgetSetAlignmentFlags_Metropolis(0x70006, 3, 2);
    vaWidgetSetAlignmentFlags_Metropolis(0x70005, 3, 2);
    vaWidgetSetAlignmentFlags_Metropolis(0x70004, 3, 2);
    vaWidgetSetAlignmentFlags_Metropolis(0x7000a, 3, 2);
    vaWidgetSetAlignmentFlags_Metropolis(0x70009, 3, 2);
    vaWidgetSetAlignmentFlags_Metropolis(0x70016, 3, 2);
    vaWidgetSetAlignmentFlags_Metropolis(0x70017, 3, 2);
    vaWidgetSetTexture_Metropolis(0x70008, 0xed33);
    vaWidgetSetPosition_Metropolis(0x70013, 0.93f, 0.2f);
    vaWidgetSetPosition_Metropolis(0x70014, 0.93f, 0.2f);
    vaWidgetSetPosition_Metropolis(0x70015, 0.933f, 0.265f);
    vaWidgetSetPosition_Metropolis(0x70016, 0.93f, 0.13f);
    vaWidgetSetPosition_Metropolis(0x70017, 0.932f, 0.21000001f);
    vaWidgetSetScale_Metropolis(0x70013, 1.0f, 1.0f);
    vaWidgetSetScale_Metropolis(0x70014, 1.0f, 1.0f);
    vaWidgetSetScale_Metropolis(0x70015, 0.044f, 0.044f);
    vaWidgetSetScale_Metropolis(0x70016, 0.05f, 0.075f);
    vaWidgetSetScale_Metropolis(0x70017, 0.05f, 0.075f);

    vaWidgetSetColor_Metropolis(0x70013, 0x332299de);
    vaWidgetSetColor_Metropolis(0x70014, 0x331465b7);
    vaWidgetSetColor_Metropolis(0x70015, 0x706ec8ff);
    vaWidgetSetColor_Metropolis(0x70016, 0x400000ff);
    vaWidgetSetColor_Metropolis(0x70017, 0x40ff0000);

    uiUpdateTeamStatusPips_Metropolis();
    vaWidgetSetPosition_Metropolis(0x70018, 0.90500003f, 0.078f);
    vaWidgetSetDropShadowOffset_Metropolis(0x70018, 0.003f, 0.003f);
    vaWidgetSetTextFontMode_Metropolis(0x70018, 2);
    vaWidgetSetScale_Metropolis(0x70018, 0.95f, 1.0f);

    vaWidgetSetColor_Metropolis(0x70018, 0x8066ccff);
    vaWidgetSetText_Metropolis(0x70018, D_00248938);
    vaWidgetSetAlignmentFlags_Metropolis(0x70018, 1, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x70018, 64, 1);
    vaWidgetSetPosition_Metropolis(0x70019, 0.90500003f, 0.165f);
    vaWidgetSetDropShadowOffset_Metropolis(0x70019, 0.003f, 0.003f);
    vaWidgetSetTextFontMode_Metropolis(0x70019, 2);
    vaWidgetSetScale_Metropolis(0x70019, 0.95f, 1.0f);

    vaWidgetSetColor_Metropolis(0x70019, 0x8066ccff);
    vaWidgetSetText_Metropolis(0x70019, D_00248940);
    vaWidgetSetAlignmentFlags_Metropolis(0x70019, 1, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x70019, 64, 1);
    vaWidgetSetTexture_Metropolis(0x70015, 0xed5b);

    vaAddFrameToContainer_Metropolis(0x70000, 0x70001);
    vaAddFrameToContainer_Metropolis(0x70001, 0x70002);
    vaAddFrameToContainer_Metropolis(0x70001, 0x70003);
    vaAddFrameToContainer_Metropolis(0x70001, 0x70009);
    vaAddFrameToContainer_Metropolis(0x70001, 0x7000a);
    vaAddFrameToContainer_Metropolis(0x70001, 0x70008);
    vaAddFrameToContainer_Metropolis(0x70001, 0x70007);
    vaAddFrameToContainer_Metropolis(0x70001, 0x70006);
    vaAddFrameToContainer_Metropolis(0x70001, 0x70005);
    vaAddFrameToContainer_Metropolis(0x70001, 0x70004);
    vaAddFrameToContainer_Metropolis(0x70001, 0x7000b);
    vaAddFrameToContainer_Metropolis(0x70001, 0x7000c);
    vaAddFrameToContainer_Metropolis(0x70001, 0x7000d);
    vaAddFrameToContainer_Metropolis(0x70001, 0x7000e);
    vaAddFrameToContainer_Metropolis(0x70001, 0x7000f);
    vaAddFrameToContainer_Metropolis(0x70001, 0x70010);
    vaAddFrameToContainer_Metropolis(0x70001, 0x70011);
    vaAddFrameToContainer_Metropolis(0x70000, 0x70012);
    vaAddFrameToContainer_Metropolis(0x70012, 0x70014);
    vaAddFrameToContainer_Metropolis(0x70012, 0x70016);
    vaAddFrameToContainer_Metropolis(0x70012, 0x70017);
    vaAddFrameToContainer_Metropolis(0x70012, 0x70015);
    vaAddFrameToContainer_Metropolis(0x70012, 0x70013);
    vaAddFrameToContainer_Metropolis(0x70012, 0x70018);
    vaAddFrameToContainer_Metropolis(0x70012, 0x70019);
    vaAddFrameToContainer_Metropolis(0x70000, 0x7001a);
    vaAddFrameToContainer_Metropolis(0x7001a, 0x70022);
    vaAddFrameToContainer_Metropolis(0x7001a, 0x7001b);
    vaAddFrameToContainer_Metropolis(0x7001a, 0x7001c);
    vaAddFrameToContainer_Metropolis(0x7001a, 0x7001d);
    vaAddFrameToContainer_Metropolis(0x7001a, 0x7001e);
    vaAddFrameToContainer_Metropolis(0x7001a, 0x7001f);
    vaAddFrameToContainer_Metropolis(0x7001a, 0x70020);
    vaAddFrameToContainer_Metropolis(0x7001a, 0x70021);
    vaSetLayerInActiveGroup_Metropolis(25, 0x70000);

    if (D_002417C0 && D_002417C0[406])
        vaWidgetSetFrameContainerFlags_Metropolis(0x7000A, 1, 1);
    else
        vaWidgetSetFrameContainerFlags_Metropolis(0x7000A, 1, 0);
    uiSetMenuHandleState_Metropolis(handle, 1);
    uiMenuLifecycleNoop_Metropolis(0);
}
