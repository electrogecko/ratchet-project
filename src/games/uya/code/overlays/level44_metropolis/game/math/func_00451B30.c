// shelf-compile-profile: g8_opt_stack_nosched12_scalarret_ps2eeas_g8
// shelf-hoist-only: D_001D5A78

#include "metropolis_scale_int.h"

extern float D_001D5A78;

int func_00451B30(int value)
{
    return scaleToWord(value, &D_001D5A78);
}
