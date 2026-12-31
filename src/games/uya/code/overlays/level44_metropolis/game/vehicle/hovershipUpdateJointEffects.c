// shelf-compile-profile: g16_opt_stack_vu0_fpu1_ps2eeas_g8
// shelf-hoist-only: D_001DB900 D_001DB904 D_001DB908 D_001DB90C D_001DB910 D_001DB8D0

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

typedef struct { u8 pad[784]; float speed; } Vehicle;

typedef struct {
    u8 pad[708];
    float angle, pitch;
    u8 pad1[184];
    Vehicle *vehicle;
} State;

typedef struct {
    u8 pad[104];
    State *state;
    u8 pad1[136];
    float yaw;
} Moby;

extern u8 D_001DB8D0, D_00247170, D_00247180;
extern float D_001DB900, D_001DB904, D_001DB908, D_001DB90C, D_001DB910;
extern float angleSubWrapPi_Metropolis(float, float);
extern void mobyGetJointWorldPosition_Metropolis(Moby *, int, float *);
extern void func_0047B998(float *, float);
extern float randomFloatRange_Metropolis(float, float);
extern void vecFromSphericalAngles_Metropolis(float *, float, float, float);
extern u8 *vaPartType4aSpawnScaleFromSource_Metropolis(Moby *, float *, float *, u8 *, int);
extern void vecScale_Metropolis(float *, float *, float);

void hovershipUpdateJointEffects_Metropolis(Moby *owner)
{
    register Moby *obj __asm__("$17") = owner;
    State *p = obj->state;
    float yaw = angleSubWrapPi_Metropolis(obj->yaw, p->angle);
    float pitch = p->pitch;
    Vector velocity, joint, a, b, c;
    float scale;
    int i;
    register int offset __asm__("$21");

    *(UyaQuadword *)velocity = 0;
    scale = p->vehicle->speed / 0.400000036f;
    if (scale > 1.0f)
        scale = 1.0f;
    else if (scale < 0.5f)
        scale = 0.5f;

    i = 0;
    {
        register float *jointPos __asm__("$22") = joint;
        register u8 *secondFrame __asm__("$30") = &D_00247170;
        register u8 *thirdFrame __asm__("$23") = &D_00247180;
        register float *firstPos __asm__("$20") = a;
        register float *secondPos __asm__("$19") = b;
        register float *thirdPos __asm__("$18") = c;
        offset = 0;

        for (; i < 2; ++i) {
            int index = 7;
            register u8 *firstFrame __asm__("$2");

            /* Both joints use the same three frames with a zero byte offset. */
            __asm__ ("" : "+r"(offset));
            if (!i)
                index = 6;
            mobyGetJointWorldPosition_Metropolis(obj, index, jointPos);
            joint[3] = 0.0f;
            *(UyaQuadword *)a = *(UyaQuadword *)joint;
            *(UyaQuadword *)b = *(UyaQuadword *)joint;
            *(UyaQuadword *)c = *(UyaQuadword *)joint;

            func_0047B998(firstPos, D_001DB900);
            func_0047B998(secondPos, D_001DB900);
            func_0047B998(thirdPos, D_001DB900);

            vecFromSphericalAngles_Metropolis(velocity,
                -(randomFloatRange_Metropolis(D_001DB904, D_001DB908) * (1.0f / 60.0f)) * scale, pitch, yaw);
            firstFrame = &D_001DB8D0;
            vaPartType4aSpawnScaleFromSource_Metropolis(obj, firstPos, velocity,
                (u8 *)(offset + (unsigned)firstFrame), 1);
            vecScale_Metropolis(velocity, velocity, randomFloatRange_Metropolis(D_001DB90C, D_001DB910));
            vaPartType4aSpawnScaleFromSource_Metropolis(obj, secondPos, velocity,
                (u8 *)(offset + (unsigned)secondFrame), 1);
            vecScale_Metropolis(velocity, velocity, randomFloatRange_Metropolis(D_001DB90C, D_001DB910));
            vaPartType4aSpawnScaleFromSource_Metropolis(obj, thirdPos, velocity,
                (u8 *)(offset + (unsigned)thirdFrame), 1);
        }
    }
}
