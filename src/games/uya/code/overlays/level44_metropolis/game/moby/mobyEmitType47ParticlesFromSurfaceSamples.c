// shelf-compile-profile: g8_quadframe_vu0_branch_surfaceprobes_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef unsigned char u8;

typedef struct { // 0x20
    /* 0x00 */ Vector a;
    /* 0x10 */ Vector b;
} Probe;

extern u8 *D_00292FD8[];
extern int mobyBuildOverlayShapeProbeList_Metropolis(void *, int);
extern float randomAngleRadians_Metropolis(void);
extern void vecFromSphericalAngles_Metropolis(float *, float, float, float);
extern void randomScatterVectorWide_Metropolis(float *, float, float);
extern int randomIntRangeInclusive_Metropolis(int, int);
extern int randomIntMod_Metropolis(int);
extern u8 *vaPartType61SpawnAlphaMoveWorldOffset_Metropolis(float *, float *, int, unsigned, int, int, int, int, float, float, float);
extern float randomFloatRange_Metropolis(float, float);
extern void vecLerp3_Metropolis(float *, float *, float *, float);
extern int mobySampleWeightedCollisionPrimitivePoints_Metropolis(void *, int, float (*)[4], int, float);

void mobyEmitType47ParticlesFromSurfaceSamples_Metropolis(
    void *m, float *bias, int mode, unsigned color, int min, int max,
    int table, int frame, int style, float speed)
{
    Vector a;
    Vector b;
    Vector x;
    Vector y;
    Vector samples[8];
    int n = mobyBuildOverlayShapeProbeList_Metropolis(m, 0);
    float yaw, pitch;
    int ticks;
    u8 *part;
    int i;

    if (n) {
        /* Scratchpad holds two vectors per probe. A zero second radius
         * selects a point source instead of a segment. */
        Probe *probe = (Probe *)0x70000000;
        for (i = 0; i < n; i++, probe++) {
            if (probe->b[3] == 0.f) {
                *(UyaQuadword *)a = *(UyaQuadword *)probe->a;
                a[3] = 1.f;
                randomScatterVectorWide_Metropolis(b, 0.f, probe->a[3]);
                storeLoadedSumXYZ(a, a, b);

                yaw = randomAngleRadians_Metropolis();
                pitch = randomAngleRadians_Metropolis();
                vecFromSphericalAngles_Metropolis(x, speed * .0166666675f, yaw, pitch);
                storeLoadedSumXYZ(x, x, bias);
                x[2] += .00333333365f;

                ticks = randomIntRangeInclusive_Metropolis(min, max);
                part = vaPartType61SpawnAlphaMoveWorldOffset_Metropolis(
                    a, x, ticks, color, 1, 47, 0, 1, 84000.f, 168000.f, 0.f);
                if (part) {
                    if (!style)
                        part[3] = randomIntMod_Metropolis(2) ? 72 : 68;
                    else
                        part[3] = style;
                    part[2] = D_00292FD8[table][frame];
                }
            } else {
                *(UyaQuadword *)a = *(UyaQuadword *)probe->a;
                *(UyaQuadword *)b = *(UyaQuadword *)probe->b;
                a[3] = 1.f;
                b[3] = 1.f;
                vecLerp3_Metropolis(x, a, b, randomFloatRange_Metropolis(0.f, 1.f));
                x[0] += randomFloatRange_Metropolis(-probe->a[3] * .4f, probe->a[3] * .4f);
                x[1] += randomFloatRange_Metropolis(-probe->a[3] * .4f, probe->a[3] * .4f);
                x[2] += randomFloatRange_Metropolis(-probe->a[3] * .4f, probe->a[3] * .4f);

                yaw = randomAngleRadians_Metropolis();
                pitch = randomAngleRadians_Metropolis();
                vecFromSphericalAngles_Metropolis(y, speed * .0166666675f, yaw, pitch);
                storeLoadedSumXYZ(y, y, bias);
                y[2] += .00333333365f;

                ticks = randomIntRangeInclusive_Metropolis(min, max);
                part = vaPartType61SpawnAlphaMoveWorldOffset_Metropolis(
                    x, y, ticks, color, 1, 47, 0, 1, 63000.00390625f, 126000.0078125f, 0.f);
                if (part) {
                    if (!style)
                        part[3] = randomIntMod_Metropolis(3) ? 72 : 68;
                    else
                        part[3] = style;
                    part[2] = D_00292FD8[table][frame];
                }
            }
        }
    } else {
        /* Fall back to the collision primitives for an empty list. */
        n = mobySampleWeightedCollisionPrimitivePoints_Metropolis(m, 8, samples, mode, 6.f);
        if (!n)
            return;
        for (i = 0; i < n; i++) {
            yaw = randomAngleRadians_Metropolis();
            vecFromSphericalAngles_Metropolis(a, 0.0300000012f, yaw, randomAngleRadians_Metropolis());
            storeLoadedSumXYZ(a, a, bias);
            a[2] += .00666666729f;
            ticks = randomIntRangeInclusive_Metropolis(12, 18);
            part = vaPartType61SpawnAlphaMoveWorldOffset_Metropolis(
                samples[i], a, ticks, color, 1, 47, 0, 1, 84000.f, 168000.f, 0.f);
            if (part) {
                if (!style)
                    part[3] = randomIntMod_Metropolis(2) ? 72 : 68;
                else
                    part[3] = style;
                part[2] = D_00292FD8[table][frame];
            }
        }
    }
}
