// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef unsigned char u8;
extern u8 *vaMobyCreateFunc_Metropolis(int, int);
extern float randomAngleRadians_Metropolis(void);
extern void soundStopHandlesForOwner_Metropolis(u8 *, int);
extern void n60StormShotProbeCollision_Metropolis(u8 *);

u8 *n60StormShotCreate_Metropolis(int owner, u8 *player, UyaQuadword *pos, UyaQuadword *velocity,
       int arg, int flags, float scale)
{
    register int value __asm__("$18") = arg;
    u8 *obj = vaMobyCreateFunc_Metropolis(0x1095, 128);

    if (obj) {
        u8 *p;

        *(int *)(obj + 184) = owner;
        *(short *)(obj + 50) = 255;
        obj[48] = 255;
        obj[32] = 0;

        p = *(u8 **)(obj + 104);
        *(UyaQuadword *)(obj + 16) = *pos;
        *(UyaQuadword *)p = *velocity;
        *(int *)(p + 28) = value;
        *(float *)(p + 16) = randomAngleRadians_Metropolis();
        *(float *)(p + 24) = scale;
        *(int *)(p + 32) = flags;
        p[44] = 190;
        *(int *)(p + 20) = 0;
        *(int *)(p + 36) = 0;
        *(u8 **)(p + 40) = player;
        p[45] = 0;
        *(UyaQuadword *)(p + 64) = *pos;

        *(int *)(obj + 152) = 0;
        *(unsigned short *)(obj + 52) |= 0x41;
        *(unsigned short *)(obj + 52) &= ~0x1000;
        soundStopHandlesForOwner_Metropolis(obj, 1);
        *(int *)(obj + 144) = *(int *)player;
        n60StormShotProbeCollision_Metropolis(obj);
    }
    return obj;
}
