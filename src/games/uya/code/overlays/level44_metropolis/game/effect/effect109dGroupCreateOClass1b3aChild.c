// shelf-compile-profile: g8_opt_stack_fpu2_eeas_loop6_g8
// shelf-hoist-only: D_001DC210

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef unsigned short u16;
extern u8 *vaMobyCreateFunc_Metropolis(int, int);
extern float randomAngleRadians_Metropolis(void);
extern int D_001DC210;
extern short D_249A50[4], D_249A40[4];

u8 *effect109dGroupCreateOClass1b3aChild_Metropolis(
    float *pos, int owner, int unused, float *dir, int color, float scale)
{
    u8 *child = vaMobyCreateFunc_Metropolis(0x1b3a, 128);

    if (child) {
        u8 *p;
        int i, life;
        register int group __asm__("$4") = 255;
        register int mask __asm__("$3") = 255;

        *(u16 *)(child + 50) = group;
        child[48] = mask;
        child[49] = 1;
        child[32] = 0;
        *(int *)(child + 184) = owner;
        p = *(u8 **)(child + 104);
        *(UyaQuadword *)(p + 48) = *(UyaQuadword *)dir;
        *(UyaQuadword *)(child + 16) = *(UyaQuadword *)pos;

        life = D_001DC210;
        *(int *)(p + 28) = color;
        *(int *)(p + 16) = life;
        *(float *)(p + 20) = 1.f / life;
        *(float *)(child + 240) = randomAngleRadians_Metropolis();
        *(float *)(child + 244) = randomAngleRadians_Metropolis();
        *(float *)(child + 248) = randomAngleRadians_Metropolis();
        *(float *)p = randomAngleRadians_Metropolis();
        *(float *)(p + 4) = randomAngleRadians_Metropolis();
        *(float *)(p + 8) = randomAngleRadians_Metropolis();
        *(int *)(child + 184) = owner;
        *(float *)(p + 12) = scale;

        for (i = 0; i < 3; i++) {
            D_249A40[i] = -1;
            D_249A50[i] = 24;
        }
        child[32] = 0;
    }
    return child;
}
