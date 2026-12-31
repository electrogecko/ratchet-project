// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

extern int uiEnsureTextWidget64_Metropolis(int);
extern int vaWidgetSetText_Metropolis(int, const char *);
extern int vaWidgetSetColor_Metropolis(int, int);
extern int vaWidgetSetScale_Metropolis(int, float, float);
extern int vaWidgetSetPosition_Metropolis(int, float, float);

int vaCreateWidgetText_Metropolis(int id, const char *text, int color, float x, float y,
    float sx, float sy)
{
    int created = uiEnsureTextWidget64_Metropolis(id);
    int ok = vaWidgetSetText_Metropolis(id, text) != 0;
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
    return ok;
}
