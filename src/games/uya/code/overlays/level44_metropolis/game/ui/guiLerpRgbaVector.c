/* shelf-compile-profile: g8_opt_stack */

#include "uya_overlay_types.h"

extern unsigned int vaColorLerpFunc_Metropolis(unsigned int a, unsigned int b, float t);

void guiLerpRgbaVector_Metropolis(void *unused, float t, unsigned int *out,
                                  unsigned int *a, unsigned int *b)
{
    out[0] = vaColorLerpFunc_Metropolis(a[0], b[0], t);
    out[1] = vaColorLerpFunc_Metropolis(a[1], b[1], t);
    out[2] = vaColorLerpFunc_Metropolis(a[2], b[2], t);
    out[3] = vaColorLerpFunc_Metropolis(a[3], b[3], t);
}
