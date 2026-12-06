/* shelf-compile-profile: opt_stack */

#include "uya_overlay_types.h"

extern void *g_globalStateMoby_Metropolis;
extern unsigned char *mobyGetPVarStateObject_Metropolis(void *moby);

int globalStateObjectByte9IsOne_Metropolis(void)
{
    int res = 0;
    unsigned char *obj = 0;

    if (g_globalStateMoby_Metropolis != 0) {
        obj = mobyGetPVarStateObject_Metropolis(g_globalStateMoby_Metropolis);
    }
    if (obj != 0) {
        res = (obj[9] == 1);
    }
    return res;
}
