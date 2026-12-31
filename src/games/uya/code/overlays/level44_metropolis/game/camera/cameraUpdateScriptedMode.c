// shelf-compile-profile: g8_opt_stack_vu0_fpu2_cvtsrc_ps2eeas

#include "metropolis_quadword.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    float rate[3], pad, a, b, c;
    short active;
} Position;
typedef struct {
    float rate[3], pad[5], a, b, c;
    short active;
} Rotation;
typedef struct { Vector pos, angles; } Pose;
typedef struct {
    int timer, duration;
    float target[3], pad[2], values[3], gap[2];
    Vector center;
    float unused, start, end;
} Blend;
typedef struct {
    Position position;
    char pad[16];
    Rotation rotation;
    char gap[32];
    Pose pose;
    char tail[64];
    Blend blend;
} State;
typedef struct {
    Vector matrix[3], pos, angles;
    char pad[32];
    State *state;
    char gap[16];
    short id;
    char skip[2];
    unsigned char mode;
    char tail[11];
    int index;
} Camera;
typedef struct { char pad[64]; Vector point; char gap[1040]; } View;
extern View D_0024A190[];
typedef struct { char pad[32]; unsigned char show; } Script;
extern struct { char pad[28]; Script *script; } *D_00247ED0;
extern void func_00431A90(void);
extern int vaFastDecTimeInt_Metropolis(int *);
extern void vecBlendByCosine_Metropolis(float *, float *, float *, float);
extern void vecBlendAngles3_Metropolis(float *, float *, float *, float);
extern void cameraVectorToSpherical_Metropolis(float *, float *, float *);
extern float angleSubWrapPi_Metropolis(float, float);
extern float easeCosinePulse_Metropolis(float, float, float);
extern float easeAngleBlend3_Metropolis(float, float, float);
extern float func_00475208(float, float, float, float, float);
extern void cameraSphericalToVector_Metropolis(float *, float *, float *);
extern float cameraEaseScalarSpring_Metropolis(float, float, float *, float, float, float);
extern float cameraEaseAngleSpring_Metropolis(float, float, float *, float, float, float);
extern void matrixFromEuler4x4_Metropolis(Vector *, float *);
extern void matrixCopy3x3_Metropolis(Vector *, Vector *);
extern void renderQueueScreenSpriteCallback_Metropolis(void (*)(void), int);

void cameraUpdateScriptedMode_Metropolis(Camera *cam)
{
    State *state = cam->state;
    Position *p = &state->position;
    Rotation *r = &state->rotation;
    Pose *pose = &state->pose;
    Blend *b = &state->blend;
    Script *script = D_00247ED0[cam->id].script;
    Vector matrix[4];
    register View *view __asm__("$6");

    if (cam->mode == 1 || cam->mode == 4)
        goto snap;

    if (cam->mode == 2) {
        float fraction;
        vaFastDecTimeInt_Metropolis(&b->timer);
        fraction = (float)(b->duration - b->timer) / b->duration;
        vecBlendByCosine_Metropolis(cam->pos, cam->pos, pose->pos, fraction);
        vecBlendAngles3_Metropolis(cam->angles, cam->angles, state->pose.angles, fraction);
    } else if (cam->mode == 3) {
        if (vaFastDecTimeInt_Metropolis(&b->timer)) {
snap:
            *(UyaQuadword *)cam->pos = *(UyaQuadword *)state->pose.pos;
            *(UyaQuadword *)cam->angles = *(UyaQuadword *)state->pose.angles;
        } else {
            float da, dy, step, progress;

            progress = (float)(b->duration - b->timer) / b->duration;
            view = &D_0024A190[cam->index];
            cameraVectorToSpherical_Metropolis(state->blend.target, pose->pos, view->point);

            da = angleSubWrapPi_Metropolis(b->target[0], b->values[0]);
            /* The per-view anchor is 312 bytes past its yaw. */
            dy = angleSubWrapPi_Metropolis(pose->angles[2],
                *(float *)((char *)&D_0024A190[cam->index] - 312));
            /* Opposite turns over 20 degrees follow the view yaw. */
            if ((da > 0.34906584f && dy < -0.34906584f) || (da < -0.34906584f && dy > 0.34906584f)) {
                float delta = b->target[0] - b->values[0];
                if ((delta < 0.f && dy > 0.f) || (delta > 0.f && dy < 0.f))
                    delta = -delta;
                b->values[0] += easeCosinePulse_Metropolis(0.f, delta, progress);
            } else
                b->values[0] = easeAngleBlend3_Metropolis(b->values[0], b->target[0], progress);

            step = func_00475208(b->start, 0.f, 1.f, b->end, progress);
            b->values[2] += (b->target[2] - b->values[2]) * step;
            b->values[1] = easeAngleBlend3_Metropolis(b->values[1], b->target[1], progress);
            view = &D_0024A190[cam->index];
            vecBlendByCosine_Metropolis(b->center, b->center, view->point, progress);
            cameraSphericalToVector_Metropolis(cam->pos, b->values, b->center);
            vecBlendAngles3_Metropolis(cam->angles, cam->angles, pose->angles, progress);
        }
    } else {
        if (p->active == 1) {
            cam->pos[0] = cameraEaseScalarSpring_Metropolis(cam->pos[0], pose->pos[0], &p->rate[0], p->a, p->b, p->c);
            cam->pos[1] = cameraEaseScalarSpring_Metropolis(cam->pos[1], pose->pos[1], &p->rate[1], p->a, p->b, p->c);
            cam->pos[2] = cameraEaseScalarSpring_Metropolis(cam->pos[2], pose->pos[2], &p->rate[2], p->a, p->b, p->c);
        }
        if (r->active == 1) {
            cam->angles[0] = cameraEaseAngleSpring_Metropolis(cam->angles[0], pose->angles[0], &r->rate[0], r->a, r->b, r->c);
            cam->angles[1] = cameraEaseAngleSpring_Metropolis(cam->angles[1], pose->angles[1], &r->rate[1], r->a, r->b, r->c);
            cam->angles[2] = cameraEaseAngleSpring_Metropolis(cam->angles[2], pose->angles[2], &r->rate[2], r->a, r->b, r->c);
        }
    }

    matrixFromEuler4x4_Metropolis(matrix, cam->angles);
    matrixCopy3x3_Metropolis(cam->matrix, matrix);
    if (script->show)
        renderQueueScreenSpriteCallback_Metropolis(func_00431A90, 0);
}
