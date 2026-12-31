// shelf-compile-profile: g16_opt_stack_ps2eeas_g16

extern int D_00242B40;
extern float D_002482D0[4], D_00242B50[4];
extern float vecDistance_Metropolis(float *, float *);

float effectMotionDistanceToAnchor_Metropolis(float *p)
{
    float answer;
    if (!D_00242B40) answer = vecDistance_Metropolis(p, D_002482D0);
    else answer = 100.0f - vecDistance_Metropolis(p, D_00242B50);
    return answer;
}
