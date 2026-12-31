// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct { char pad[256]; float turn; } Input;
typedef struct {
    char pad[272];
    float x, y;
    char skip[520];
    short lock;
    char space[8722];
    Input *input;
    char tail[12];
    int index;
} Driver;
typedef struct { char pad[728]; Driver *driver; } Vehicle;
typedef struct {
    char pad[160];
    Vector q[24];
    char extra[148];
    float angle;
    char gap[8];
    Vector euler;
    char skip[128];
    float yaw;
    char tail[48];
    Vehicle *vehicle;
    float leftSpin, rightSpin, spin, left, pad1, right, pad2, yawRate, bankRate;
    char pad3[16];
    int flipped;
} State;
typedef struct { char pad[104]; State *p; } Moby;
extern struct { char pad[164]; unsigned char settings[8]; } D_001A5990;
extern int D_001A5AB0[][8];
extern void dampFloatTowardTarget_Metropolis(float *, float, float);
extern void hovershipUpdateJointEffects_Metropolis(Moby *);
extern float angleSubWrapPi_Metropolis(float, float);
extern float angleAddWrapPi_Metropolis(float, float);
extern void quatFromAxisAngle_Metropolis(float *, int, float);
/* This call site interleaves the target (f12) with the two GP pointers. */
extern float springAngleToTarget_Metropolis(float *, float, float *, float, float, float, int);
extern void quatFromEulerXYZ_Metropolis(float *, float *);

void hovershipUpdateManipulatorQuats_Metropolis(Moby *moby)
{
    State *p = moby->p;
    float angle;
    float right = 0.f, left = 0.f, bank = 0.f;

    if (p->vehicle) {
        Driver *driver = p->vehicle->driver;
        Input *input;

        if (driver)
            input = driver->input;
        if (!p->vehicle->driver)
            dampFloatTowardTarget_Metropolis(&p->spin, 0.043633234f, 0.0024240685f);
        else {
            int index, setting;
            float factor, axis, amount;

            axis = driver->x;
            __asm__ ("abs.s %0,%1" : "=f"(amount) : "f"(axis));
            if (driver->lock > 0)
                axis = 0.f;
            if (axis > 0.f)
                left = amount * -0.6f;
            else if (axis < 0.f)
                right = amount * -0.6f;
            bank = axis * 0.3f;

            axis = p->vehicle->driver->y;
            if (p->vehicle && p->vehicle->driver && p->vehicle->driver->lock > 0)
                axis = 0.f;
            __asm__ ("abs.s %0,%1" : "=f"(amount) : "f"(axis));
            if (axis > 0.f) {
                left += amount * 0.5f;
                right += amount * 0.5f;
            } else if (axis < 0.f) {
                left += amount * -0.6f;
                right += amount * -0.6f;
            }

            /* The default control layout ignores the inversion setting. */
            index = p->vehicle->driver->index;
            setting = D_001A5990.settings[index];
            factor = 1.f;
            if (D_001A5AB0[setting][index])
                factor = -1.f;
            if (!setting)
                factor = 1.f;
            axis = input->turn * factor;
            if (p->vehicle && p->vehicle->driver && p->vehicle->driver->lock > 0)
                axis = 0.f;
            __asm__ ("abs.s %0,%1" : "=f"(amount) : "f"(axis));
            if (axis > 0.f) {
                left += amount * -0.6f;
                right += amount * 0.5f;
            } else if (axis < 0.f) {
                left += amount * 0.5f;
                right += amount * -0.6f;
            }

            if (left > 0.5f)
                left = 0.5f;
            if (left < -0.6f)
                left = -0.6f;
            if (right > 0.5f)
                right = 0.5f;
            if (right < -0.6f)
                right = -0.6f;
            bank += axis * 0.3f;
            if (bank > 0.3f)
                bank = 0.3f;
            if (bank < -0.3f)
                bank = -0.3f;

            if (!p->flipped) {
                float tmp = left;
                left = right;
                right = tmp;
            }
        }
        hovershipUpdateJointEffects_Metropolis(moby);
    }

    p->leftSpin = angleSubWrapPi_Metropolis(p->leftSpin, p->spin);
    p->rightSpin = angleAddWrapPi_Metropolis(p->rightSpin, p->spin);
    quatFromAxisAngle_Metropolis(p->q[0], 2, p->leftSpin);
    quatFromAxisAngle_Metropolis(p->q[4], 2, p->rightSpin);
    dampFloatTowardTarget_Metropolis(&p->left, left, 0.029088823f);
    dampFloatTowardTarget_Metropolis(&p->right, right, 0.029088823f);
    quatFromAxisAngle_Metropolis(p->q[8], 1, p->left);
    quatFromAxisAngle_Metropolis(p->q[12], 1, p->right);

    angle = -angleAddWrapPi_Metropolis(p->yaw, p->angle);
    springAngleToTarget_Metropolis(
        &p->euler[1], angle, &p->yawRate, 0.02f, 0.15f, 0.029088823f, 0);
    springAngleToTarget_Metropolis(
        &p->euler[2], p->flipped ? -bank : bank, &p->bankRate, 0.008f, 0.2f, 0.029088823f, 0);
    quatFromEulerXYZ_Metropolis(p->q[16], p->euler);
    *(UyaQuadword *)p->q[20] = *(UyaQuadword *)p->q[16];
}
