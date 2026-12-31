// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct { // 0x30
    /* 0x00 */ char pad[16];
    /* 0x10 */ Vector pos;
    /* 0x20 */ int unused;
    /* 0x24 */ unsigned char *config;
} Moby;

extern Moby *D_0025FA80[];
extern void vecNormalizeToLength_Metropolis(float *, const float *, float);
extern float vaFastArcTan_Metropolis(float, float);
extern int vaCollMobysSphereFix_Metropolis(float *, int, Moby *, int, float);
extern int mobyIsDynamicClassTag9_Metropolis(Moby *);
extern float angleAbsDelta_Metropolis(float, float);
extern float vecLength3_Metropolis(const float *);
extern float vaFastCosf_Metropolis(float);
extern float vaFastSinf_Metropolis(float);

int mobyBiasEffectDirectionToMedianNearbyHeading_Metropolis(Moby *moby, float *out,
        const float *source, float radius, float limit)
{
    Vector dir, center;
    float angles[16];
    float heading, angle, length;
    int total, i, j, count;
    int k;

    *(UyaQuadword *)out = *(const UyaQuadword *)source;
    *(UyaQuadword *)dir = *(const UyaQuadword *)source;
    dir[2] = 0;
    vecNormalizeToLength_Metropolis(dir, dir, radius);
    storeLoadedSumXYZ(center, moby->pos, dir);
    __asm__ ("" : "+m"(*(UyaQuadword *)dir) : "m"(*(UyaQuadword *)center));
    heading = vaFastArcTan_Metropolis(dir[0], dir[1]);
    total = vaCollMobysSphereFix_Metropolis(center, 0, moby, 0, radius);

    if (total) {
        count = 0;
        for (i = 0; i < total && i < 16; ++i) {
            if (mobyIsDynamicClassTag9_Metropolis(D_0025FA80[i]) ||
                (D_0025FA80[i]->config && D_0025FA80[i]->config[70] == 22)) {
                Moby *other = D_0025FA80[i];
                float angle = vaFastArcTan_Metropolis(
                    other->pos[0] - moby->pos[0], other->pos[1] - moby->pos[1]);

                if (angleAbsDelta_Metropolis(heading, angle) < limit)
                    angles[count++] = angle;
            }
        }

        __asm__("" : : "r"(count));
        if (count) {
            /* Keep the next outer index live while the inner loop sorts. */
            for (k = 0; k < count - 1;) {
                register int advance __asm__("$7");
                int next = k + 1;
                __asm__ volatile ("" : "+r"(next));
                advance = next;
                __asm__ volatile ("" : "+r"(advance));
                for (j = 0; j < count - next; ++j) {
                    if (angles[j] > angles[j + 1]) {
                        float temp = angles[j];
                        angles[j] = angles[j + 1];
                        angles[j + 1] = temp;
                    }
                }
                k = advance;
                __asm__ volatile ("" : "+r"(k));
            }

            /* Use the upper median for an even number of headings. */
            angle = angles[count >> 1];
            length = vecLength3_Metropolis(out);
            out[0] = vaFastCosf_Metropolis(angle) * length;
            out[1] = vaFastSinf_Metropolis(angle) * length;
        }
        return 1;
    }
    return 0;
}
