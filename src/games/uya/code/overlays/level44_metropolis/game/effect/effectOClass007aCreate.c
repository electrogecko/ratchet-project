// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef unsigned char u8;
extern u8 *vaMobyCreateFunc_Metropolis(int, int);
extern void mobySetColorRgb_Metropolis(u8 *, int, int, int);
extern float randomFloatRange_Metropolis(float, float);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(u8 *);

u8 *effectOClass007aCreate_Metropolis(float *position, float *velocity, int life, int mode, int index, int owner)
{
    u8 *obj = vaMobyCreateFunc_Metropolis(122, 128);

    if (obj) {
        u8 *p = *(u8 **)(obj + 104);

        obj[48] = 255;
        *(short *)(obj + 50) = 255;
        obj[49] = 1;
        obj[35] = 128;
        *(int *)(p + 36) = owner;
        mobySetColorRgb_Metropolis(obj, 127, 127, 127);
        *(UyaQuadword *)(obj + 16) = *(UyaQuadword *)position;
        *(UyaQuadword *)p = *(UyaQuadword *)velocity;
        *(float *)(p + 16) = randomFloatRange_Metropolis(0.104719765f, 0.20943953f);
        *(float *)(p + 20) = randomFloatRange_Metropolis(0.104719765f, 0.20943953f);
        *(short *)(p + 24) = life;
        *(short *)(p + 26) = life;

        /* Mode two uses the mode-one flag and sets an extra field. */
        if (mode == 2) {
            mode = 1;
            *(int *)(p + 32) = mode;
        }
        if (!mode)
            *(float *)(obj + 44) *= randomFloatRange_Metropolis(0.5f, 0.75f);
        *(float *)(p + 28) = *(float *)(obj + 44);
        obj[188] = mode | (index << 1);
        mobyRefreshTransformBoundsAndGrid_Metropolis(obj);
    }
    return obj;
}
