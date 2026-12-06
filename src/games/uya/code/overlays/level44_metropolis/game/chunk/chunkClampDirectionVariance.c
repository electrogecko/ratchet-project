/* shelf-compile-profile: opt_stack */

typedef int qword __attribute__((mode(TI)));

extern float vecLength_Metropolis(void *);
extern float vaFastSinf_Metropolis(float);
extern void vecNormalizeToLengthWrapper_Metropolis(void *, void *, float);
extern void quatMultiply_Metropolis(void *, void *, void *);

void chunkClampDirectionVariance_Metropolis(int a0, void *out, qword *in) {
    qword v = *in;
    float len = vecLength_Metropolis(&v);
    float s0 = len * 0.5f;
    float s1 = vaFastSinf_Metropolis(0.01308997068554163f);
    float lim = vaFastSinf_Metropolis(0.02617994137108326f);
    (void)a0;
    if (s1 < s0) {
        s0 = s1;
    }
    vecNormalizeToLengthWrapper_Metropolis(&v, &v, s0);
    quatMultiply_Metropolis(out, out, &v);
    if (lim < vecLength_Metropolis(out)) {
        vecNormalizeToLengthWrapper_Metropolis(out, out, lim);
    }
}
