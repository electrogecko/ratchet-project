// shelf-compile-profile: g8_opt_stack_fpu2_eeas_loop6_g1
// shelf-hoist-only: D_001D5A10 D_001DCD4C D_001DB374 D_001DB370 D_001D5F30

#include "metropolis_quadword.h"

static inline float absolute(float x)
{
    float result;
    __asm__ ("abs.s %0,%1" : "=f"(result) : "f"(x));
    return result;
}

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));
typedef struct Moby Moby;
typedef struct {
    char pad[656];
    Vector pos, angles;
    char gap[44];
    void *pilot;
} Vehicle;
typedef struct { u8 index, active, pad[14]; Vector rotation; u8 tail[32]; } Manipulator;
typedef struct {
    float *stats;
    char pad[44];
    float health;
    short maxHealth;
    char gap[8];
    u8 active, unused;
    float scale;
    char skip[30];
    u8 remove;
    char extra[381];
    Manipulator joints[17];
    char space[176];
    Vehicle *vehicle;
    char tail[8];
    float z;
    char unknown[53];
    u8 variant;
    char more[10];
    void *config;
    float yaw, pitch;
    int camera, count;
    float pitchStep, delta, yawStep;
    int reserved[2], ready;
    char gap2[16];
    int timer;
    char gap3[24];
    int ids[4], mode, index;
    int slots[4];
    char gap4[20];
    int children[7];
} Slider;
struct Moby {
    char pad[16];
    Vector pos;
    u8 state, skip[3];
    struct { char pad[36]; float radius; } *cls;
    int unknown;
    float radius;
    u8 opacity, visible;
    short mask;
    unsigned short flags;
    char unused[44];
    u8 distance, extra[5];
    Slider *slider;
    u8 skip2[3], sound;
    char tail[32];
    Vehicle *vehicle;
    int other, link;
    char space[32];
    u8 mode, reserved, bits;
    char rest[49];
    Vector angles;
};
extern int *D_001D5A10, D_0024145C;
extern Moby *D_001DCD4C;
extern float D_001DB374, D_001DB370, D_0024A040[];
extern char D_0039834C[], D_003982C0[];
extern signed char *D_001D5F30;
typedef void (*Callback)(Moby *);
extern void turboSliderInitRig_Metropolis(Moby *);
extern void turboSliderChildUpdateControl_Metropolis(Moby *);
extern void turboSliderChildUpdateTargetVector_Metropolis(Moby *);
extern void turboSliderChildPilotDeathCallback_Metropolis(Moby *);
extern void turboSliderUpdateRigMotion_Metropolis(Moby *);
extern void turboSliderUpdateAimManipulatorTriplet_Metropolis(Moby *);
extern void turboSliderChildPilotEffectCallback_Metropolis(Moby *);
extern void vaMobyDeleteFunc_Metropolis(Moby *);
extern void mobyRegisterTrackedMoby_Metropolis(Moby *, int);
extern void vehicleChildSnapSpawnPosition_Metropolis(Moby *, float *, float);
extern void vehicleChildRegisterCallbacks_Metropolis(int, Callback, Callback, Callback, Callback, Callback, Callback, Callback);
extern Vehicle *vehicleChildSpawn_Metropolis(int, Moby *, unsigned int, int, float, int);
extern void turboSliderUpdatePoseVectors_Metropolis(Moby *);
extern void mobyAttachManipulator_Metropolis(Moby *, int, Manipulator *);
extern void mobySetStateAndRememberPrevious_Metropolis(Moby *, int, int);
extern void cameraSetPlayerModeRequest_Metropolis(int, int);
extern float angleSubWrapPi_Metropolis(float, float);
extern void quatFromAxisAngle_Metropolis(void *, int, float);
extern float angleAddWrapPi_Metropolis(float, float);
extern float vecDistanceSquared_Metropolis(float *, float *);
extern void mobyRefreshEffectFacingVector_Metropolis(Moby *);
extern void turboSliderUpdateSoundEffects_Metropolis(Moby *);

