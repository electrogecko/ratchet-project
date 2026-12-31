// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001DB4C0 D_001DB4C4 D_001DB4CC D_001DB4E0 D_001DB4E4 D_001DB4E8 D_001DB4EC D_001DB4F0 D_001DB4F4 D_001DB4F8 D_001DB508 D_001DB50C D_001DB510 D_001DB514 D_001DB518 D_001DB51C D_001DB524 D_001DB528 D_001DB52C

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct Moby Moby;
typedef struct {
    char pad[272];
    float turn;
    char gap[9232];
    Moby *moby;
    char tail[12];
    struct { char pad[268]; float throttle; } *input;
} Driver;
typedef struct {
    char pad[560];
    Vector pos, angles, lastPos, lastAngles, velocity;
    int unused;
    float aim[3];
    char gap[72];
    Driver *driver;
    char skip[36];
    unsigned char airborne, pad1;
    unsigned short frames;
    char tail[12];
    float speed;
} Vehicle;
typedef struct {
    char pad[240];
    Vector motion, rotation;
    char skip[52];
    float height, accel;
    char gap[20];
    Vehicle *vehicle;
} Tank;
struct Moby {
    char pad[16];
    Vector pos;
    char gap[72];
    Tank *tank;
    char tail[84];
    Vector matrix[3], angles;
};
extern Vector D_002440A0;
extern float D_001DB4C0, D_001DB4C4, D_001DB4F0, D_001DB4E4, D_001DB4E8, D_001DB4EC;
extern float D_001DB4F4, D_001DB4F8, D_001DB508, D_001DB50C, D_001DB510, D_001DB4E0;
extern float D_001DB4CC, D_001DB514, D_001DB524, D_001DB528, D_001DB52C, D_001DB518, D_001DB51C;
extern void dampFloatTowardTargetWithSnap_Metropolis(float *, float, float *, float, float, float);
extern float angleSubWrapPi_Metropolis(float, float);
extern float angleAddWrapPi_Metropolis(float, float);
extern float vaFastArcTan_Metropolis(float, float);
extern void vecFromSphericalAngles_Metropolis(float *, float, float, float);
extern void vecScale_Metropolis(float *, float *, float);
extern void vecLimit3Length_Metropolis(float *, float *, float);
extern void func_00452238(float *, float *, float);
extern void tankUpdateGroundProbeVector_Metropolis(Moby *);
extern void tankBuildWeaponAimRotation_Metropolis(float *, float *, float *, float *, float, float, float);
extern void tankApplyMovementCollision_Metropolis(Moby *, Vehicle *, float *, float *, float *, int *, float, float, float);
extern void vehicleChildCheckDeathBarrier_Metropolis(Vehicle *, float);

