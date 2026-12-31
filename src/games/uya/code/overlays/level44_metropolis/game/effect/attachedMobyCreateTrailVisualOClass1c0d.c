// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef unsigned short u16;
extern u8 *vaMobyCreateFunc_Metropolis(int, int);
extern void mobySetStateAndRememberPrevious_Metropolis(u8 *, int, int);
extern float collSampleRaisedPointLineHit_Metropolis(float *, int, int, float);
extern int randomIntMod_Metropolis(int);
extern void attachedMobyTrail1c0dFillSegment_Metropolis(u8 *, int, float *, float *, float, float, float, float, float);
extern float randomFloatRange_Metropolis(float, float);

u8 *attachedMobyCreateTrailVisualOClass1c0d_Metropolis(u8 *parent, float *pos, int count, int type, int start, int end, u8 variant,
        float rotation, float size, float speed, float scale, float range)
{
    u8 *obj = vaMobyCreateFunc_Metropolis(0x1c0d, 1008);

    if (obj) {
        u8 *p = *(u8 **)(obj + 104);
        int i;

        obj[48] = parent[48];
        *(u16 *)(obj + 50) = parent[48];
        *(UyaQuadword *)(obj + 16) = *(UyaQuadword *)pos;
        mobySetStateAndRememberPrevious_Metropolis(obj, 0, -1);

        p[977] = variant;
        p[976] = type;
        p[978] = count;
        *(float *)(p + 980) = collSampleRaisedPointLineHit_Metropolis(pos, 0, 0, .5f) + .1f;
        if (p[976] == 1)
            *(int *)(p + 1004) = randomIntMod_Metropolis(2) ? 0x7f205050 : 0x7f50a0a0;

        for (i = 0; i < count && i < 10; i++)
            attachedMobyTrail1c0dFillSegment_Metropolis(
                obj, i, pos, (float *)(parent + 192), scale, range, rotation, size, speed);

        if (!type) {
            obj[35] = 127;
            obj[49] = 1;
            *(u16 *)(obj + 52) &= ~1;
            *(u16 *)(obj + 124) = (1 << randomIntMod_Metropolis(4)) + 0x8000;
        } else {
            obj[49] = 0;
            *(u16 *)(obj + 52) |= 1;
            *(u16 *)(p + 964) = start;
            *(u16 *)(p + 966) = end;
            *(float *)(p + 984) = randomFloatRange_Metropolis(.06f, .1f) * scale;
            *(float *)(p + 988) = randomFloatRange_Metropolis(.06f, .1f) * scale;
        }
    }
    return obj;
}
