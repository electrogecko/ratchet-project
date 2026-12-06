/* shelf-compile-profile: sony991111_g8_o2 */

#include "uya_overlay_types.h"

extern int D_1DBE18;

int effectOClassIs109dGroup_Metropolis(int arg0)
{
    int *var_v1;
    int var_a1;

    var_a1 = 0;
    var_v1 = &D_1DBE18;
loop_1:
    var_a1 += 1;
    if (*var_v1 == arg0) {
        return 1;
    }
    var_v1 += 1;
    if (var_a1 >= 5) {
        return 0;
    }
    goto loop_1;
}
