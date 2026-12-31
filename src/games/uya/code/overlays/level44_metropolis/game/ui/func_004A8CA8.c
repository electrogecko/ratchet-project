// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D8364 D_001D837C D_001D8378 D_001D8384 D_001D8370 D_001D8380 D_001D8388

extern int D_001D8364;
extern float D_001D837C, D_001D8378, D_001D8384, D_001D8370, D_001D8380, D_001D8388;
extern char D_003B7A58[];
extern void uiEnterPlayerPauseVisualNoop_Metropolis(void);
extern void uiBuildWidgetSpecListAlt_Metropolis(void *);
extern void uiMeasurePreloadedImageMenuMessage_Metropolis(int, float *, float *);
extern char *vaUiMsgStringFunc_Metropolis(int);
extern void uiBuildPauseMenuChrome_Metropolis(int, int, int, int, int, int, int, int, int, char *, int, int, int, int, float);
extern void vaWidgetSetScale_Metropolis(int, float, float);
extern void vaSetLayerInActiveGroup_Metropolis(int, int);
extern void uiEnterPlayerPauseVisualMenu_Metropolis(void);
extern void vaCreateWidgetFrameContainer_Metropolis(int);
extern void vaCreateWidget3c_Metropolis(int, float, float, float, float, int, float, float);
extern void vaCreateWidgetRectangle_Metropolis(int, float, float, float, float, int, int);
extern void vaWidgetSetAlignmentFlags_Metropolis(int, int, int);
extern void vaWidgetSetColor_Metropolis(int, int);
extern void vaAddSixFramesToContainer_Metropolis(int, int, int, int, int, int, int);
extern void vaAddTwoFramesToContainer_Metropolis(int, int, int);
extern void uiUpdatePauseVisualSliders_Metropolis(void);

static inline float sliderLeft(void)
{
    return D_001D837C + D_001D8384;
}

static inline float secondRowY(void)
{
    return D_001D8370 + D_001D8378 * 2.f;
}

static inline float firstRowY(void)
{
    float gap = D_001D8378;

    return D_001D8370 + gap;
}

/* Build the two visual sliders in the player pause menu. */
void func_004A8CA8(void)
{
    float scale = 1.f;
    float value = 0.f;

    D_001D8364 = -1;
    uiEnterPlayerPauseVisualNoop_Metropolis();
    uiBuildWidgetSpecListAlt_Metropolis(D_003B7A58);
    uiMeasurePreloadedImageMenuMessage_Metropolis(3261, &scale, &value);
    uiBuildPauseMenuChrome_Metropolis(16, 0xd000b, 0xd0000, 0xd0001, 0xd0002, 0xd0003, 0xd0004, 0xd0005,
       0xd0008, vaUiMsgStringFunc_Metropolis(3261), 0xd0006, 255, 0xd0007, 3285, value);
    vaWidgetSetScale_Metropolis(0xd0005, scale, scale);
    vaSetLayerInActiveGroup_Metropolis(17, 0x1e0000);
    uiEnterPlayerPauseVisualMenu_Metropolis();
    vaCreateWidgetFrameContainer_Metropolis(0x1e0006);

    vaCreateWidget3c_Metropolis(0x1e0009, sliderLeft(), firstRowY(),
                               .01953f, .040868f, 0x706ec8ff, .004f, .005f);
    vaCreateWidget3c_Metropolis(0x1e0008, (sliderLeft() + D_001D8380) * .5f, firstRowY(),
                               D_001D8380 - sliderLeft(), D_001D8388, 0x332299de, .004f, .005f);
    vaCreateWidgetRectangle_Metropolis(0x1e0007, sliderLeft() + .004f, firstRowY(),
                               D_001D8380 - sliderLeft() - .008f, D_001D8388 - .01f, 0x332299de, 0);
    vaWidgetSetAlignmentFlags_Metropolis(0x1e0007, 1, 3);

    vaCreateWidget3c_Metropolis(0x1e000c, sliderLeft(), secondRowY(),
                               .01953f, .040868f, 0x706ec8ff, .004f, .005f);
    vaCreateWidget3c_Metropolis(0x1e000b, (sliderLeft() + D_001D8380) * .5f, secondRowY(),
                               D_001D8380 - sliderLeft(), D_001D8388, 0x332299de, .004f, .005f);
    vaCreateWidgetRectangle_Metropolis(0x1e000a, sliderLeft() + .004f, secondRowY(),
                               D_001D8380 - sliderLeft() - .008f, D_001D8388 - .01f, 0x332299de, 0);

    vaWidgetSetColor_Metropolis(0x1e0008, 0x331465b7);
    vaWidgetSetColor_Metropolis(0x1e0007, 0x60000000);
    vaWidgetSetColor_Metropolis(0x1e000b, 0x331465b7);
    vaWidgetSetColor_Metropolis(0x1e000a, 0x60000000);
    vaWidgetSetAlignmentFlags_Metropolis(0x1e000a, 1, 3);

    vaAddSixFramesToContainer_Metropolis(0x1e0006,
                                         0x1e0007, 0x1e0008, 0x1e000a, 0x1e0009, 0x1e000b, 0x1e000c);
    vaAddTwoFramesToContainer_Metropolis(0x1e0000, 0x1e0006, 0x1e000d);
    uiUpdatePauseVisualSliders_Metropolis();
}
