// shelf-compile-profile: g16_opt_stack_vu0_fpu2_ps2eeas_g8
// shelf-hoist-only: D_001DC50C D_001DC4A4 D_001DC4A0

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

extern struct {
    u8 pad[164];
    u8 setting[8];
} D_001A5990;
extern int D_001A5B10[][8];
extern float D_00242518[4];
extern u8 D_0024A200[][1120], D_0024A450[][1120];
extern float D_001DC50C, D_001DC4A4;
extern int D_00242B3C, D_001DC4A0;
extern void quatFromMatrix3x3_Metropolis(float *, u8 *);
extern u8 *vaGetMissionDef_Metropolis(int);
extern float angleAddWrapPi_Metropolis(float, float);
extern void cameraApplyTargetOffset_Metropolis(u8 *, float *);
extern void cameraUpdateModeRequestState_Metropolis(u8 *);
extern void cameraUpdatePlayerFollow_Metropolis(u8 *);
extern void cameraUpdateStandardFollowPipeline_Metropolis(u8 *);
extern void cameraApplyAndClearSmoothingRequests_Metropolis(u8 *);
extern void func_00452B18(float *, float *, float *, float);
extern void func_00452C80(float *, float *);
extern void matrixCopy3x3_Metropolis(u8 *, float *);

void cameraUpdateMissionHeightFollowPipeline_Metropolis(u8 *camera)
{
    Vector before, blend, after, target, offset;
    float matrix[16] __attribute__((aligned(16)));
    u8 *p = *(u8 **)(camera + 112) + 96;
    u8 *view;
    int index, player;
    float delta, angle;

    quatFromMatrix3x3_Metropolis(before, camera);
    index = *(int *)(vaGetMissionDef_Metropolis(*(int *)(camera + 148)) + 9540);
    D_00242518[*(int *)(camera + 148)] =
        D_001A5B10[D_001A5990.setting[index]][index] / 100.f * 0.056723204f + 0.021816615f;

    *(UyaQuadword *)offset = *(UyaQuadword *)D_0024A200[*(int *)(camera + 148)];
    delta = offset[2] - *(float *)(camera + 152);
    if (delta > 0.f) {
        if (delta > D_001DC50C * (1.f/60))
            delta = D_001DC50C * (1.f/60);
    } else if (delta < 0.f) {
        if (delta < -(D_001DC50C * (1.f/60)))
            delta = -(D_001DC50C * (1.f/60));
    }

    *(float *)(camera + 152) += delta;
    if (offset[2] == 0.f) {
        float z = *(float *)(camera + 152);
        __asm__ ("abs.s %0,%0" : "+f"(z));
        if (z <= D_001DC50C * (1.f/60))
            *(float *)(camera + 152) = 0.f;
    }

    player = *(int *)(camera + 148);
    offset[2] = *(float *)(camera + 152);
    storeLoadedSumXYZ(target, offset, (float *)D_0024A450[player]);
    /* Both angle inputs are the w lanes of the two view vectors. */
    view = (u8 *)((unsigned)D_0024A450[player] - 1040);
    angle = *(float *)(view + 460);
    if (D_00242B3C)
        angle = 0.f;
    target[3] = angleAddWrapPi_Metropolis(angle, *(float *)(view + 1052));

    cameraApplyTargetOffset_Metropolis(camera, target);
    cameraUpdateModeRequestState_Metropolis(camera);
    cameraUpdatePlayerFollow_Metropolis(camera);
    cameraUpdateStandardFollowPipeline_Metropolis(camera);
    cameraApplyAndClearSmoothingRequests_Metropolis(camera);

    if (*(signed char *)(p + 271) > 0) {
        p[271]--;
        quatFromMatrix3x3_Metropolis(after, camera);
        func_00452B18(blend, before, after,
                      D_001DC4A4 + (1.f - D_001DC4A4) * (1.f - (float)*(signed char *)(p + 271) / D_001DC4A0));
        func_00452C80(blend, matrix);
        matrixCopy3x3_Metropolis(camera, matrix);
        *(UyaQuadword *)(camera + 64) = *(UyaQuadword *)camera;
    } else
        p[270] = 0;
}
