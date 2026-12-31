// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef struct {
    float velocity[4], hit[4];
    float distance;
    int timer;
    float step, pad;
    int collided;
    float scale;
    int a, b, player, flags;
} Child;
extern u8 *vaMobyCreateFunc_Metropolis(int, int);

u8 *weaponRewardCreateChildEffect1b35_Metropolis(
    float *pos, float *velocity, u8 *owner, int a, int b, int player, int flags, float distance, float scale)
{
    u8 *obj = vaMobyCreateFunc_Metropolis(0x1b35, 128);

    if (obj) {
        Child *p;

        obj[48] = 255;
        *(u16 *)(obj + 52) |= 0x41;
        *(u16 *)(obj + 50) = 255;
        obj[49] = 1;
        *(u8 **)(obj + 184) = owner;
        obj[32] = 0;

        p = *(Child **)(obj + 104);
        *(UyaQuadword *)(obj + 16) = *(UyaQuadword *)pos;
        p->player = player;
        p->flags = flags;
        p->timer = 20;
        p->step = .05f;
        p->distance = distance;
        *(UyaQuadword *)p->velocity = *(UyaQuadword *)velocity;
        p->b = b;
        clearQuadword(p->hit);
        p->scale = scale;
        p->a = a;
        p->collided = 0;
    }
    return obj;
}
