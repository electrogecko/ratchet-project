// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

extern int uiEnsureFrameWidget48_Metropolis(int);
extern void *levelGetTextureProviderBase_Metropolis(void);
extern int vaWidgetSetFrameTexture_Metropolis(int, void *, int);
extern int vaWidgetSetColor_Metropolis(int, int);
extern int vaWidgetSetScale_Metropolis(int, float, float);
extern int vaWidgetSetPosition_Metropolis(int, float, float);
extern int vaWidgetSetFrameTextureHandle_Metropolis(int, float);

int vaCreateWidget3d2d_Metropolis(int id, int texture, int color, float x, float y,
    float sx, float sy, float handle)
{
    int created = uiEnsureFrameWidget48_Metropolis(id);
    int ok = vaWidgetSetFrameTexture_Metropolis(id, levelGetTextureProviderBase_Metropolis(), texture) != 0;
    int accepted;

    /* Invoke every setter, even after a failed step. */
    if (!created)
        ok = 0;
    accepted = vaWidgetSetColor_Metropolis(id, color) != 0;
    ok = ok & accepted;
    accepted = vaWidgetSetScale_Metropolis(id, sx, sy) != 0;
    ok = ok & accepted;
    accepted = vaWidgetSetPosition_Metropolis(id, x, y) != 0;
    ok = ok & accepted;
    accepted = vaWidgetSetFrameTextureHandle_Metropolis(id, handle) != 0;
    ok = ok & accepted;
    return ok;
}
