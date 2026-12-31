// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_joint_offset.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));
typedef int (*GetOwner)(u8 *);

extern float randomFloatRange_Metropolis(float, float);
extern void vecScale_Metropolis(float *, float *, float);
extern float randomAngleRadians_Metropolis(void);
extern void vecRotateAroundAxis_Metropolis(float *, float *, float *, float);
extern int randomIntMod_Metropolis(int);
extern void vaPartType3cSpawnCollisionColorFade_Metropolis(float *, float *, int, int, int, int, int, int, float);

void weaponPickup1af3EmitAttachParticles_Metropolis(u8 *obj, u8 *player)
{
    Vector direction, scaled, rotated;
    register float *velocity __asm__("$20");
    float *pos = (float *)(obj + 16);
    float *axis = (float *)(player + 592);
    int angle;
    int owner;

    /* The EE loads the reference vector with a signed low displacement. */
    {
        unsigned int high;
        register UyaQuadword src __asm__("vf2");
        UyaQuadword offset;

        __asm__ ("lui %0,%%hi(%1)" : "=r"(high) : "i"(D_00249FC0));
        __asm__ ("lqc2 %0,%%lo(%1)(%2)" : "=j"(src) : "i"(D_00249FC0), "r"(high));
        offset = loadVector(pos);
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(src) : "j"(offset));
        storeVector(direction, src);
    }

    vecScale_Metropolis(scaled, axis, randomFloatRange_Metropolis(0.016666668f, 0.033333335f));
    velocity = rotated;
    vecRotateAroundAxis_Metropolis(velocity, scaled, direction, randomAngleRadians_Metropolis());

    angle = (u8)randomIntMod_Metropolis(255);
    owner = (*(GetOwner **)(player + 20))[4](player);
    vaPartType3cSpawnCollisionColorFade_Metropolis(pos, velocity, 0x50804040, 60, angle, 1, 64, owner, 0.4f);

    angle = (u8)randomIntMod_Metropolis(255);
    owner = (*(GetOwner **)(player + 20))[4](player);
    vaPartType3cSpawnCollisionColorFade_Metropolis(pos, velocity, 0x407f7f7f, 60, angle, 1, 64, owner, 0.2f);
}
