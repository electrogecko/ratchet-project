/* shelf-compile-profile: o1 */
#include "uya_overlay_types.h"

void guiBehaviorSetPositionVector_Metropolis(void *behavior, float x, float y, float z, float w)
{
    float *v0 = *(float **)behavior;
    v0[0] = x;
    register float *v1 __asm__("$3") = *(float **)behavior;
    __asm__ volatile("" : "+r"(v1));
    v1[1] = y;
    v0 = *(float **)behavior;
    v0[2] = z;
    v1 = *(float **)behavior;
    __asm__ volatile("" : "+r"(v1));
    v1[3] = w;
}
