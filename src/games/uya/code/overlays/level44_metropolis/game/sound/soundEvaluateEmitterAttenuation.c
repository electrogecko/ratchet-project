/* shelf-compile-profile: opt_stack */

struct SoundEmitter_Metropolis {
    int f00;
    float *f04;
};

extern float D_00249FC0[];
extern float vecDistance_Metropolis(void *, void *);
extern float soundEvaluateAttenuationCurve_Metropolis(float *, void *, float, float, float);

float soundEvaluateEmitterAttenuation_Metropolis(
    struct SoundEmitter_Metropolis *e, void *p1, void *p2, void *p3) {
    float d;
    if (!p2) {
        p2 = D_00249FC0;
    }
    d = vecDistance_Metropolis(p1, p2);
    return soundEvaluateAttenuationCurve_Metropolis(e->f04, p3, d, e->f04[0], e->f04[1]);
}
