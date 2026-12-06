/* shelf-compile-profile: shared */

void uiFrameWidgetSetFadeTicks_Metropolis(unsigned char *widget, int ticks)
{
    widget[76] = ticks;
    if ((ticks & 0xff) == 0)
    {
        widget[76] = 1;
    }
}