void turboSliderUpdate_Metropolis(Moby *moby)
{
    Slider *p = moby->slider;
    Vehicle *v;
    int i;

    if (p->remove == 1) {
        vaMobyDeleteFunc_Metropolis(moby);
        return;
    }
    v = p->vehicle;
    if (*D_001D5A10 > 1)
        moby->distance = 16;

    switch (moby->state) {
    case 0: {
        float *position = moby->pos;
        int *slots = p->slots;
        int k, j;

        for (j = 0; j < 7; j++) {
            if (p->children[j] != -1) {
                Moby *child = &D_001DCD4C[p->children[j]];
                child->link = 0;
                child->flags |= 0x41;
            }
        }

        p->stats = &moby->slider->health;
        moby->flags |= 0x5020;
        if (D_0024145C == 18) {
            p->health = D_001DB374;
            p->maxHealth = D_001DB374;
        } else if (D_0024145C == 20) {
            p->health = 200.f;
            p->maxHealth = 200;
        } else {
            p->health = D_001DB370;
            p->maxHealth = D_001DB370;
        }
        p->active = 3;
        p->scale = 0.95f;
        moby->mask = 511;
        moby->opacity = 255;
        moby->bits &= 0xe7;

        mobyRegisterTrackedMoby_Metropolis(moby, -1);
        vehicleChildSnapSpawnPosition_Metropolis(moby, position, 1.5f);
        vehicleChildRegisterCallbacks_Metropolis(
            0, turboSliderInitRig_Metropolis,
            turboSliderChildUpdateControl_Metropolis,
            turboSliderChildUpdateTargetVector_Metropolis,
            turboSliderChildPilotDeathCallback_Metropolis,
            turboSliderUpdateRigMotion_Metropolis,
            turboSliderUpdateAimManipulatorTriplet_Metropolis,
            turboSliderChildPilotEffectCallback_Metropolis);

        p->vehicle = vehicleChildSpawn_Metropolis(0, moby, 0xffffffff, 3600, 1.5f, 0x8000000);
        moby->vehicle = p->vehicle;
        p->ids[0] = -1;
        p->ids[1] = -1;
        p->ids[2] = -1;
        p->ids[3] = -1;
        p->mode = 2;
        for (k = 3; k >= 0; k--)
            slots[k] = 0;
        p->timer = 0;
        p->z = moby->pos[2];

        if (D_0024145C == 5580 || D_0024145C == 3010 || D_0024145C == 24) {
            p->variant = 0;
            p->config = D_003982C0;
        } else {
            p->variant = 1;
            p->config = D_0039834C;
        }

        turboSliderInitRig_Metropolis(moby);
        turboSliderUpdatePoseVectors_Metropolis(moby);
        *(UyaQuadword *)p->vehicle->pos = *(UyaQuadword *)moby->pos;
        *(UyaQuadword *)p->vehicle->angles = *(UyaQuadword *)moby->angles;
        moby->radius = moby->cls->radius * 0.75f;

        for (i = 0; i < 17; i++)
            if (!p->joints[i].active)
                mobyAttachManipulator_Metropolis(moby, i, &p->joints[i]);

        mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
        if (p->ready && !D_001D5F30[392])
            p->ready = 0;
        if (!p->ready)
            moby->mode = 8;
        break;
    }

    case 1:
        if (!v->pilot && p->camera >= 0) {
            if (p->camera != 99)
                cameraSetPlayerModeRequest_Metropolis(p->camera, 0);
            p->delta = angleSubWrapPi_Metropolis(p->yaw, moby->angles[2]);
            /* The retail update truncates the turn size before both divisions. */
            p->count = absolute(p->delta);
            p->camera = -1;
            p->pitchStep = p->pitch / p->count;
            p->yawStep = absolute(p->delta / p->count);
        }

        if (p->count >= 0) {
            p->count--;
            if (p->pitch > 0.f) {
                p->pitch -= p->pitchStep;
                if (p->pitch < 0.f)
                    p->pitch = 0.f;
            } else if (p->pitch < 0.f) {
                p->pitch -= p->pitchStep;
                if (p->pitch > 0.f)
                    p->pitch = 0.f;
            }

            quatFromAxisAngle_Metropolis(p->joints[15].rotation, 1, p->pitch);
            *(UyaQuadword *)(p->joints[16].rotation) = *(UyaQuadword *)(p->joints[15].rotation);
            p->yaw = angleAddWrapPi_Metropolis(moby->angles[2], p->delta);
            if (p->delta > 0.f) {
                p->delta -= p->yawStep;
                if (p->delta < 0.f)
                    p->delta = 0.f;
            } else if (p->delta < 0.f) {
                p->delta += p->yawStep;
                if (p->delta > 0.f)
                    p->delta = 0.f;
            }
            {
                float diff = angleSubWrapPi_Metropolis(p->yaw, moby->angles[2]);
                quatFromAxisAngle_Metropolis(p->joints[14].rotation, 2, diff);
            }
        }
        break;
    }

    if (moby->visible && vecDistanceSquared_Metropolis(D_0024A040, moby->pos) < 484.f) {
        mobyRefreshEffectFacingVector_Metropolis(moby);
        moby->sound = 20;
    }
    turboSliderUpdateSoundEffects_Metropolis(moby);
}
