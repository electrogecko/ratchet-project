// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

extern void renderDrawSolidRect_Metropolis(int, int, int, int, unsigned long);

void renderDrawMessageBoxBorder_Metropolis(int top, int bottom, int left, int right, int alpha, int rgb)
{
    int color = (alpha << 24) | rgb;

    renderDrawSolidRect_Metropolis(top, bottom, left, right, color);
    renderDrawSolidRect_Metropolis(top + 1, bottom - 1, left - 2, left, color);
    renderDrawSolidRect_Metropolis(top + 2, bottom - 2, left - 3, left - 2, color);
    renderDrawSolidRect_Metropolis(top + 4, bottom - 4, left - 4, left - 3, color);
    renderDrawSolidRect_Metropolis(top + 1, bottom - 1, right, right + 2, color);
    renderDrawSolidRect_Metropolis(top + 2, bottom - 2, right + 2, right + 3, color);
    renderDrawSolidRect_Metropolis(top + 4, bottom - 4, right + 3, right + 4, color);
}
