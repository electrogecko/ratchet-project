// shelf-compile-profile: g8_opt_stack_nosched1_ps2eeas_g0

#include "metropolis_model_pass.h"

extern unsigned int *D_00248FB0;
extern unsigned int *D_00248FB4;
extern int D_00240470, D_00240474;

void gfxFlushDynamicModelPass_Metropolis(void)
{
    linkModelPass(&D_00248FB0, &D_00248FB4);
    D_00240470 = D_00240474;
}