void tankUpdatePilotControlAndWeapon_Metropolis(Moby *moby)
{
    Tank *tank = moby->tank;
    register float *matrix __asm__("$4");
    Vehicle *v = tank->vehicle;
    Driver *driver = v->driver;
    Vector step, contact, old;
    int flags = 0;
    int reverse = 0;
    float target, speed, yaw, pitch;

    /* Use the direction before damping to decide whether to invert steering. */
    if (v->speed < -0.008333334f)
        reverse = 1;
    *(UyaQuadword *)old = *(UyaQuadword *)moby->pos;

    target = D_001DB4C0;

    if (driver) {
        float input = driver->input->throttle;
        if (input < 0.f)
            target *= -input;
        else
            target = D_001DB4C4 * -input;
        if (target != 0.f)
            dampFloatTowardTargetWithSnap_Metropolis(&v->speed, target * 0.016666668f, &tank->accel,
                D_001DB4E8, D_001DB4EC, D_001DB4E4 * 0.00027777778f);
        else
            dampFloatTowardTargetWithSnap_Metropolis(&v->speed, 0.f, &tank->accel,
                D_001DB4F4, D_001DB4F8, D_001DB4F0 * 0.00027777778f);
    } else {
        dampFloatTowardTargetWithSnap_Metropolis(&v->speed, 0.f, &tank->accel,
            D_001DB50C, D_001DB510, D_001DB508 * 0.00027777778f);
    }

    if (v->speed < 0.f)
        speed = -v->speed;
    else
        speed = v->speed;

    if (driver) {
        pitch = driver->turn * D_001DB4E0;
        if (reverse)
            moby->angles[2] = angleSubWrapPi_Metropolis(moby->angles[2], pitch * 0.017453292f * 0.016666668f);
        else
            moby->angles[2] = angleAddWrapPi_Metropolis(moby->angles[2], pitch * 0.017453292f * 0.016666668f);
    }

    pitch = 0.f;
    if (v->airborne)
        yaw = vaFastArcTan_Metropolis(v->velocity[0], v->velocity[1]);
    else {
        pitch = -moby->angles[1];
        yaw = reverse ? angleAddWrapPi_Metropolis(moby->angles[2], 3.1415927f) : moby->angles[2];
    }

    vecFromSphericalAngles_Metropolis(step, speed, yaw, pitch);
    vecScale_Metropolis(step, step, D_001DB4CC);
    {
        UyaQuadword velocity = loadVector(v->velocity);
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(velocity) : "j"(loadVector(step)));
        /* Order the velocity write before the airborne flag is read. */
        __asm__ ("sqc2 %2,%0" : "=m"(*(UyaQuadword *)v->velocity), "+m"(v->airborne) : "j"(velocity));
    }
    if (v->airborne) {
        v->velocity[2] = tank->motion[2] - D_001DB514 * 0.00027777778f;
        vecLimit3Length_Metropolis(v->velocity, v->velocity, speed);
    } else
        func_00452238(v->velocity, v->velocity, speed);

    tankUpdateGroundProbeVector_Metropolis(moby);
    matrix = moby->matrix[0];
    if (!v->airborne) {
        /* Keep the EE argument registers live in retail load order. */
        register float *angles __asm__("$5");
        register float stiffness __asm__("$f12") = D_001DB524;
        register float damping __asm__("$f13") = D_001DB528;
        __asm__ ("" : : "f"(stiffness), "f"(damping));
        angles = moby->angles;
        __asm__ ("" : : "r"(angles));
        tankBuildWeaponAimRotation_Metropolis(
            matrix, angles, v->aim, tank->rotation, stiffness, damping, D_001DB52C);
    } else {
        register float *angles __asm__("$5");
        register float *aim __asm__("$6");
        register float *rotation __asm__("$7");
        register UyaQuadword identity __asm__("$3") = *(UyaQuadword *)D_002440A0;
        __asm__ ("" : : "r"(identity));
        angles = moby->angles;
        aim = v->aim;
        rotation = tank->rotation;
        __asm__ ("" : : "r"(angles), "r"(aim), "r"(rotation));
        *(UyaQuadword *)tank->rotation = identity;
        tankBuildWeaponAimRotation_Metropolis(
            matrix, angles, aim, rotation, D_001DB524, D_001DB528, D_001DB52C);
    }

    *(UyaQuadword *)tank->motion = *(UyaQuadword *)v->velocity;
    if (v->airborne)
        v->frames++;
    else {
        v->frames = 0;
        tank->height = moby->pos[2];
    }
    {
        register float magnitude __asm__("$f12") = __builtin_fabsf(v->speed);
        register float *motion __asm__("$7") = v->velocity;
        register float drag __asm__("$f13") = D_001DB518;
        register float limit __asm__("$f14") = D_001DB51C;
        __asm__ ("" : : "f"(magnitude), "f"(drag), "f"(limit), "r"(motion));
        tankApplyMovementCollision_Metropolis(
            moby, v, moby->pos, motion, contact, &flags, magnitude, drag, limit);
    }

    if (driver) {
        *(UyaQuadword *)driver->moby->pos = *(UyaQuadword *)moby->pos;
        *(UyaQuadword *)driver->moby->angles = *(UyaQuadword *)moby->angles;
    }

    vehicleChildCheckDeathBarrier_Metropolis(v, 50.f);
    *(UyaQuadword *)v->pos = *(UyaQuadword *)moby->pos;
    *(UyaQuadword *)v->angles = *(UyaQuadword *)moby->angles;
    *(UyaQuadword *)v->lastPos = *(UyaQuadword *)moby->pos;
    *(UyaQuadword *)v->lastAngles = *(UyaQuadword *)moby->angles;
}
