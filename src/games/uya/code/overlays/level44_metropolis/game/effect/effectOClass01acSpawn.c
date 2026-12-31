// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DB018 D_001DB01C

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    Vector direction;
    float angleA, angleB, unused;
    int life;
    float velocity;
    int sign;
    float spin, twist;
} State;

typedef struct {
    u8 pad[16];
    Vector pos;
    u8 state, pad1[11];
    float scale;
    u8 opacity, visible;
    u16 range, flags;
    u8 pad2[50];
    State *data;
    u8 pad3[80], mode, pad4[19];
    Vector axis;
    u8 pad5[16];
    float pitch, yaw, roll;
} Effect;

extern float D_001DB018;
extern int D_001DB01C;
extern Effect *vaMobyCreateFunc_Metropolis(int, int);
extern float randomFloatRange_Metropolis(float, float);
extern float randomSignedFloatRange_Metropolis(float, float);
extern int func_19D650(void);
extern float randomAngleRadians_Metropolis(void);
extern int randomIntRangeInclusive_Metropolis(int, int);
extern void vecScale_Metropolis(float *, float *, float);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(Effect *);
extern void mobySetColorRgb_Metropolis(Effect *, int, int, int);

Effect *func_003BCE08(int unused, float *pos, float *direction)
{
    Effect *obj = vaMobyCreateFunc_Metropolis(0x1ac, 128);

    if (obj) {
        State *state;

        obj->opacity = 64;
        obj->range = 32;
        obj->visible = 1;
        obj->flags |= 0x1000;
        obj->state = 0;
        obj->mode = 0;

        state = obj->data;
        *(UyaQuadword *)obj->pos = *(UyaQuadword *)pos;
        obj->pos[2] += randomFloatRange_Metropolis(0.2f, 0.7f);
        obj->pos[0] += direction[0] * 3.0f;
        obj->pos[1] += direction[1] * 3.0f;
        *(UyaQuadword *)state->direction = *(UyaQuadword *)direction;

        obj->yaw = randomSignedFloatRange_Metropolis(0.17453292f, 0.52359879f);
        obj->pitch = randomFloatRange_Metropolis(0.17453292f, 0.78539816f);
        state->twist = randomFloatRange_Metropolis(200.0f, 370.0f) * 0.0174532924f * (1.0f / 60.0f);
        state->sign = -1;
        if (func_19D650() & 1) {
            state->sign = 1;
            obj->yaw = -obj->yaw;
        }

        obj->roll = randomAngleRadians_Metropolis();
        state->spin = -(randomFloatRange_Metropolis(200.0f, 550.0f) * 0.0174532924f * (1.0f / 60.0f));
        state->angleA = randomAngleRadians_Metropolis();
        state->angleB = randomAngleRadians_Metropolis();

        state->life = randomIntRangeInclusive_Metropolis(D_001DB01C * 0.7f, D_001DB01C * 1.2f);
        obj->scale *= D_001DB018;
        state->velocity = randomFloatRange_Metropolis(-1.2f, -0.4f) * (1.0f / 60.0f);

        vecScale_Metropolis(obj->axis, obj->axis, 0.5f);
        mobyRefreshTransformBoundsAndGrid_Metropolis(obj);
        mobySetColorRgb_Metropolis(obj, 144, 144, 0);
    }

    return obj;
}
