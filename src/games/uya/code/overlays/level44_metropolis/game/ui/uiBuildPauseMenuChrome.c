// shelf-compile-profile: g64_quadframe_fpu2_ps2eeas_g64
// shelf-hoist-only: D_001D8520 D_001D8524 D_001D8528 D_001D852C D_001D8530 D_001D8534 D_001D84E0

extern int *D_002412A0;
extern float D_002412B0[4];
extern float D_001D8520, D_001D8524, D_001D8528, D_001D852C, D_001D8530, D_001D8534;
/* Four interleaved corner rectangles. Only the x column is GP-relative. */
extern float D_001D84E0[16], D_00243D74[15], D_00243D78[14], D_00243D7C[13];
extern void vaFontSet_Metropolis(int);
extern void uiMeasurePreloadedImageMenuString_Metropolis(char *, float *, float *);
extern int uiEnsureFrameWidget30_Metropolis(int);
extern int vaCreateWidget3d2d_Metropolis(int, int, int, float, float, float, float, float);
extern int vaCreateWidgetRectangle_Metropolis(int, float, float, float, float, int, int);
extern int vaCreateWidget3c_Metropolis(int, float, float, float, float, int, float, float);
extern int vaAddSixFramesToContainer_Metropolis(int, int, int, int, int, int, int);
extern int vaCreateWidgetText_Metropolis(int, char *, int, float, float, float, float);
extern int vaAddFrameToContainer_Metropolis(int, int);
extern int vaWidgetSetFrameContainerFlags_Metropolis(int, int, int);
extern char *vaUiMsgStringFunc_Metropolis(int);
extern int vaWidgetSetTexture_Metropolis(int, int);
extern int vaSetLayerInActiveGroup_Metropolis(int, int);

static inline int success(int result)
{
    register int status __asm__("$2") = result != 0;

    return status;
}

int uiBuildPauseMenuChrome_Metropolis(int layer, int container, int top,
                                     int bottom, int left, int right, int fill, int label,
                                     int border, char *volatile title, int prev, int prevMsg,
                                     int next, int nextMsg, float width)
{
    float scale;
    float ratio;
    int index;
    register int parent __asm__("$23") = container;
    int ok;
    int i;

    vaFontSet_Metropolis(0);
    scale = 1.f;
    uiMeasurePreloadedImageMenuString_Metropolis(title, &scale, &width);

    ok = uiEnsureFrameWidget30_Metropolis(parent) != 0;
    index = *D_002412A0 - 1;
    ratio = D_002412B0[0] / *(D_002412B0 + index);

    /* Attempt every widget even if an earlier allocation failed. */
    ok &= success(vaCreateWidget3d2d_Metropolis(
        left, 53, 0x331465b7, D_001D8520, D_001D8524, 1.f, ratio, width));
    ok &= success(vaCreateWidget3d2d_Metropolis(
        right, 54, 0x802299de, D_001D8520, D_001D8524, 1.f, ratio, width));
    ok &= success(vaCreateWidget3d2d_Metropolis(
        top, 51, 0x332299de, D_001D8520, D_001D8524, 1.f, ratio, width));
    ok &= success(vaCreateWidget3d2d_Metropolis(
        bottom, 52, 0x332299de, D_001D8520, D_001D8524, 1.f, ratio, width));
    ok &= success(vaCreateWidgetRectangle_Metropolis(
        fill, D_001D8520, D_001D8524, D_001D8528, D_001D852C, 0x331465b7, 0));
    ok &= success(vaCreateWidget3c_Metropolis(
        border, D_001D8520, D_001D8524, D_001D8528, D_001D852C, 0x332299de, D_001D8530, D_001D8534));
    ok &= success(vaAddSixFramesToContainer_Metropolis(
        parent, top, bottom, left, right, fill, border));
    ok &= success(vaCreateWidgetText_Metropolis(
        label, title, 0x8066ccff, .5f, .0745f, scale, scale));
    ok &= success(vaAddFrameToContainer_Metropolis(parent, label));
    ok &= success(vaWidgetSetFrameContainerFlags_Metropolis(label, 8256, 1));

    if (prev) {
        ok &= success(vaCreateWidgetText_Metropolis(
            prev, prevMsg ? vaUiMsgStringFunc_Metropolis(prevMsg) : 0,
            0x8066ccff, .1675f, .932f, .9f, .9f));
        ok &= success(vaWidgetSetFrameContainerFlags_Metropolis(prev, 8256, 1));
        ok &= success(vaAddFrameToContainer_Metropolis(parent, prev));
    }
    if (next) {
        ok &= success(vaCreateWidgetText_Metropolis(
            next, nextMsg ? vaUiMsgStringFunc_Metropolis(nextMsg) : 0,
            0x8066ccff, .8325f, .932f, .9f, .9f));
        ok &= success(vaWidgetSetFrameContainerFlags_Metropolis(next, 8256, 1));
        ok &= success(vaAddFrameToContainer_Metropolis(parent, next));
    }

    for (i = 0; i < 4; i++) {
        int id = 0x590000 + i;

        ok &= success(vaCreateWidgetRectangle_Metropolis(
            id, D_001D84E0[i * 4], D_00243D74[i * 4], D_00243D78[i * 4], D_00243D7C[i * 4],
            0x332299de, 0));
        ok &= success(vaWidgetSetTexture_Metropolis(id, 0xed5a));
        ok &= success(vaAddFrameToContainer_Metropolis(parent, id));
    }

    ok &= success(vaSetLayerInActiveGroup_Metropolis(layer, parent));
    return ok;
}
