// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_match_setup.h"

extern int vaFastDecTimeInt_Metropolis(int *timer);
extern void levelSetLoadingFadeScalar_Metropolis(float amount);

int levelLoadTickMatchSetupFadeState_Metropolis(int advance)
{
    int done = 0;
    switch (D_0034F680.phase) {
    case 0:
        if (vaFastDecTimeInt_Metropolis(&D_0034F680.timer)) {
            D_0034F680.phase = 1;
            D_0034F680.timer = 30;
        }
        levelSetLoadingFadeScalar_Metropolis(1.0f);
        break;
    case 1:
        if (vaFastDecTimeInt_Metropolis(&D_0034F680.timer)) {
            D_0034F680.phase = 2;
            D_0034F680.timer = 300;
        }
        /* The transition frame uses the new 300-tick timer. */
        levelSetLoadingFadeScalar_Metropolis(D_0034F680.timer / 30.0f);
        break;
    case 2:
        if (vaFastDecTimeInt_Metropolis(&D_0034F680.timer)) {
            D_0034F680.phase = 3;
            D_0034F680.timer = 30;
        }
        levelSetLoadingFadeScalar_Metropolis(0.0f);
        break;
    case 3:
        if (advance && vaFastDecTimeInt_Metropolis(&D_0034F680.timer))
            done = 1;
        levelSetLoadingFadeScalar_Metropolis(1.0f - D_0034F680.timer / 30.0f);
        break;
    }
    return done;
}
