// shelf-compile-profile: g16_opt_stack_vu0_ps2eeas_g16
// shelf-hoist-only: D_001DC580

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    char pad[736];
    Vector side;
    char extra[204];
    int flipped;
    Vector up;
} Rig;
typedef struct {
    char pad[1824];
    struct { char pad[12]; float speed; } *config;
} Settings;
typedef struct {
    char pad[16];
    Vector pos;
    char skip[72];
    void *data;
    char gap[62];
    short oclass;
    char tail[68];
    Vector angles;
} Moby;
typedef struct {
    char pad[720];
    Moby *owner;
    char gap[40];
    short type;
    char tail[18];
    float speed;
} Vehicle;
typedef struct {
    char pad[800];
    short lock;
    char gap[8706];
    Moby *moby;
    char skip[12];
    struct { char pad[256]; float turn; } *input;
    char tail[12];
    int index;
} Player;
typedef struct {
    Vector matrix[3], pos;
    char pad[48];
    struct { char pad[144]; float height; } *p;
    char gap[16];
    short id;
    char tail[14];
    int index;
} Camera;
typedef struct {
    char pad[32];
    Moby *target[4];
    char skip[16];
    float side[4], rate[4];
    char gap[64];
    float fov[4], speed[4];
    char tail[32];
    float height[4];
} Script;
extern struct { char pad[28]; Script *script; } *D_00247ED0;
extern struct { char pad[164]; unsigned char settings[8]; } D_001A5990;
extern int D_001A5AB0[][8];
extern float D_001DC580[4];
extern Player *vaGetMissionDef_Metropolis(int);
extern Vehicle *vehicleChildFindByOwner_Metropolis(Moby *);
extern void dampFloatTowardTargetWithSnap_Metropolis(float *, float, float *, float, float, float);
extern float angleAddWrapPi_Metropolis(float, float);
extern float vaFastCosf_Metropolis(float);
extern float vaFastSinf_Metropolis(float);
extern void vecScale_Metropolis(float *, float *, float);
extern void dampFloatTowardTarget_Metropolis(float *, float, float);
extern void cameraRequestProjectionScaleTransition_Metropolis(int, float, float, float, float, int, int);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern void vecCross_Metropolis(float *, float *, float *);

void cameraApplyMissionObjectFrame_Metropolis(Camera *cam)
{
    int index = cam->index;
    Script *script = D_00247ED0[cam->id].script;
    Player *player = vaGetMissionDef_Metropolis(index);
    Vector offset, eye, up, normal, base, delta;
    int vertical = 1;
    float fov = 80.f;
    float *height;
    Moby *target, *anchor;

    clearQuadword(offset);
    *(UyaQuadword *)up = 0;
    *(UyaQuadword *)normal = 0;
    up[3] = up[2] = 1.f;
    normal[3] = normal[2] = 1.f;

    height = &cam->p->height;
    target = script->target[index];
    if (target) {
        Vehicle *v;

        anchor = target;
        v = vehicleChildFindByOwner_Metropolis(anchor);
        fov = D_001DC580[v->type];

        if (anchor->oclass == 4222) {
            Rig *rig = anchor->data;
            int slot = player->index;
            int layout = D_001A5990.settings[slot];
            float factor = 1.f;
            float turn, goal, step = 0.012f;

            if (D_001A5AB0[layout][slot])
                factor = -1.f;
            if (!layout)
                factor = 1.f;
            turn = player->input->turn * factor;
            if (player->lock > 0.f)
                turn = 0.f;
            *(UyaQuadword *)up = *(UyaQuadword *)rig->up;

            if (turn > 0.01f)
                goal = -1.4f;
            else if (turn < -0.01f)
                goal = 1.4f;
            else {
                goal = 0.f;
                step = 0.009f;
            }

            dampFloatTowardTargetWithSnap_Metropolis(
                &script->side[index], goal, &script->rate[index], step, 0.4f, 0.1f);
            if (rig->flipped) {
                float yaw = angleAddWrapPi_Metropolis(target->angles[2], 1.5707964f);
                offset[0] = vaFastCosf_Metropolis(yaw) * script->side[index];
                offset[1] = vaFastSinf_Metropolis(yaw) * script->side[index];
                offset[2] = 0;
            } else {
                vertical = 0;
                *(UyaQuadword *)normal = *(UyaQuadword *)rig->up;
                vecScale_Metropolis(offset, rig->side, -script->side[index]);
            }
        } else if (anchor->oclass == 4220 || anchor->oclass == 6679) {
            Settings *settings = v->owner->data;

            if (v->speed > settings->config->speed * 0.016666668f && v->speed >= script->speed[index])
                dampFloatTowardTarget_Metropolis(&script->fov[index], 97.f, 0.29088822f);
            else
                dampFloatTowardTarget_Metropolis(&script->fov[index], D_001DC580[0], 0.08726647f);
            fov = script->fov[index];
            script->speed[index] = v->speed;
        }
    } else
        anchor = player->moby;

    cameraRequestProjectionScaleTransition_Metropolis(
        cam->index, fov * 0.017453292f, 0.005f, 0.2f, 0.f, 0, 0);

    *(UyaQuadword *)base = *(UyaQuadword *)anchor->pos;
    base[2] = script->height[cam->index];
    *(UyaQuadword *)eye = *(UyaQuadword *)base;

    if (vertical)
        eye[2] += *height;
    else {
        vecScale_Metropolis(delta, normal, *height);
        storeLoadedSumXYZ(eye, eye, delta);
    }
    {
        UyaQuadword shift;
        UyaQuadword value;
        /* Load the lateral shift before the eye vector. */
        __asm__ volatile ("lqc2 %0,%1" : "=j"(shift) : "m"(*(UyaQuadword *)offset));
        __asm__ volatile ("lqc2 %0,%1" : "=j"(value) : "m"(*(UyaQuadword *)eye));
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(value) : "j"(shift));
        storeVector(eye, value);
    }
    storeLoadedDifferenceXYZ(cam->matrix[0], eye, cam->pos);

    vecNormalizeToLength_Metropolis(cam->matrix[0], cam->matrix[0], 1.f);
    vecCross_Metropolis(cam->matrix[1], cam->matrix[0], up);
    vecNormalizeToLength_Metropolis(cam->matrix[1], cam->matrix[1], 1.f);
    vecCross_Metropolis(cam->matrix[2], cam->matrix[1], cam->matrix[0]);
}
