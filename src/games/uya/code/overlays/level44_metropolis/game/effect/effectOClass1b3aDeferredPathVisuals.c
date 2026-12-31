// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DC230 D_001DC234 D_001DC238

extern int D_001DC230, D_001DC234, D_001DC238;
extern char D_00397040[];
extern void effectOClass1b3aFillPathVisualTable_Metropolis(void *, float, float, float, int, int, int, int, int);

void effectOClass1b3aDeferredPathVisuals_Metropolis(void)
{
    effectOClass1b3aFillPathVisualTable_Metropolis(D_00397040, 0.07f, 0.15f, 0.2f, 50, 50, 10, D_001DC230, D_001DC234);
    effectOClass1b3aFillPathVisualTable_Metropolis(D_00397040 + 160, 0.03f, 0.09f, 0.2f, 15, 15, 10, D_001DC230, D_001DC238);
    effectOClass1b3aFillPathVisualTable_Metropolis(D_00397040 + 320, 0.03f, 0.09f, 0.2f, 15, 15, 10, D_001DC230, D_001DC238);
    effectOClass1b3aFillPathVisualTable_Metropolis(D_00397040 + 480, 0.03f, 0.09f, 0.2f, 15, 15, 10, D_001DC230, D_001DC238);
}
