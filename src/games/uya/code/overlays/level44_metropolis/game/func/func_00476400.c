// shelf-compile-profile: g8_opt_stack_nosched1_eeas_loop6_g0

#include "metropolis_quadword.h"

typedef struct {
    UyaQuadword vector;
    int field10;
    int field14;
    int field18;
    float scale;
    int field20;
} State;

void func_00476400(State *state, int a, int b, float scale)
{
    state->field10 = a;
    clearQuadword(&state->vector);
    state->field14 = b;
    state->scale = scale;
    state->field20 = 0;
}
