// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DC04C D_001DC050 D_001DC054 D_001DC058 D_001DC05C D_001DC060 D_001DC064 D_001DC068 D_001DC06C D_001DC070

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef unsigned int u32;
typedef struct { u8 r, g, b; } Color;
extern void memCopy_Metropolis(void *, void *, int);
extern void vecScale_Metropolis(float *, float *, float);
extern void func_00450B28(float *, int, u32, float, int, int);
extern float D_001DC054, D_001DC058, D_001DC068, D_001DC064, D_001DC060;
extern int D_001DC06C, D_001DC070, D_001DC04C, D_001DC050, D_001DC05C;
extern Color D_247908[];

void gatlingTurretUpdateTargetingVisuals_Metropolis(u8 *obj)
{
    float matrix[16] __attribute__((aligned(16)));
    Color first __attribute__((aligned(16)));
    Color second __attribute__((aligned(16)));
    u8 *p = *(u8 **)(obj + 104);

    D_001DC054 += D_001DC058;
    if (D_001DC054 >= 7.f)
        D_001DC054 -= 7.f;

    memCopy_Metropolis(matrix, obj + 192, 48);
    *(UyaQuadword *)(matrix + 12) = *(UyaQuadword *)(obj + 16);
    vecScale_Metropolis(matrix, matrix, D_001DC068);
    vecScale_Metropolis(matrix + 4, matrix + 4, D_001DC064);
    vecScale_Metropolis(matrix + 8, matrix + 8, D_001DC060);

    if (!*(int *)(p + 560) || *(int *)(p + 672)) {
        if (*(int *)(p + 572) < D_001DC06C)
            *(int *)(p + 572) += D_001DC070;
    } else if (*(int *)(p + 572) > 0)
        *(int *)(p + 572) -= D_001DC070;
    if (*(int *)(p + 572) > D_001DC06C)
        *(int *)(p + 572) = D_001DC06C;
    if (*(int *)(p + 572) < 0)
        *(int *)(p + 572) = 0;

    first = D_247908[0];
    second = D_247908[0];
    if (obj[190] & 8) {
        first.r = 255;
        first.b = 128;
        second.r = 255;
        second.b = 128;
    }

    func_00450B28(matrix, D_001DC04C,
        ((u32)*(int *)(p + 572) << 24) | (first.b << 16) | (first.g << 8) | first.r,
        D_001DC054, D_001DC05C, 1);

    func_00450B28(matrix, D_001DC050,
        ((u32)*(int *)(p + 572) << 24) | (second.b << 16) | (second.g << 8) | second.r,
        D_001DC054, D_001DC05C, 1);
}
