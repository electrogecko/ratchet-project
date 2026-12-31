// shelf-compile-profile: g16_opt_stack_vu0_ps2eeas_g16

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

extern u8 D_0024A040[][1120];
extern float D_0025BA20[];
extern int D_00247ED8[4];
extern void matrixCopy3x3_Metropolis(float *, float *);
extern void vecTransformByMatrix3_Metropolis(float *, float *, float *);
extern void vecScale_Metropolis(float *, float *, float);
extern int vaCollLineFix_Metropolis(float *, float *, int, void *, int);
extern float vecLength_Metropolis(float *);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern void vecCross_Metropolis(float *, float *, float *);

static inline void focusDelta(float *out, float *from)
{
    UyaQuadword pos = loadVector(from), focus;
    __asm__ ("lqc2 %0,%1" : "=j"(focus) : "m"(D_0025BA20[0]));
    __asm__ ("vsub.xyz %0,%0,%1" : "+j"(focus) : "j"(pos));
    storeVector(out, focus);
}

/* The first probe prepares the collision mask table ahead of both vector loads. */
static inline void addBase(float *out, float *base, float *offset)
{
    register UyaQuadword x __asm__("vf2");
    UyaQuadword y;
    __asm__("lqc2 %0,%2\n\tlqc2 %1,%3"
            : "=j"(x), "=j"(y)
            : "m"(*(UyaQuadword *)base), "m"(*(UyaQuadword *)offset), "r"(D_00247ED8));
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(x) : "j"(y));
    __asm__("" : "+j"(x));
    __asm__("sqc2 %1,%0" : "=m"(*(Vector *)out) : "j"(x));
}

static inline void retryBase(float *out, float *base, float *offset)
{
    register UyaQuadword x __asm__("vf2") = loadVector(base);
    UyaQuadword y = loadVector(offset);
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(x) : "j"(y));
    __asm__("sqc2 %1,%0" : "=m"(*(Vector *)out) : "j"(x));
}

void cameraCommitCurrentTransform_Metropolis(int player, int update)
{
    Vector up, offset, dir, start;
    u8 *view = D_0024A040[player];
    u8 *slot = view + 336;
    u8 *cam = *(u8 **)(view + 80);
    register u8 *state __asm__("$17") = *(u8 **)(cam + 112);
    float *cfg = (float *)(state + 384);
    u8 *base = state + 96;
    float *pos;
    float *saved;
    float *cached;

    if (update) {
        Vector step, local;
        float matrix[12] __attribute__((aligned(16)));

        saved = (float *)(cam + 48);
        local[0] = -cfg[11];
        local[1] = 0.f;
        local[2] = cfg[12];
        local[3] = 0.f;
        matrixCopy3x3_Metropolis(matrix, (float *)slot);
        vecTransformByMatrix3_Metropolis(step, local, (float *)(*(u8 **)(base + 224) + 192));
        storeLoadedSumXYZ((float *)(cam + 48), (float *)(state + 96), step);
        vecScale_Metropolis(offset, (float *)(*(u8 **)(base + 224) + 224), *(float *)(base + 208));
        addBase(start, (float *)(state + 96), offset);
        if (vaCollLineFix_Metropolis(start, saved, D_00247ED8[player], *(void **)(slot + 240), 0)) {
            Vector delta;
            register float length __asm__("$f1");
            register float limit __asm__("$f0");
            register float margin __asm__("$f12");

            {
                register UyaQuadword pos __asm__("vf1") = loadVector(start);
                UyaQuadword focus;
                __asm__ ("lqc2 %0,%1" : "=j"(focus) : "m"(D_0025BA20[0]));
                __asm__ ("vsub.xyz %0,%0,%1" : "+j"(focus) : "j"(pos));
                storeVector(delta, focus);
            }
            length = vecLength_Metropolis(delta);
            __asm__ ("" : "+f"(length) : : "$f0");
            limit = 2.5f;
            if (length <= limit) {
                Vector step2, local2;
                float matrix2[12] __attribute__((aligned(16)));

                local2[0] = cfg[11];
                local2[1] = 0.f;
                local2[2] = cfg[12];
                local2[3] = 0.f;
                matrixCopy3x3_Metropolis(matrix2, (float *)slot);
                vecTransformByMatrix3_Metropolis(step2, local2, (float *)(*(u8 **)(base + 224) + 192));
                storeLoadedSumXYZ((float *)(cam + 48), (float *)(state + 96), step2);
                vecScale_Metropolis(offset, (float *)(*(u8 **)(base + 224) + 224), *(float *)(base + 208));
                retryBase(start, (float *)(state + 96), offset);
                if (vaCollLineFix_Metropolis(start, saved, D_00247ED8[player], *(void **)(slot + 240), 0)) {
                    Vector retry;

                    focusDelta(retry, start);
                    length = vecLength_Metropolis(retry);
                    __asm__ ("" : "+f"(length) : : "$f0");
                    limit = 0.f;
                    if (length == limit)
                        *(UyaQuadword *)(cam + 48) = *(UyaQuadword *)start;
                    else {
                        margin = 0.5f;
                        vecScale_Metropolis(retry, retry, (length - margin) / length);
                        storeLoadedSumXYZ((float *)(cam + 48), start, retry);
                    }
                }
            } else {
                margin = 0.5f;
                vecScale_Metropolis(delta, delta, (length - margin) / length);
                storeLoadedSumXYZ((float *)(cam + 48), start, delta);
            }
        }
    }

    cached = (float *)(cam + 100);
    pos = (float *)(cam + 48);
    cached[0] = pos[0];
    cached[1] = pos[1];
    cached[2] = pos[2];
    *(UyaQuadword *)up = *(UyaQuadword *)(view + 144);
    vecNormalizeToLength_Metropolis(offset, up, *(float *)(base + 208));
    {
        register UyaQuadword off __asm__("vf1");
        UyaQuadword local;
        __asm__("lqc2 %0,%2\n\tlqc2 %1,%3\n\tvadd.xyz %0,%0,%1" : "=j"(off), "=j"(local) : "m"(*(UyaQuadword *)offset), "m"(*(UyaQuadword *)base));
        storeVector(start, off);
    }
    storeLoadedDifferenceXYZ(dir, start, pos);
    vecNormalizeToLength_Metropolis((float *)cam, dir, 1.f);
    *(UyaQuadword *)(cam + 32) = *(UyaQuadword *)up;
    vecCross_Metropolis((float *)(cam + 16), (float *)cam, (float *)(cam + 32));
    vecNormalizeToLength_Metropolis((float *)(cam + 16), (float *)(cam + 16), 1.f);
    vecCross_Metropolis((float *)(cam + 32), (float *)(cam + 16), (float *)cam);
    *(UyaQuadword *)(cam + 64) = *(UyaQuadword *)cam;
}
