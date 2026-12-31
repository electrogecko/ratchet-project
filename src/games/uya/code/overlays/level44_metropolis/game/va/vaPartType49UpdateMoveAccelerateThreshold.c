// shelf-compile-profile: g8_opt_stack_vu0_nosplit_ps2eeas

#include "metropolis_vector.h"

extern float D_00248830[];
extern void vaDeletePart_Metropolis(unsigned char *part);

void vaPartType49UpdateMoveAccelerateThreshold_Metropolis(unsigned char *part)
{
    float *position = (float *)(part + 16);
    float *velocity = (float *)(part + 32);
    float delta[4] __attribute__((aligned(16)));

    float threshold = velocity[3];

    if (position[2] < threshold) {
        vaDeletePart_Metropolis(part);
        return;
    }

    /* Save the movement vector before reusing its storage for acceleration. */
    *(UyaQuadword *)delta = *(UyaQuadword *)velocity;
    delta[3] = 0.0f;
    {
        register UyaQuadword pos __asm__("vf2") = loadVector(position);
        register UyaQuadword movement __asm__("vf1") = loadVector(delta);

        delta[2] = -0.000138888892252f;
        __asm__ volatile ("vadd.xyz %0,%0,%1" : "+j"(pos) : "j"(movement));
        __asm__ volatile ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)position) : "j"(pos));
    }

    delta[0] = 0.0f;
    {
        register UyaQuadword drift __asm__("vf2");
        register UyaQuadword pos __asm__("vf1");
        __asm__ volatile ("lqc2 %0,%1" : "=j"(drift) : "i"(D_00248830));
        __asm__ volatile ("lqc2 %0,%1" : "=j"(pos) : "m"(*(UyaQuadword *)position));
        delta[1] = 0.0f;
        __asm__ volatile ("vadd.xyz %0,%0,%1" : "+j"(pos) : "j"(drift));
        __asm__ volatile ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)position) : "j"(pos));
    }

    delta[3] = 0.0f;
    {
        UyaQuadword speed, acceleration;
        __asm__ ("lqc2 %0,%2\n\tlqc2 %1,%3" : "=j"(speed), "=j"(acceleration)
                 : "m"(*(UyaQuadword *)velocity), "m"(*(UyaQuadword *)delta));
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(acceleration) : "j"(speed));
        storeVector(velocity, acceleration);
    }

    /* The threshold follows the shared vertical displacement. */
    velocity[3] = threshold + D_00248830[2];
}
