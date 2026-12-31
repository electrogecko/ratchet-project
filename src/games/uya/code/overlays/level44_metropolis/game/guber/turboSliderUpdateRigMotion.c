// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001DB45C D_001DB460 D_001DB464 D_001DB46C D_001DB470 D_001DB350

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));
typedef struct { char pad[272]; float amount; } Driver;
typedef struct {
    char pad[624];
    Vector motion;
    char pad1[88];
    Driver *driver;
    char pad2[12];
    int timer;
    char pad3[36];
    float speed;
} Vehicle;
typedef struct {
    char pad[688];
    Vector left;
    char pad1[240];
    Vector right;
    char pad2[784];
    Vehicle *vehicle;
    char pad3[28];
    float angle, delta;
    char pad4[84];
    float tilt, velocity;
} Rig;
typedef struct {
    char pad[16];
    Vector pos;
    char pad1[72];
    Rig *rig;
    char pad2[80];
    u8 state, unused[3];
    Vector axis[3], rotation;
} Moby;
extern float D_001DB45C, D_001DB460, D_001DB464, D_001DB46C, D_001DB470;
extern u8 D_001DB350[5];
extern int vaSoundMobyPlayFunc_Metropolis(int, int, Moby *);
extern float randomFloatRange_Metropolis(float, float);
extern void vecScale_Metropolis(float *, float *, float);
extern int randomIntRangeInclusive_Metropolis(int, int);
extern void turboSliderEmitCrashParticles_Metropolis(Moby *, float *, int, int, int);
extern void vaFastDecTimeInt_Metropolis(int *);
extern float angleAddWrapPi_Metropolis(float, float);
extern float springAngleToTarget_Metropolis(float *, float *, float, float, float, float, int);
extern void quatFromEulerXYZ_Metropolis(float *, float *);
extern void turboSliderUpdateSideManipulatorGroup_Metropolis(Rig *, int);
extern void turboSliderUpdateFrontManipulatorGroup_Metropolis(Rig *, int);
extern void vehicleChildSpawnDelayedDeathJointEffects_Metropolis(Vehicle *, Moby *, int, u8 *);

void turboSliderUpdateRigMotion_Metropolis(Moby *moby)
{
    Rig *p = moby->rig;
    Vehicle *vehicle = p->vehicle;
    Vector angles;

    if (moby->state == 11) {
        if (vehicle->timer >= 178) {
            Vector tmp;
            float *x, *y, *z;
            if (vehicle->timer == 180)
                vaSoundMobyPlayFunc_Metropolis(10, 0, moby);
            x = moby->axis[0];
            y = moby->axis[1];
            z = moby->axis[2];
            vecScale_Metropolis(angles, x, randomFloatRange_Metropolis(-1.5f, 1.5f));
            vecScale_Metropolis(tmp, y, randomFloatRange_Metropolis(-1.5f, 1.5f));
            {
                register UyaQuadword b __asm__("vf2") = loadVector(tmp);
                UyaQuadword v = loadVector(angles);
                __asm__ ("vadd.xyz %0,%0,%1" : "+j"(v) : "j"(b));
                storeVector(angles, v);
            }
            vecScale_Metropolis(tmp, z, randomFloatRange_Metropolis(-1.0f, 0.0f));
            storeLoadedSumXYZ(angles, angles, tmp);
            turboSliderEmitCrashParticles_Metropolis(moby, angles, 5, randomIntRangeInclusive_Metropolis(20, 35), 2);
        }
        moby->rotation[0] += 0.003f;
        moby->rotation[1] += 0.003f;
        moby->pos[2] -= 0.01f;
        vehicle->speed = 0;
        clearQuadword(vehicle->motion);
        vaFastDecTimeInt_Metropolis(&vehicle->timer);
    }

    p->delta = vehicle->speed * D_001DB45C;
    p->angle = angleAddWrapPi_Metropolis(p->angle, p->delta);
    if (vehicle->driver) {
        springAngleToTarget_Metropolis(
            &p->tilt, &p->velocity, vehicle->driver->amount * D_001DB464,
            D_001DB46C * 0.017453292f * (1.f / 3600),
            D_001DB470 * 0.017453292f * (1.f / 3600), 0.f, 0);
        if (p->tilt > D_001DB460)
            p->tilt = D_001DB460;
        if (p->tilt < -D_001DB460)
            p->tilt = -D_001DB460;
    }

    clearQuadword(angles);
    angles[0] = p->angle;
    angles[1] = p->tilt;
    quatFromEulerXYZ_Metropolis(p->left, angles);

    clearQuadword(angles);
    angles[0] = p->angle;
    angles[1] = -p->tilt;
    quatFromEulerXYZ_Metropolis(p->right, angles);

    turboSliderUpdateSideManipulatorGroup_Metropolis(p, 0);
    turboSliderUpdateSideManipulatorGroup_Metropolis(p, 1);
    turboSliderUpdateFrontManipulatorGroup_Metropolis(p, 2);
    turboSliderUpdateFrontManipulatorGroup_Metropolis(p, 3);
    vehicleChildSpawnDelayedDeathJointEffects_Metropolis(vehicle, moby, 5, D_001DB350);
}
