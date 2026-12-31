// shelf-compile-profile: g8_opt_stack_noexpensive_ps2eeas_g8
// shelf-hoist-only: D_001D84D0 D_001D84D4 D_001D84D8

extern float D_001D84D0; /* pulse level */
extern float D_001D84D4; /* direction */
extern int D_001D84D8;
extern int D_00248048;

void uiAdvancePausePulse_Metropolis(void)
{
    if (D_001D84D8 != D_00248048) {
        register float step __asm__("$f0") = D_001D84D4;
        register float direction __asm__("$f4") = step;

        D_001D84D0 += step * 0.05f;
        if (D_001D84D0 > 1.0f || D_001D84D0 < 0.0f)
            direction = -direction;
        D_001D84D4 = direction;
        D_001D84D0 = D_001D84D0 > 1.0f ? 1.0f : D_001D84D0;
        D_001D84D0 = D_001D84D0 < 0.0f ? 0.0f : D_001D84D0;
        D_001D84D8 = D_00248048;
    }
}
