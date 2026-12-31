// shelf-compile-profile: g8_opt_stack_vu2_eeas_loop6_g0

#include "metropolis_vector.h"

extern float vaFastCosf_Metropolis(float angle);
extern float vaFastSinf_Metropolis(float angle);

void cameraSphericalToVector_Metropolis(float *out, const float *spherical, const float *origin)
{
    float pitchCos = vaFastCosf_Metropolis(spherical[1]);
    float yawCos = vaFastCosf_Metropolis(spherical[0]);
    float yawSin;
    float pitchSin;

    out[0] = spherical[2] * pitchCos * yawCos;
    pitchCos = vaFastCosf_Metropolis(spherical[1]);
    yawSin = vaFastSinf_Metropolis(spherical[0]);
    out[1] = spherical[2] * pitchCos * yawSin;
    pitchSin = vaFastSinf_Metropolis(spherical[1]);
    out[2] = spherical[2] * pitchSin;
    out[3] = 0.0f;
    addOffset(out, out, origin);
}
