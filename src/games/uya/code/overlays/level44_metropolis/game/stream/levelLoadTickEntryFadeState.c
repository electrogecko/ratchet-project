extern int levelSceneLoadHasAdvanced_Metropolis(void);
extern int vaFastDecTimeInt_Metropolis(int *);
extern void levelSetLoadingFadeScalar_Metropolis(float);
extern int D_0024040C, D_002496A8, D_002496AC;
extern float D_002496BC;
extern int D_0034F690[];

int levelLoadTickEntryFadeState_Metropolis(int next)
{
    /* Keep absolute stores out of branch delay slots for Ps2EeAs. */
    int result = 0;

    if (levelSceneLoadHasAdvanced_Metropolis()) {
        D_0024040C = 0;
        __asm__ volatile("" : : : "memory");
    }

    switch (D_002496A8) {
    case 0:
        if (vaFastDecTimeInt_Metropolis(&D_002496AC)) {
            D_002496A8 = 1;
            D_002496AC = 90;
            __asm__ volatile("" : : : "memory");
        } else {
            D_002496BC = D_002496AC / 90.0f;
            __asm__ volatile("" : : : "memory");
        }
        break;

    case 1:
        if (vaFastDecTimeInt_Metropolis(&D_002496AC)) {
            D_002496A8 = 2;
            D_002496AC = 30;
        }
        D_002496BC = 0.0f;
        __asm__ volatile("" : : : "memory");
        break;

    case 2:
        if (vaFastDecTimeInt_Metropolis(&D_002496AC))
            result = next;
        D_002496BC = 1.0f - D_0034F690[0] / 30.0f;
        break;
    }

    levelSetLoadingFadeScalar_Metropolis(0.0f);
    return result;
}
