// shelf-compile-profile: g8_quadframe_ps2eeas

#include "metropolis_quadword.h"

typedef unsigned char u8;
extern u8 *vaMobyCreateFunc_Metropolis(int, int);
extern void memCopy_Metropolis(void *, const void *, int);
extern void mobySetColorRgb_Metropolis(u8 *, int, int, int);
extern float randomFloatRange_Metropolis(float, float);
extern int randomIntMod_Metropolis(int);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(u8 *);

u8 *sharedParticle1a50Create_Metropolis(UyaQuadword *pos, UyaQuadword *velocity, int duration, int mode,
    int arg, int owner, int *colors, int flags, short first, short last, float scale, float endScale)
{
    u8 *obj = vaMobyCreateFunc_Metropolis(0x1a50, 128);

    if (obj) {
        u8 *p = *(u8 **)(obj + 104);

        obj[48] = 255;
        *(short *)(obj + 50) = 255;
        obj[49] = 1;
        obj[35] = 128;
        *(int *)(p + 52) = arg;
        *(int *)(p + 56) = flags;
        *(float *)(obj + 44) *= scale;
        *(short *)(p + 60) = first;
        *(short *)(p + 62) = last;

        if (colors) {
            memCopy_Metropolis(p + 32, colors, 16);
        } else {
            *(int *)(p + 32) = 0x2fffffff;
            *(int *)(p + 36) = 0x2f808080;
            *(int *)(p + 40) = 0x2fc0c0c0;
            *(int *)(p + 44) = 0x2f404040;
        }

        mobySetColorRgb_Metropolis(obj, 127, 127, 127);
        *(UyaQuadword *)(obj + 16) = *pos;
        *(UyaQuadword *)p = *velocity;
        *(float *)(p + 16) = randomFloatRange_Metropolis(0.104719765f, 0.20943953f);
        *(float *)(p + 20) = randomFloatRange_Metropolis(0.104719765f, 0.20943953f);

        *(short *)(p + 26) = *(short *)(p + 24) = duration;
        *(int *)(p + 48) = mode;
        if (mode == 3)
            *(int *)(p + 48) = randomIntMod_Metropolis(3);
        *(short *)(p + 28) = (int)(*(float *)(obj + 44) * 128.0f);
        *(short *)(p + 30) = (int)(endScale * 128.0f);
        *(int *)(obj + 120) = owner;
        mobyRefreshTransformBoundsAndGrid_Metropolis(obj);
    }
    return obj;
}
