// shelf-compile-profile: g8_quadframe_eeas_loop6_g0

extern void fontInitTextWindow_Metropolis(
    void *window, int top, int bottom, int left, int right,
    int cursorX, int cursorY, int lineHeight, int flags);

void fontSetWindow_Metropolis(
    void *window, int top, int bottom, int left, int right,
    int cursorX, int cursorY, int lineHeight, int flags)
{
    fontInitTextWindow_Metropolis(window, top, bottom, left, right,
                                  cursorX, cursorY, lineHeight, flags);
}
