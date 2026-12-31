// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D7168

#include "metropolis_quadword.h"

typedef float Vector[4] __attribute__((aligned(16)));
extern float D_001D7168;
extern void matrixFromEuler3x3_Metropolis(float *, const float *);
void func_00456B30(float *state, const float *pos, int flags, float yaw, float pitch)
{
    Vector rotation;

    *(UyaQuadword *)rotation = 0;
    state[17] = 0;
    state[18] = 0.10471976548433304f;
    state[19] = 0.02617994137108326f;
    state[20] = 0.005817764438688755f;
    state[21] = 0.0019392548128962517f;
    state[23] = 0.5f;
    state[26] = 0.03490658849477768f;
    state[27] = 0.0014544411096721888f;
    state[28] = 0.6f;
    state[29] = 0.666f;
    state[30] = 0.85f;
    state[31] = 0.2617993950843811f;
    ((int *)state)[47] = flags;
    state[72] = 30.0f;
    state[45] = 1.5533430576324463f;
    state[46] = -1.5533430576324463f;

    clearQuadword(state + 40);
    state[25] = 0;
    ((short *)state)[67] = 0;
    state[34] = 0;
    ((short *)state)[66] = 0;
    state[32] = 0;
    state[75] = 0;
    state[78] = 0;
    state[35] = 0;
    state[44] = 0;

    state[16] = yaw;
    state[24] = pitch;
    rotation[1] = pitch;
    rotation[2] = yaw;
    matrixFromEuler3x3_Metropolis(state, rotation);

    *(UyaQuadword *)(state + 12) = *(const UyaQuadword *)pos;
    *(UyaQuadword *)(state + 80) = *(const UyaQuadword *)pos;
    state[77] = D_001D7168;
}
