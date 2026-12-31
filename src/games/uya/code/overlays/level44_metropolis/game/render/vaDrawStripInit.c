// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D6D90

#include "metropolis_quadword.h"

typedef unsigned long u64;
typedef unsigned int u32;
typedef float Matrix[16] __attribute__((aligned(16)));
typedef struct {
    char pad[400];
    UyaQuadword a, b;
    char unused[112];
    float scale;
    char gap[20];
    float value, offset;
    int left, right, top, bottom;
} Projection;
extern Projection D_00259980;
extern float D_00249FC0[];
extern int D_002481D8;
extern u32 *D_00249150;
extern float D_001D6D90;
extern unsigned short D_0010F4F0[];
extern char D_0010F500[];
extern u64 D_00241330[];
extern void matrixInitScaled4x4_Metropolis(float, float *);
extern void vecScale_Metropolis(float *, const float *, float);
extern void gfxEmitFrameDmaRefTag_Metropolis(u32, u32);
extern void matrixMultiply4x4_Metropolis(float *, const float *, const float *);
extern void func_004C1848(void);

void vaDrawStripInit_Metropolis(void)
{
    Matrix m;
    u32 *p;
    float *matrix;

    matrixInitScaled4x4_Metropolis(1024.0f, m);
    vecScale_Metropolis(m + 12, D_00249FC0, -1024.0f);
    m[15] = 1.0f;
    if (D_002481D8 != 8) {
        gfxEmitFrameDmaRefTag_Metropolis((u32)D_0010F500, D_0010F4F0[0]);
        D_002481D8 = 8;
    }

    D_00249150[0] = 0x10000000;
    D_00249150[1] = 0;
    D_00249150[2] = 0x11000000;
    D_00249150[3] = 0x01000404;
    p = D_00249150;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0x6c0c43a4;

    /* The two source matrices precede the translation vector. */
    matrix = (float *)(p + 8);
    matrixMultiply4x4_Metropolis(matrix, D_00249FC0 - 64, m);
    matrix[14] += D_001D6D90;
    matrix = (float *)(p + 24);
    matrixMultiply4x4_Metropolis(matrix, D_00249FC0 - 32, m);
    matrix[14] += D_001D6D90;

    p[40] = 0x8000;
    p[41] = 0x303ec000;
    p[42] = 1042;
    ((float *)p)[43] = D_00259980.scale;
    *(UyaQuadword *)(p + 44) = D_00259980.a;
    *(UyaQuadword *)(p + 48) = D_00259980.b;
    ((float *)p)[52] = D_00259980.offset;
    ((float *)p)[53] = D_00259980.value;
    p[54] = 0;
    p[55] = 0;
    p[56] = 0x3000000;
    p[57] = 0x20001d2;
    p[58] = 0x15000000;
    p[59] = 0;

    matrix = (float *)(p + 60);
    *D_00249150 |= (((u32 *)matrix - D_00249150) >> 2) - 1;
    D_00249150 = (u32 *)matrix;

    D_00241330[2] = D_00259980.left | ((u64)D_00259980.right << 16) |
        ((u64)D_00259980.top << 32) | ((u64)D_00259980.bottom << 48);
    D_00241330[4] = D_00259980.left | ((u64)D_00259980.right << 16) |
        ((u64)D_00259980.top << 32) | ((u64)D_00259980.bottom << 48);
    func_004C1848();
}
