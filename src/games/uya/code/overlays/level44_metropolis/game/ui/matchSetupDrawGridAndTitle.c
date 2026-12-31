// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DAFC4 D_001DAFC8 D_001DAFCC D_001DAFD0 D_001DAFD4 D_001DAFD8 D_001DAFDC D_001DAFE0 D_001DAFE4 D_001DAFE8 D_001DAFEC

extern int D_00240480, D_00240484;
extern float D_001DAFC4, D_001DAFC8, D_001DAFCC, D_001DAFD0;
extern float D_001DAFD4, D_001DAFD8, D_001DAFDC, D_001DAFE0;
extern float D_001DAFE4, D_001DAFE8, D_001DAFEC;
extern char D_0034F940[];
extern void renderDrawSolidRect_Metropolis(int top, int bottom, int left, int right, long color);
extern void fontPrintCenteredScaled_Metropolis(int x, int y, long color, const char *text, int length, float scale);

void matchSetupDrawGridAndTitle_Metropolis(int count)
{
    int y;
    register int x __asm__("$16");
    int width;
    int i;

    for (i = 0; i < count; i++) {
        x = (int)(D_001DAFCC * D_00240480);
        width = (int)(D_001DAFD0 * D_00240480);
        y = (int)((D_001DAFC4 + i * D_001DAFC8) * D_00240484);
        renderDrawSolidRect_Metropolis(y, y + 2, x, x + width, 0x332299DE);
    }

    x = (int)(D_001DAFD4 * D_00240480);
    renderDrawSolidRect_Metropolis((int)(D_001DAFD8 * D_00240484), (int)(D_001DAFDC * D_00240484), x, x + 2, 0x80808080);
    x = (int)(D_001DAFE0 * D_00240480);
    /* The short rules use a right edge instead of a width. */
    width = (int)(D_001DAFE4 * D_00240480);
    for (i = 0; i < 4; i++) {
        y = (int)((D_001DAFD8 + D_001DAFE8 * i) * D_00240484);
        renderDrawSolidRect_Metropolis(y, y + 2, x, width, 0x80808080);
    }

    fontPrintCenteredScaled_Metropolis((int)(D_001DAFD4 * D_00240480), (int)(D_001DAFEC * D_00240484),
       0x8066CCFF, D_0034F940, -1, 0.9f);
}
