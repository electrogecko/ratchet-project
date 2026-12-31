// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef unsigned char u8;
extern void hovershipUpdateFlightControl_Metropolis(u8 *);
extern void hovershipUpdateChildActivity_Metropolis(u8 *);
extern float vecLength_Metropolis(float *);
extern void vehicleChildCheckDeathBarrier_Metropolis(u8 *, float);

#define PILOT (*(u8 **)(vehicle + 728))
#define GUNNER (*(u8 **)(vehicle + 732))

void hovershipChildUpdate_Metropolis(u8 *obj)
{
    u8 *p = *(u8 **)(obj + 104);
    u8 *vehicle = *(u8 **)(p + 900);
    u8 *pilot = PILOT;

    if (pilot && (pilot[6676] || (*(u8 **)(pilot + 9560) && (*(int *)(*(u8 **)(pilot + 9560) + 428) & 4))))
        hovershipUpdateFlightControl_Metropolis(obj);
    else
        hovershipUpdateChildActivity_Metropolis(obj);

    *(UyaQuadword *)(vehicle + 624) = *(UyaQuadword *)(p + 656);
    *(float *)(vehicle + 784) = vecLength_Metropolis((float *)(vehicle + 624));
    vehicleChildCheckDeathBarrier_Metropolis(vehicle, 50.0f);

    if (PILOT) {
        *(UyaQuadword *)(*(u8 **)(PILOT + 9508) + 16) = *(UyaQuadword *)(obj + 16);
        *(UyaQuadword *)(*(u8 **)(PILOT + 9508) + 240) = *(UyaQuadword *)(obj + 240);
    }
    if (GUNNER) {
        *(UyaQuadword *)(*(u8 **)(GUNNER + 9508) + 16) = *(UyaQuadword *)(obj + 16);
        *(UyaQuadword *)(*(u8 **)(GUNNER + 9508) + 240) = *(UyaQuadword *)(obj + 240);
    }

    if (*(int *)(vehicle + 760) & 4) {
        if (PILOT && PILOT[6676]) {
            *(float *)(PILOT + 9528) = *(float *)(obj + 16);
            *(float *)(PILOT + 9532) = *(float *)(obj + 20);
            *(float *)(PILOT + 9536) = *(float *)(obj + 24);
        }
        if (GUNNER && GUNNER[6676]) {
            *(float *)(GUNNER + 9528) = *(float *)(obj + 16);
            *(float *)(GUNNER + 9532) = *(float *)(obj + 20);
            *(float *)(GUNNER + 9536) = *(float *)(obj + 24);
        }
        *(UyaQuadword *)(vehicle + 560) = *(UyaQuadword *)(obj + 16);
        *(UyaQuadword *)(vehicle + 576) = *(UyaQuadword *)(obj + 240);
    }
    *(UyaQuadword *)(vehicle + 592) = *(UyaQuadword *)(obj + 16);
    *(UyaQuadword *)(vehicle + 608) = *(UyaQuadword *)(obj + 240);
}

#undef PILOT
#undef GUNNER
