#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    int object, pad[5], other;
} Hit;

extern int D_00249148[], D_0024915C, D_00249158, D_00249150;
extern char *D_00248288;
extern Vector D_0025BA40[], D_0025BA30[];
extern void vecLerp3_Metropolis(float *, float *, float *, float);
extern float vecDistance_Metropolis(float *, float *);
extern void gfxWaitFrameDmaMask_Metropolis(int);
extern int vaCollsphereFix_Metropolis(float *, float, int, int);
extern int vaCollHeroSphere_Metropolis(float *, float, char *);
extern int vaCollExtraMobysSphereFix_Metropolis(float *, float, char *);
extern int vaCollMovingSphereFindBestBufferedHit_Metropolis(float *, float *, float, int);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern int vaCollMovingSphereTestBufferedCandidate_Metropolis(float *, float *, float, float, char *);
extern void vecScale_Metropolis(float *, float *, float);

float vaCollMovingSphere_Metropolis(float *start, float *end, float radius, int flags, int source)
{
    Vector center;
    float distance, bound, fraction = 1.0f;
    register int count __asm__("$16");
    register int hits __asm__("$2");
    int extras = (flags >> 8) & 1;
    char *hit;

    vecLerp3_Metropolis(center, start, end, 0.5f);
    distance = vecDistance_Metropolis(start, end);
    bound = radius + distance * 0.5f;

    /* Reserve 32 KiB for hits, switching DMA buffers if the current one is full. */
    D_00248288 = (char *)(D_00249148[D_0024915C] + D_00249158 - 32768);
    if ((int)D_00248288 < D_00249150 + 4096) {
        gfxWaitFrameDmaMask_Metropolis(1);
        D_00248288 = (char *)(D_00249148[1 - D_0024915C] + D_00249158 - 32768);
    }

    flags &= 0xa7;
    flags |= 0x50;
    count = vaCollsphereFix_Metropolis(center, bound, flags, source);
    if (flags & 128) {
        hits = vaCollHeroSphere_Metropolis(center, bound, D_00248288);
        count += hits;
        D_00248288 -= hits * 64;
    }
    if (extras) {
        hits = vaCollExtraMobysSphereFix_Metropolis(center, bound, D_00248288);
        count += hits;
        D_00248288 -= hits * 64;
    }

    if (count) {
        float *normal = D_0025BA40[0];

        clearQuadword(normal);
        if (vaCollMovingSphereFindBestBufferedHit_Metropolis(start, end, radius, count)) {
            fraction = vecDistance_Metropolis(normal - 8, start) / distance;
            vecNormalizeToLength_Metropolis(normal, normal, 1.0f);
        }

        hit = D_00248288;
        if (count > 0) {
            register float *n __asm__("$20") = normal;

            /* Keep a separate normal pointer as the loop reuses the contact address. */
            __asm__ ("" : "+r"(n));
            {
                float *point = normal - 8;

                do {
                    if (vaCollMovingSphereTestBufferedCandidate_Metropolis(start, end,
                            radius, fraction, hit)) {
                        fraction = vecDistance_Metropolis(point, start) / distance;
                        vecNormalizeToLength_Metropolis(n, n, 1.0f);
                    }
                    hit += 64;
                } while (--count);
            }
        }
    }

    if (fraction < 1.0f) {
        float *pos = D_0025BA30[0];
        Hit *info;
        register UyaQuadword v __asm__("vf2"), w __asm__("vf1");

        /* Preserve the sphere center and back up by one radius along the normal. */
        *(UyaQuadword *)pos = *(UyaQuadword *)(pos - 4);
        vecScale_Metropolis(pos - 4, pos + 4, -radius);
        __asm__ ("lqc2 %0,%1" : "=j"(v) : "m"(D_0025BA30[0][0]));
        w = loadVector(pos - 4);
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(w) : "j"(v));
        __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)(pos - 4)) : "j"(w) : "memory");

        info = (Hit *)(pos - 12);
        if (info->other == info->object)
            info->other = 0;
    }
    return fraction;
}
