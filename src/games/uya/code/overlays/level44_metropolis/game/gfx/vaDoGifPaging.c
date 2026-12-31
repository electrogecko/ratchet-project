// shelf-compile-profile: g8_opt_stack_nosched1_ps2eeas_g0

#include "metropolis_model_pass.h"

extern unsigned int *D_00248074;
extern unsigned int *D_00248078;

void vaDoGifPaging_Metropolis(void)
{
    linkModelPass(&D_00248074, &D_00248078);
}
