// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    float angles[6], height;
    short timer, life;
    float step, fade;
    short count, duration;
    float tick, rate;
    short flash, visible;
    float opacity, pulse;
    int frames;
    float delta;
    char pad[8];
    int mode;
} Data;
typedef struct {
    char pad[16];
    Vector pos;
    unsigned char state, pad1[15], alpha, pad2;
    short distance;
    char pad3[52];
    Data *data;
    char pad4[84];
    Vector axis[3];
} Moby;
extern float D_0024A040[];
extern Moby *vaMobyCreateFunc_Metropolis(int, int);
extern void effectMotionGetMovementAxisVector_Metropolis(float *, float *, int);
extern void vecCross_Metropolis(float *, float *, float *);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern void vecScale_Metropolis(float *, float *, float);
extern float randomAngleRadians_Metropolis(void);
extern int vaCollLineFix_Metropolis(float *, float *, int, int, int);
extern int playerProbeNearestActiveCollisionVolume_Metropolis(float *, int, float);
extern void effectOClass0d4eEmitModeBursts_Metropolis(Moby *, float *, int);

Moby *effectOClass0d4eCreate_Metropolis(void *unused, float *pos, float *axis, int mode, float z)
{
    /* The height survives creation and basis construction. */
    register float height __asm__("$f22") = z;
    Vector direction, offset, point;
    Moby *moby = vaMobyCreateFunc_Metropolis(3406, 128);
    Data *data;

    if (moby) {
        moby->alpha = 255;
        moby->distance = 255;
        moby->state = 0;
        data = moby->data;
        *(UyaQuadword *)moby->pos = *(UyaQuadword *)pos;
        moby->pos[3] = 1.0f;

        effectMotionGetMovementAxisVector_Metropolis(moby->pos, direction, 1);
        *(UyaQuadword *)moby->axis[0] = *(UyaQuadword *)axis;
        vecCross_Metropolis(moby->axis[1], moby->axis[0], direction);
        vecNormalizeToLength_Metropolis(moby->axis[1], moby->axis[1], 1.0f);
        vecCross_Metropolis(moby->axis[2], moby->axis[1], moby->axis[0]);
        moby->axis[0][3] = moby->axis[1][3] = moby->axis[2][3] = 0.0f;
        data->mode = mode;
        vecScale_Metropolis(offset, moby->axis[0], 0.5f);
        {
            UyaQuadword result = loadVector(moby->pos);
            __asm__ ("vadd.xyz %0,%0,%1" : "+j"(result) : "j"(loadVector(offset)));
            storeVector(moby->pos, result);
        }

        if (height != 0.0f && moby->pos[2] - height >= 6.0f)
            height = 0.0f;
        data->height = height;
        data->angles[0] = randomAngleRadians_Metropolis();
        data->angles[1] = randomAngleRadians_Metropolis();
        data->angles[2] = randomAngleRadians_Metropolis();
        data->angles[3] = randomAngleRadians_Metropolis();
        data->angles[4] = randomAngleRadians_Metropolis();
        data->angles[5] = randomAngleRadians_Metropolis();
        data->timer = 20;
        data->life = 60;
        data->step = 1.0f / 20;
        data->fade = 1.0f / 60;
        data->count = 17;
        data->tick = 1.0f / 17;
        data->duration = 40;
        data->rate = 1.0f / 40;

        if (vaCollLineFix_Metropolis(moby->pos, D_0024A040, 18, 0, 0))
            data->visible = 0;
        else {
            data->visible = 16;
            data->opacity = 1.0f / 16;
            *(UyaQuadword *)point = *(UyaQuadword *)moby->pos;
            point[3] = 1.0f;
            if (playerProbeNearestActiveCollisionVolume_Metropolis(point, 0, 128.0f) == 1) {
                data->flash = 4;
                data->pulse = 0.25f;
                data->delta = 1.0f / 15;
                data->frames = 16;
            } else {
                data->flash = 0;
                data->frames = 0;
            }
        }

        effectOClass0d4eEmitModeBursts_Metropolis(moby, direction, mode);
    }
    return moby;
}
