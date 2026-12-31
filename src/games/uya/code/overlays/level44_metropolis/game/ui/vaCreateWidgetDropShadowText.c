// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

extern int vaCreateWidgetText_Metropolis(int, const char *, int, float, float, float, float);
extern int vaWidgetSetDropShadowOffset_Metropolis(int, float, float);
extern int vaWidgetSetFrameContainerFlags_Metropolis(int, int, int);

int vaCreateWidgetDropShadowText_Metropolis(int id, const char *text, int color, float x, float y,
    float sx, float sy, float dx, float dy)
{
    int created = vaCreateWidgetText_Metropolis(id, text, color, x, y, sx, sy);
    int ok = vaWidgetSetDropShadowOffset_Metropolis(id, dx, dy) != 0;
    int accepted;

    /* Invoke every setter, even after a failed step. */
    if (!created)
        ok = 0;
    accepted = vaWidgetSetFrameContainerFlags_Metropolis(id, 64, 1) != 0;
    ok = ok & accepted;
    return ok;
}
