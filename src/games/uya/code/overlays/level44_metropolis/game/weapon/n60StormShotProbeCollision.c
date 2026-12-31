// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
extern u8 *g_globalStateMoby_Metropolis[];
extern float D_0025BA20[];
extern float vecLength_Metropolis(float *);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern void mode8RestoreTeamMobyTargets_Metropolis(int);
extern int vaCollLineFix_Metropolis(float *, float *, int, int, int);
extern float vecDistance_Metropolis(float *, float *);
extern void mode8ClearTeamMobyTargets_Metropolis(void);

void n60StormShotProbeCollision_Metropolis(u8 *obj)
{
    u8 *p = *(u8 **)(obj + 104);
    u8 *saved[4];
    float end[4] __attribute__((aligned(16)));
    int count = 0;
    int i;

    if (!p[45]) {
        float speed = vecLength_Metropolis((float *)p);
        vecNormalizeToLength_Metropolis(end, (float *)p, speed * 180.0f * 0.125f);
        storeLoadedSumXYZ(end, end, (float *)(obj + 16));
        mode8RestoreTeamMobyTargets_Metropolis(*(int *)(*(u8 **)(p + 40) + 9544));

        /* Temporarily exclude up to four pass-through objects. */
retry:
        {
            u8 *hit;
            float ticks;

            if (!vaCollLineFix_Metropolis((float *)(obj + 16), end, 2, 0, 0))
                goto done;
            if (count < 4 && (hit = g_globalStateMoby_Metropolis[0]) &&
                (*(short *)(hit + 170) == 0x107c || *(short *)(hit + 170) == 0x107e)) {
                saved[count++] = hit;
                *(int *)(hit + 152) = 0;
                goto retry;
            }

            ticks = (vecDistance_Metropolis((float *)(obj + 16), D_0025BA20) / speed);
            *(UyaQuadword *)(p + 48) = *(UyaQuadword *)D_0025BA20;
            p[44] = (int)ticks;
        }
done:
        mode8ClearTeamMobyTargets_Metropolis();
        p[45] = 8;
    } else {
        p[45]--;
    }

    /* Restore collision data from the class configuration. */
    for (i = 0; i < count; i++) {
        u8 *hit = saved[i];
        *(int *)(hit + 152) = *(int *)(*(u8 **)(hit + 36) + 16);
    }
}
