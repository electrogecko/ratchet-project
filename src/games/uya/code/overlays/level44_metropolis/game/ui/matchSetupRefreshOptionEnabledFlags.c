// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_match_setup.h"

void matchSetupRefreshOptionEnabledFlags_Metropolis(void)
{
    switch (D_002417C0->mode) {
    case 0:
        D_0034F680.hidden[0] = 0;
        D_0034F680.hidden[1] = 0;
        D_0034F680.hidden[2] = 1;
        D_0034F680.hidden[3] = !D_0034F680.minutes;
        D_0034F680.hidden[4] = !!D_002417C0->last;
        D_0034F680.hidden[5] = !!D_002417C0->flags[4];
        D_0034F680.hidden[6] = !!D_002417C0->flags[11];
        D_0034F680.hidden[7] = !!D_002417C0->flags[16];
        D_0034F680.hidden[8] = !D_002417C0->flags[23];
        D_0034F680.hidden[9] = !D_002417C0->flags[22];
        D_0034F680.hidden[10] = !D_002417C0->flags[24];
        break;
    case 1:
        D_0034F680.hidden[0] = 0;
        D_0034F680.hidden[1] = 0;
        D_0034F680.hidden[2] = 0;
        D_0034F680.hidden[3] = !D_0034F680.minutes;
        D_0034F680.hidden[4] = !!D_002417C0->last;
        D_0034F680.hidden[5] = !!D_002417C0->flags[4];
        D_0034F680.hidden[6] = !!D_002417C0->flags[11];
        D_0034F680.hidden[7] = !D_002417C0->flags[16];
        D_0034F680.hidden[8] = !D_002417C0->flags[23];
        D_0034F680.hidden[9] = !D_002417C0->flags[22];
        D_0034F680.hidden[10] = !D_002417C0->flags[24];
        break;
    case 2:
        D_0034F680.hidden[0] = 0;
        D_0034F680.hidden[1] = 0;
        D_0034F680.hidden[2] = 0;
        D_0034F680.hidden[3] = !D_0034F680.minutes;
        D_0034F680.hidden[4] = !!D_002417C0->last;
        D_0034F680.hidden[5] = !!D_002417C0->flags[4];
        D_0034F680.hidden[6] = !D_002417C0->flags[11];
        D_0034F680.hidden[7] = !D_002417C0->flags[16];
        D_0034F680.hidden[8] = !D_002417C0->flags[23];
        D_0034F680.hidden[9] = !D_002417C0->flags[22];
        D_0034F680.hidden[10] = !D_002417C0->flags[24];
        break;
    }
}
