// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef float Vec[4] __attribute__((aligned(16)));
typedef struct { Vec points[9]; } Strip;
typedef struct {
    UyaQuadword first, second;
    Vec centers[4];
    Strip strips[8];
    int variant[4];
    float rate[4], uv[4];
    float opacity;
    int active, phase;
    float velocity;
    int timer;
    int tail[3];
} Slot;
extern void func_003C5080(Strip *);
extern float randomFloatRange_Metropolis(float, float);
extern int func_19D650(void);

void lavaGunActivateGroundFlameSlot_Metropolis(u8 *obj, float *point, UyaQuadword *first, UyaQuadword *second)
{
    u8 *state = *(u8 **)(obj + 104);
    int i, j;

    for (i = 0; i < 10; i++) {
        Slot *slot = (Slot *)(i * sizeof(Slot) + *(unsigned int *)(state + 96));
        if (slot->active)
            continue;

        for (j = 0; j < 2; j++) {
            register float scale __asm__("$f0");

            func_003C5080(&slot->strips[j + 4]);
            func_003C5080(&slot->strips[j]);
            scale = randomFloatRange_Metropolis(0.3f, 0.5f);
            slot->strips[j].points[0][1] *= scale;
            slot->strips[j].points[1][1] *= scale;
            slot->strips[j].points[2][1] *= scale;
            slot->strips[j].points[3][1] *= scale;
            scale = randomFloatRange_Metropolis(0.9f, 1.0f);
            slot->strips[j].points[1][2] *= scale;
            slot->strips[j].points[3][2] *= scale;
            slot->strips[j].points[1][1] *= 0.4f;
            slot->strips[j].points[3][1] *= 0.4f;

            slot->centers[j][0] = point[0] + randomFloatRange_Metropolis(-0.1f, 0.1f);
            slot->centers[j][1] = point[1] + randomFloatRange_Metropolis(-0.1f, 0.1f);
            slot->centers[j][2] = point[2];
            slot->centers[j][3] = 1.0f;
            slot->rate[j] = randomFloatRange_Metropolis(-0.02f, -0.01f);
            slot->uv[j] = randomFloatRange_Metropolis(-7.99f, 0.0f);
            slot->variant[j] = func_19D650() % 2;
        }

        slot->opacity = 0.0f;
        slot->active = 1;
        slot->phase = 0;
        slot->velocity = 0.0f;
        slot->second = *second;
        slot->first = *first;
        break;
    }
}
