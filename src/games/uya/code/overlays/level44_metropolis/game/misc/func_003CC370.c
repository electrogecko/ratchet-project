// shelf-compile-profile: g8_opt_stack_vu2_eeas_loop6_g0

#include "metropolis_vector.h"

/* Extrapolate the final point from the preceding pair. Requires count >= 3. */
void func_003CC370(float points[][4], int count)
{
    float delta[4] __attribute__((aligned(16)));
    subtractLoadedOffset(delta, points[count - 2], points[count - 3]);
    addLoadedOffset(points[count - 1], points[count - 2], delta);
}
