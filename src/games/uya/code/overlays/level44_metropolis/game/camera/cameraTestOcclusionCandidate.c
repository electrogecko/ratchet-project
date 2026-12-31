// shelf-compile-profile: g16_opt_stack_vu0_ps2eeas_g16

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

extern u8 D_0024A190[][1120];
extern float D_0025BA20[];
extern int D_00247EE8[4];
extern float func_0049A588(float *, float *, float *, float *, float);
extern float vecDistance_Metropolis(float *, float *);
extern void cameraResolveOcclusionCorrection_Metropolis(u8 *, float *, float *, float *, float *, float, float);
extern int vaCollsphereFix_Metropolis(float *, int, int, float);

static inline void storeDelta(float *out, const float *left, const float *right)
{
    UyaQuadword a;
    UyaQuadword b;

    __asm__ volatile ("lqc2 %0,%1" : "=j"(a) : "m"(*(const UyaQuadword *)left));
    __asm__ volatile ("lqc2 %0,%1" : "=j"(b) : "m"(*(const UyaQuadword *)right));
    __asm__ ("vsub.xyz %0,%0,%1" : "+j"(a) : "j"(b));
    storeVector(out, a);
}

static inline void addFocus(float *out, float *offset)
{
    register UyaQuadword focus __asm__("vf2");
    UyaQuadword delta;

    __asm__ ("lqc2 %0,%1" : "=j"(focus) : "m"(D_0025BA20[0]));
    delta = loadVector(offset);
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(focus) : "j"(delta));
    storeVector(out, focus);
}

/* The caller passes attempt in a2 on every probe. */
int cameraTestOcclusionCandidate_Metropolis(u8 *camera, float *candidate, int attempt, float distance, float radius)
{
    Vector total, offset, origin, hit, old, end, point, delta;
    u8 *slot = D_0024A190[*(int *)(camera + 148)];
    u8 *owner = *(u8 **)((unsigned)D_0024A190[*(int *)(camera + 148)] - 256);
    u8 *p = *(u8 **)(camera + 112);
    u8 *state = *(u8 **)(owner + 112);
    float *start = (float *)(p + 176);
    float *axis = (float *)(p + 384);
    float *settings = (float *)(p + 528);
    float base = *(float *)(state + 596) * *(float *)(state + 588) * (*(float *)(state + 592) - 1.f) + 0.35f;
    float depth, limit;
    int result;

    /* Snapshot both candidates before any collision correction. */
    *(UyaQuadword *)origin = *(UyaQuadword *)candidate;
    *(UyaQuadword *)hit = *(UyaQuadword *)D_0025BA20;
    *(UyaQuadword *)old = *(UyaQuadword *)(D_0025BA20 + 4);
    clearQuadword(total);
    storeLoadedSumXYZ(end, start, axis);

    depth = func_0049A588(point, hit, start, end, 0.f);
    result = 0;
    limit = ((base - 0.35f) * (vecDistance_Metropolis(start, point)
             / (axis[11] - settings[12])) + 0.35f) * 0.75f;
    if (depth < limit) {
        cameraResolveOcclusionCorrection_Metropolis(camera, total, point, hit, origin, limit - depth, distance);
        result = 1;
        *(UyaQuadword *)candidate = *(UyaQuadword *)old;
        if (vaCollsphereFix_Metropolis(candidate, D_00247EE8[*(int *)(camera + 148)], *(int *)(slot + 240), radius)) {
            storeDelta(offset, origin, candidate);
            addFocus(hit, offset);
            depth = func_0049A588(point, hit, start, end, 0.f);
            limit = ((base - 0.35f) * (vecDistance_Metropolis(start, point)
                     / (axis[11] - settings[12])) + 0.35f) * 0.75f;
            if (depth < limit) {
                cameraResolveOcclusionCorrection_Metropolis(camera, delta, point, hit, origin, limit - depth, distance);
                storeLoadedSumXYZ(total, total, delta);
                *(UyaQuadword *)candidate = *(UyaQuadword *)(D_0025BA20 + 4);
                if (vaCollsphereFix_Metropolis(candidate, D_00247EE8[*(int *)(camera + 148)], *(int *)(slot + 240), radius)) {
                    storeDelta(offset, origin, candidate);
                    addFocus(hit, offset);
                    depth = func_0049A588(point, hit, start, end, 0.f);
                    limit = ((base - 0.35f) * (vecDistance_Metropolis(start, point)
                             / (axis[11] - settings[12])) + 0.35f) * 0.75f;
                    if (depth < limit) {
                        cameraResolveOcclusionCorrection_Metropolis(camera, delta, point, hit, origin, limit - depth, distance);
                        storeLoadedSumXYZ(total, total, delta);
                    }
                }
            }
        }
    }

    /* Apply the accumulated displacement once, preserving origin.w. */
    storeLoadedSumXYZ(candidate, origin, total);
    return result;
}
