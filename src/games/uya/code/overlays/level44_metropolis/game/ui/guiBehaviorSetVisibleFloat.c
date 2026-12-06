/* shelf-compile-profile: o1 */
#include "uya_overlay_types.h"

void guiBehaviorSetVisibleFloat_Metropolis(void *behavior, int flag)
{
    float *ptr = *(float **)((char *)behavior + 16);
    if (flag != 0) {
        *ptr = 1.0f;
    } else {
        *ptr = 0.0f;
    }
}
