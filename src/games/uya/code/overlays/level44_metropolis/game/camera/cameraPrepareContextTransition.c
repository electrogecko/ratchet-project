// shelf-compile-profile: g8_opt_stack_fpu2_ps2eeas_g8

#include "metropolis_quadword.h"

typedef unsigned char u8;
extern u8 D_0024A040[][1120];
extern void quatFromMatrix3x3_Metropolis(void *, void *);
extern void vecNormalizeToLength_Metropolis(void *, void *, float);
extern void cameraSolveTransitionAngles_Metropolis(void *, void *, void *, void *, void *, void *);
extern void cameraSnapshotTransitionStartVectors_Metropolis(int);
extern void cameraSeedTransitionFromActiveCamera_Metropolis(int);
extern void cameraRestoreTransitionStartVectors_Metropolis(int);

void cameraPrepareContextTransition_Metropolis(u8 *ctx)
{
    int player = *(int *)(ctx + 148);
    u8 *slot = D_0024A040[player];
    u8 *transition = slot + 672;
    int mode;
    register int next __asm__("$2");

    if (*(short *)transition == 1) {
        if (transition[3] == 0) {
            *(UyaQuadword *)(slot + 752) = *(UyaQuadword *)(ctx + 48);
            quatFromMatrix3x3_Metropolis(slot + 768, ctx);
        } else if (transition[3] == 2) {
            *(UyaQuadword *)(slot + 864) = *(UyaQuadword *)(ctx + 48);
            quatFromMatrix3x3_Metropolis(slot + 880, ctx);
            cameraSeedTransitionFromActiveCamera_Metropolis(player);
        } else {
            float x[4] __attribute__((aligned(16)));
            float y[4] __attribute__((aligned(16)));
            float z[4] __attribute__((aligned(16)));
            vecNormalizeToLength_Metropolis(x, *(u8 **)(slot + 576) + 192, 1.0f);
            vecNormalizeToLength_Metropolis(y, *(u8 **)(slot + 576) + 208, 1.0f);
            vecNormalizeToLength_Metropolis(z, *(u8 **)(slot + 576) + 224, 1.0f);
            cameraSolveTransitionAngles_Metropolis(slot + 784, ctx + 48,
                *(u8 **)(slot + 80) + 48, x, y, z);
            quatFromMatrix3x3_Metropolis(slot + 848, ctx);
            *(UyaQuadword *)(slot + 880) = *(UyaQuadword *)(slot + 848);
        }
    } else if (transition[3] == 2) {
        cameraSnapshotTransitionStartVectors_Metropolis(player);
        cameraSeedTransitionFromActiveCamera_Metropolis(player);
    } else if (transition[3] == 1) {
        cameraSnapshotTransitionStartVectors_Metropolis(player);
        *(UyaQuadword *)(slot + 848) = *(UyaQuadword *)(slot + 880);
    } else if (!transition[3]) {
        cameraRestoreTransitionStartVectors_Metropolis(player);
    }

    /* Keep the mode test and pending byte store in separate registers. */
    next = transition[3];
    *(short *)transition = 3;
    mode = next;
    __asm__ ("" : : "r"(mode), "r"(next));
    transition[2] = next;

    if (!mode) {
        float *linear = (float *)(transition + 16);
        linear[4] = linear[7];
        linear[5] = linear[6];
        linear[7] = 0.0f;
        *(UyaQuadword *)(transition + 64) = *(UyaQuadword *)(transition + 80);
        linear[0] = linear[3];
        linear[3] = 0.0f;
        linear[1] = linear[2];
        *(UyaQuadword *)(transition + 48) = *(UyaQuadword *)(transition + 96);
    } else {
        int *ticks = (int *)(transition + 112);
        ticks[5]++;
        ticks[3] = ticks[5];
        *(float *)(ticks + 4) = 1.0f / ticks[5];
    }
}
