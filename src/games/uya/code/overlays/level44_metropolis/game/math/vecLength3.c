// shelf-compile-profile: g8_opt_stack_nosched12_scalarret_ps2eeas

#include "metropolis_metric.h"

float vecLength3_Metropolis(const float *a)
{
    return vectorMeasure(a, 0, MEASURE_VECTOR, MEASURE_XY, MEASURE_ROOT);
}
