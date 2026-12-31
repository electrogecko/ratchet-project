// shelf-compile-profile: g8_opt_stack_fpu2_ps2eeas_g8
// shelf-hoist-only: D_001D7468 D_001D746C

extern unsigned char D_001D746C;
extern int D_001D7468;
extern void vaDrawScreenOverlay_Metropolis(int r, int g, int b, int alpha);

void renderTickModeOverlayFadePulse_Metropolis(void)
{
    int alpha;

    if (D_001D746C) {
        D_001D746C = 0;
        if (++D_001D7468 > 10)
            D_001D7468 = 10;
    } else if (--D_001D7468 < 0) {
        D_001D7468 = 0;
    }
    alpha = (int)((float)D_001D7468 / 10.0f * 48.0f);
    if (alpha)
        vaDrawScreenOverlay_Metropolis(0, 0, 0, alpha);
}
