/* shelf-compile-profile: shared */

extern void mobySetColorRgb_Metropolis(void *, int, int, int);

void mobySetPackedColorRgb_Metropolis(void *moby, int rgb)
{
    int b = (rgb >> 16) & 0xff;
    int g = (rgb >> 8) & 0xff;
    int r = rgb & 0xff;

    mobySetColorRgb_Metropolis(moby, r, g, b);
}
