// shelf-compile-profile: g16_opt_stack_vu0_fpu2_ps2eeas_g8

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

extern u8 D_0024A040[][1120];
extern float D_0025BA20[];
extern int D_00247EE8[4], D_0024145C;
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern int cameraHasValidFocusProbe_Metropolis(UyaQuadword *);
extern int vaCollsphereFix_Metropolis(float *, int, int, float);
/* The caller also supplies the radius in f12. */
extern int behindFocusWithRadius(const u8 *, int, const float *, float)
    __asm__("cameraCandidateBehindFocus_Metropolis");
extern int cameraTestOcclusionCandidate_Metropolis(u8 *, float *, int, float, float);
extern float vecDot3_Metropolis(float *, float *);
extern void vecScale_Metropolis(float *, float *, float);

static inline void difference(float *out, float *a, float *b)
{
    register UyaQuadword x __asm__("vf2") = loadVector(a);
    UyaQuadword y = loadVector(b);
    __asm__ ("vsub.xyz %0,%0,%1" : "+j"(x) : "j"(y));
    storeVector(out, x);
}

int cameraFindClearProbeCandidate_Metropolis(u8 *camera)
{
    Vector axis, pos, dir, hit, old, delta;
    u8 *p = *(u8 **)(camera + 112);
    u8 *view = D_0024A040[*(int *)(camera + 148)];
    u8 *slot = view + 336;
    u8 *base = p + 96;
    float *aim = (float *)(p + 384);
    float *cfg = (float *)(p + 528);
    int changed = 0;
    int i, restore = 0;
    float distance = 0.f;
    float radius = 0.35f;

    *(UyaQuadword *)axis = *(UyaQuadword *)aim;
    *(UyaQuadword *)pos = *(UyaQuadword *)(p + 176);
    vecNormalizeToLength_Metropolis(dir, axis, 1.f);

    if ((D_0024145C == 48 || D_0024145C == 28) && !(D_00247EE8[*(int *)(camera + 148)] & 32)) {
        restore = 1;
        D_00247EE8[*(int *)(camera + 148)] |= 32;
    }

    for (i = 0; i < (int)(cfg[16] - 1.f); i++) {
        if (i > 0 && !cameraHasValidFocusProbe_Metropolis((UyaQuadword *)pos) &&
            vaCollsphereFix_Metropolis(pos, D_00247EE8[*(int *)(camera + 148)], *(int *)(slot + 240), radius) &&
            !behindFocusWithRadius(camera, i, pos, radius)) {
            *(UyaQuadword *)hit = *(UyaQuadword *)D_0025BA20;
            *(UyaQuadword *)old = *(UyaQuadword *)pos;
            if (cameraTestOcclusionCandidate_Metropolis(camera, pos, i, distance, radius)) {
                float tilt = *(float *)(*(u8 **)(slot + 308) + 256);

                changed = 1;
                __asm__ ("abs.s %0,%0" : "+f"(tilt));
                if (tilt > 0.05f) {
                    float dot;

                    difference(delta, hit, old);
                    vecNormalizeToLength_Metropolis(delta, delta, 1.f);
                    dot = vecDot3_Metropolis((float *)(view + 144), delta);
                    __asm__ ("abs.s %0,%0" : "+f"(dot));
                    if (dot < 0.75f) {
                        *(short *)(cfg + 13) = 2180;
                        cfg[12] += 0.075f;
                        if (aim[11] - cfg[12] < 0.2f)
                            cfg[12] = aim[11] - 0.2f;
                    }
                }

                difference(delta, pos, (float *)(base + 80));
                vecNormalizeToLength_Metropolis(aim, delta, aim[11] - cfg[12]);
                vecNormalizeToLength_Metropolis(dir, aim, 1.f);
            }
        }

        radius += cfg[17] * cfg[15];
        distance += radius;
        vecScale_Metropolis(hit, dir, radius * ((aim[11] - cfg[12]) / aim[11]));
        {
            register UyaQuadword x __asm__("vf2") = loadVector(pos);
            UyaQuadword y = loadVector(hit);
            __asm__ ("vadd.xyz %0,%0,%1" : "+j"(x) : "j"(y));
            storeVector(pos, x);
        }
    }

    if ((D_0024145C == 48 || D_0024145C == 28) && restore)
        D_00247EE8[*(int *)(camera + 148)] &= ~32;
    return changed;
}
