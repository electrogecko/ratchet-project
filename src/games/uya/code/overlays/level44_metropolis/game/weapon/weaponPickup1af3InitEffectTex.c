// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    float height, pad[2], spin;
    Vector center;
    u8 spare[35], mode;
} Pickup;

typedef struct Moby {
    u8 pad[16];
    Vector pos;
    u8 state, pad2[71];
    Pickup *pickup;
    u8 pad3[76];
    struct Moby *owner;
    u8 pad4[36];
    Vector axis;
} Moby;

typedef struct {
    Vector corners[4];
    unsigned color[4];
    u8 pad[32];
    unsigned long zero, texture, filter, blend;
    Vector front, side, up;
} Quad;

extern Vector D_00249FC0;
extern unsigned long vaGetEffectTex_Metropolis(int);
extern void vaVU0_addGSRegister_Metropolis(int, unsigned long);
extern void effectMotionOffsetAlongAxis_Metropolis(float *, float *, float *, float);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern void vecCross_Metropolis(float *, float *, float *);
extern float randomFloatRange_Metropolis(float, float);
extern float angleAddWrapPi_Metropolis(float, float);
extern void vaDrawBillboardQuad_Metropolis(float *, int, unsigned, int, float, float, float);

void weaponPickup1af3InitEffectTex_Metropolis(Moby *obj)
{
    Pickup *data;
    Quad q;
    Vector point, delta;
    unsigned color;
    register float *front __asm__("$17");

    /* Retail reads the pickup pointer in the object-null branch delay slot. */
    data = *(Pickup **)((unsigned)obj + 104);
    if (!obj || !data)
        return;

    q.texture = vaGetEffectTex_Metropolis(21);
    q.filter = 0xff9000000260UL;
    q.blend = 0x1000000044UL;
    q.zero = 0;
    vaVU0_addGSRegister_Metropolis(71, 0x53001);

    if (obj->state == 1) {
        *(UyaQuadword *)obj->pos = *(UyaQuadword *)obj->owner->pos;
        *(UyaQuadword *)data->center = *(UyaQuadword *)obj->owner->pos;
        effectMotionOffsetAlongAxis_Metropolis(obj->pos, data->center, data->center, -0.5f);
    }

    front = q.front;
    point[0] = obj->pos[0];
    point[1] = obj->pos[1];
    point[2] = obj->pos[2];
    effectMotionOffsetAlongAxis_Metropolis(obj->pos, point, point, -0.5f - data->height);
    point[3] = 1.0f;
    {
        UyaQuadword current = loadVector(point);
        UyaQuadword view;

        /* Keep the camera load relative to its high address half. */
        __asm__ ("lqc2 %0,%1" : "=j"(view) : "m"(D_00249FC0[0]));
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(view) : "j"(current));
        storeVector(delta, view);
    }
    vecNormalizeToLength_Metropolis(front, delta, 1.0f);
    vecCross_Metropolis(q.side, front, obj->owner->axis);
    vecNormalizeToLength_Metropolis(q.side, q.side, 1.0f);
    vecCross_Metropolis(q.up, q.side, front);

    color = data->mode ? 0x50804080 : 0x50804040;
    q.color[0] = q.color[1] = q.color[2] = q.color[3] = color;

    data->spin = angleAddWrapPi_Metropolis(data->spin,
        randomFloatRange_Metropolis(-0.15f, -0.3f) * 0.0174532924f);
    vaDrawBillboardQuad_Metropolis(data->center, 67, 0x4fff4040, 1, 0.4f, 0.0f, data->spin);
    vaVU0_addGSRegister_Metropolis(71, 0x5360b);
}
