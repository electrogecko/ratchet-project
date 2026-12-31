// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

extern int *D_002412A0;
extern void guiBehaviorSetVisibleFloat_Metropolis(void *obj, int visible);
extern void guiTweenTrackSetDirection_Metropolis(void *track, int direction);
extern void guiTweenTrackStartEnabled_Metropolis(void *track);
extern void guiBehaviorSetPositionVector_Metropolis(void *obj, float x, float y, float z, float w);
extern void guiBehaviorSetScaleVector_Metropolis(void *obj, float x, float y, float z, float w);

void guiPlayerHudBundleResetLayout_Metropolis(unsigned char *hud, int value)
{
    *(int *)(hud + 2872) = value;
    if (!*(int *)(hud + 2876))
        return;
    *(int *)(hud + 2876) = 0;
    guiBehaviorSetVisibleFloat_Metropolis(hud + 1576, 0);
    guiTweenTrackSetDirection_Metropolis(hud + 2024, 1);
    guiTweenTrackSetDirection_Metropolis(hud + 2160, 1);
    guiTweenTrackSetDirection_Metropolis(hud + 2296, 1);
    guiTweenTrackSetDirection_Metropolis(hud + 2432, 1);
    guiTweenTrackSetDirection_Metropolis(hud + 2568, 1);
    guiTweenTrackSetDirection_Metropolis(hud + 2704, 1);

    guiTweenTrackStartEnabled_Metropolis(hud + 2024);
    guiTweenTrackStartEnabled_Metropolis(hud + 2160);
    guiTweenTrackStartEnabled_Metropolis(hud + 2296);
    guiTweenTrackStartEnabled_Metropolis(hud + 2432);
    guiTweenTrackStartEnabled_Metropolis(hud + 2568);
    guiTweenTrackStartEnabled_Metropolis(hud + 2704);

    if (*D_002412A0 > 2) {
        guiBehaviorSetPositionVector_Metropolis(hud + 1360, 89.0f, 245.0f, 0.0f, 0.0f);
        guiBehaviorSetPositionVector_Metropolis(hud + 1420, 89.0f, 245.0f, 0.0f, 0.0f);
        guiBehaviorSetPositionVector_Metropolis(hud + 1480, 24.0f, 161.0f, 0.0f, 0.0f);
        guiBehaviorSetPositionVector_Metropolis(hud + 1528, 23.0f, 161.0f, 0.0f, 0.0f);
        guiBehaviorSetScaleVector_Metropolis(hud + 1480, 20.0f, 20.0f, 0.0f, 0.0f);
        guiBehaviorSetScaleVector_Metropolis(hud + 1528, 20.0f, 20.0f, 0.0f, 0.0f);
    } else if (*D_002412A0 > 1) {
        guiBehaviorSetPositionVector_Metropolis(hud + 1360, 78.0f, 256.0f, 0.0f, 0.0f);
        guiBehaviorSetPositionVector_Metropolis(hud + 1420, 78.0f, 256.0f, 0.0f, 0.0f);
        guiBehaviorSetPositionVector_Metropolis(hud + 1480, 59.0f, 151.0f, 0.0f, 0.0f);
        guiBehaviorSetPositionVector_Metropolis(hud + 1528, 59.0f, 151.0f, 0.0f, 0.0f);
        guiBehaviorSetScaleVector_Metropolis(hud + 1480, 24.0f, 24.0f, 0.0f, 0.0f);
        guiBehaviorSetScaleVector_Metropolis(hud + 1528, 24.0f, 24.0f, 0.0f, 0.0f);
    } else {
        guiBehaviorSetPositionVector_Metropolis(hud + 1360, 52.0f, 281.0f, 0.0f, 0.0f);
        guiBehaviorSetPositionVector_Metropolis(hud + 1420, 52.0f, 281.0f, 0.0f, 0.0f);
        guiBehaviorSetPositionVector_Metropolis(hud + 1480, 24.0f, 278.0f, 0.0f, 0.0f);
        guiBehaviorSetPositionVector_Metropolis(hud + 1528, 23.0f, 277.0f, 0.0f, 0.0f);
        guiBehaviorSetScaleVector_Metropolis(hud + 1480, 32.0f, 32.0f, 0.0f, 0.0f);
        guiBehaviorSetScaleVector_Metropolis(hud + 1528, 32.0f, 32.0f, 0.0f, 0.0f);
    }
}
