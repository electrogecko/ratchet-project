// shelf-compile-profile: g8_quadframe_eeas_loop6_g0

#include "metropolis_quadword.h"

extern float vaFastCosf_Metropolis(float angle);
extern float vaFastSinf_Metropolis(float angle);
extern float vaFastArcTan_Metropolis(float x, float y);
extern void func_00476590(void *target, void *params);

typedef struct {
    float velocity[4];
    unsigned char *owner;
    unsigned mask;
    unsigned char mode;
    unsigned char flags;
    unsigned short objectId;
    float strength;
    unsigned secondaryMask;
    float field24; /* Retail passes this slot through without initializing it. */
    int value;
} EmitParams;

void effectEmitTowardMobyTargetList_Metropolis(
    unsigned char *owner, const UyaQuadword *origin, unsigned char **targets, int count,
    unsigned char *skip, unsigned mask, int mode, int flags, int value,
    float strength, float speed, float rise)
{
    float point[4] __attribute__((aligned(16)));
    EmitParams params;
    const float *src = point;
    float angle;
    int i;

    *(UyaQuadword *)point = *origin;
    for (i = 0; i < count; i++) {
        unsigned char *target = targets[i];

        if (target == skip)
            continue;

        params.owner = owner;
        params.objectId = *(unsigned short *)(owner + 0xAA);
        params.mask = mask;
        params.strength = strength;
        params.secondaryMask = mask;
        params.mode = mode;
        params.flags = flags;
        params.value = value;

        angle = vaFastArcTan_Metropolis(*(float *)(target + 0x10) - src[0],
            *(float *)(target + 0x14) - src[1]);
        params.velocity[0] = vaFastCosf_Metropolis(angle) * speed;
        params.velocity[1] = vaFastSinf_Metropolis(angle) * speed;
        params.velocity[2] = rise;
        params.velocity[3] = 5627.9248f;
        func_00476590(targets[i], &params);
    }
}
