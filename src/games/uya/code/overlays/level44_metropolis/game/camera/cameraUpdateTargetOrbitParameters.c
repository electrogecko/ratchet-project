// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    char pad[16];
    Vector pos;
    unsigned char state, group;
    char skip[136];
    short oclass;
    char tail[68];
    Vector angles;
} Moby;
typedef struct {
    char pad[48];
    Vector forward;
    int active;
    Moby *object;
    char skip[4];
    float offset;
} Track;
typedef struct { float range, pad[3], height; } Params;
typedef struct { float yaw, rate; } Spring;
typedef struct {
    char pad[30];
    short timer;
    char skip[32];
    Track track;
    char gap[16];
    Params params;
    float unused;
    Spring spring;
} State;
typedef struct {
    char pad[48];
    Vector pos;
    char skip[48];
    State *state;
    char gap[32];
    int index;
} Camera;
typedef struct {
    char pad[64];
    Vector pos;
    char unused[8];
    float yaw;
    char gap[164];
    int mode;
    char skip[52];
    Moby *target;
    int other;
    float maxHeight;
} Focus;
typedef struct {
    char pad[80];
    Camera *camera;
    char skip[252];
    Focus focus;
    char tail[448];
} View;
extern View D_0024A040[];
extern int D_0024145C;
extern short *D_0028EAA0[];
extern Moby *D_002485DC;
extern void dampFloatTowardTarget_Metropolis(float *, float, float);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern float vaFastCosf_Metropolis(float);
extern float vaFastSinf_Metropolis(float);
extern float vecDot3_Metropolis(float *, float *);
extern float vecLength_Metropolis(float *);
extern float vaFastArcTan_Metropolis(float, float);
extern float cameraEaseAngleSpring_Metropolis(float, float, float *, float, float, float);
extern int vaFastDecTimeShort_Metropolis(short *);

void cameraUpdateTargetOrbitParameters_Metropolis(Camera *cam)
{
    Vector point, delta, dir, facing;
    State *p = cam->state;
    Params *params = &p->params;
    Track *track = &p->track;
    View *view = &D_0024A040[cam->index];
    Focus *focus = &view->focus;
    Spring *s = &p->spring;
    float range, height;

    if (focus->target && focus->mode == 43) {
        float z = focus->target->pos[2] - focus->pos[2];
        if (z > focus->maxHeight)
            z = focus->maxHeight;
        else if (z < 0.f)
            z = 0.f;
        z /= focus->maxHeight;
        height = z + z;
        range = z + 3.65f;
    } else {
        range = 4.64f;
        height = 2.f;
    }

    dampFloatTowardTarget_Metropolis(&view->camera->state->params.range, range, 0.13333334f);
    dampFloatTowardTarget_Metropolis(&view->camera->state->params.height, height, 0.06666667f);
    dampFloatTowardTarget_Metropolis(&view->camera->state->track.offset, height - 0.5f, 0.13333334f);

    if (focus->mode == 43) {
        if ((D_0024145C != 14 && D_0024145C != 7 && D_0024145C != 9) ||
                (focus->target && focus->target->group == 255))
            s->yaw = cameraEaseAngleSpring_Metropolis(s->yaw, focus->yaw, &s->rate, 0.00125f, 0.175f, 0.f);
        else {
            Moby *target = focus->target;
            /* Retail reads group even on the null target branch (address 0x21). */
            short *list = D_0028EAA0[target->group];
            Moby *best = 0;
            float score = 1000.f;

            if (list) {
                do {
                    Moby *m = &D_002485DC[*list & 0x7fff];
                    if (m == target)
                        continue;
                    if (m->oclass == 803 || m->oclass == 758 || m->oclass == 6596) {
                        float dot;
                        storeLoadedDifferenceXYZ(delta, m->pos, target->pos);
                        vecNormalizeToLength_Metropolis(dir, delta, 1.f);
                        facing[0] = vaFastCosf_Metropolis(focus->yaw);
                        facing[1] = vaFastSinf_Metropolis(focus->yaw);
                        facing[2] = 0.f;
                        dot = vecDot3_Metropolis(dir, facing);
                        if (dot > 0.f) {
                            /* Favor nearby candidates ahead of the camera. */
                            float value = vecLength_Metropolis(delta) - dot * 10.f;
                            if (value < score) {
                                best = m;
                                score = value;
                            }
                        }
                    }
                } while (*list++ >= 0);
            }

            if (best) {
                storeLoadedDifferenceXYZ(delta, best->pos, target->pos);
                s->yaw = cameraEaseAngleSpring_Metropolis(s->yaw,
                    vaFastArcTan_Metropolis(delta[0], delta[1]), &s->rate, 0.00125f, 0.175f, 0.f);
            } else if (track->active == 1)
                s->yaw = cameraEaseAngleSpring_Metropolis(s->yaw, track->object->angles[2],
                    &s->rate, 0.00125f, 0.175f, 0.f);
            else
                s->yaw = cameraEaseAngleSpring_Metropolis(s->yaw, focus->yaw, &s->rate, 0.00125f, 0.175f, 0.f);
        }
    } else if (focus->mode == 36) {
        if (track->active == 1)
            s->yaw = cameraEaseAngleSpring_Metropolis(s->yaw, track->object->angles[2],
                    &s->rate, 0.00125f, 0.175f, 0.f);
        else
            s->yaw = cameraEaseAngleSpring_Metropolis(s->yaw, focus->yaw, &s->rate, 0.00125f, 0.175f, 0.f);
    }

    track->forward[0] = vaFastCosf_Metropolis(s->yaw);
    track->forward[1] = vaFastSinf_Metropolis(s->yaw);
    track->forward[2] = 0;
    track->forward[3] = track->forward[2];
    vecNormalizeToLength_Metropolis(point, track->forward, -params->range);
    point[2] += params->height;
    storeLoadedSumXYZ(point, point, focus->pos);

    /* The timer branch stores the same position on both paths. */
    if (vaFastDecTimeShort_Metropolis(&p->timer))
        *(UyaQuadword *)cam->pos = *(UyaQuadword *)point;
    else
        *(UyaQuadword *)cam->pos = *(UyaQuadword *)point;
}
