// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef struct {
    float rotate, rotateStep;
    u8 pad[8];
    float move, moveStep;
    u8 gap[8];
    float from[4], start[4], result[4], orientation[4];
} Blend;
typedef struct {
    float position[4];
    u8 pad[432];
    float offset[4];
    u8 gap[432];
    float matrix[16];
    u8 tail[160];
} Camera;
extern Camera D_0024A040[];
extern float easeCosinePulse_Metropolis(float, float, float);
extern void quatFromMatrix3x3_Metropolis(float *, u8 *);
extern void func_00452B18(float *, float *, float *, float);
extern void func_00452C80(float *, float *);
extern void matrixCopy3x3_Metropolis(float *, float *);

#define CAMERA D_0024A040[*(int *)(ctx + 148)]

int cameraTickLinearContextBlend_Metropolis(u8 *ctx, Blend *p)
{
    float target[4] __attribute__((aligned(16)));
    float matrix[16] __attribute__((aligned(16)));
    float factor;
    Camera *base;

    if (p->move == 1.0f && p->rotate == 1.0f)
        return 1;

    factor = easeCosinePulse_Metropolis(0.0f, 1.0f, p->move);
    storeSumXYZ(p->start, CAMERA.offset, p->start);
    p->result[0] = p->start[0] + (*(float *)(ctx + 48) - p->start[0]) * factor;
    p->result[1] = p->start[1] + (*(float *)(ctx + 52) - p->start[1]) * factor;
    p->result[2] = p->start[2] + (*(float *)(ctx + 56) - p->start[2]) * factor;

    /* Materialize the camera array base before indexing the output slot. */
    base = D_0024A040;
    __asm__ ("" : "+r"(base));
    *(UyaQuadword *)base[*(int *)(ctx + 148)].position = *(UyaQuadword *)p->result;

    quatFromMatrix3x3_Metropolis(target, ctx);
    factor = easeCosinePulse_Metropolis(0.0f, 1.0f, p->rotate);
    func_00452B18(p->orientation, p->from, target, factor);
    func_00452C80(p->orientation, matrix);
    matrixCopy3x3_Metropolis(CAMERA.matrix, matrix);

    p->move += p->moveStep;
    if (p->move > 1.0f)
        p->move = 1.0f;
    p->rotate += p->rotateStep;
    if (p->rotate > 1.0f)
        p->rotate = 1.0f;
    return 0;
}

#undef CAMERA
