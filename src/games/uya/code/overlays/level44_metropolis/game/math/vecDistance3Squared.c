// shelf-compile-profile: g8_opt_stack_nosched12_scalarret_ps2eeas

#include "metropolis_metric.h"

float vecDistance3Squared_Metropolis(const float *a, const float *b)
{
    return vectorMeasure(a, b, MEASURE_DIFFERENCE, MEASURE_XY, MEASURE_SQUARED);
}
