// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef float Vec[4] __attribute__((aligned(16)));
extern u8 *vaMobyCreateFunc_Metropolis(int, int);
extern float randomFloatRange_Metropolis(float, float);
extern void mobySetColorRgb_Metropolis(u8 *, int, int, int);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(u8 *);

u8 *effectOClass0070Create_Metropolis(int owner, float *position, float *velocity, int life, u8 red, u8 green, u8 blue, u8 alpha, float scale)
{
    Vec rotation, work;
    u8 *obj = vaMobyCreateFunc_Metropolis(112, 128);

    if (obj) {
        u8 *p = *(u8 **)(obj + 104);

        *(UyaQuadword *)work = 0;
        work[0] = randomFloatRange_Metropolis(-3.14159265f, 3.14159265f);
        work[1] = randomFloatRange_Metropolis(-3.14159265f, 3.14159265f);
        work[2] = randomFloatRange_Metropolis(-3.14159265f, 3.14159265f);
        *(UyaQuadword *)rotation = *(UyaQuadword *)work;

        obj[32] = 0;
        obj[35] = alpha;
        obj[48] = 255;
        *(short *)(obj + 50) = 511;
        obj[49] = 1;
        mobySetColorRgb_Metropolis(obj, red, green, blue);
        *(float *)(p + 24) = *(float *)(obj + 44) * scale;
        *(float *)(obj + 44) = 0.0f;
        *(int *)(p + 16) = owner;
        *(UyaQuadword *)(obj + 16) = *(UyaQuadword *)position;
        *(UyaQuadword *)p = *(UyaQuadword *)velocity;
        *(UyaQuadword *)(obj + 240) = *(UyaQuadword *)rotation;

        /* The initial scale uses the signed, narrowed countdown. */
        *(int *)(p + 20) = life;
        *(short *)(p + 28) = *(int *)(p + 20) - 4;
        *(float *)(obj + 44) = (life - *(short *)(p + 28)) * *(float *)(p + 24) / life;
        *(short *)(p + 30) = alpha;
        mobyRefreshTransformBoundsAndGrid_Metropolis(obj);
    }
    return obj;
}
