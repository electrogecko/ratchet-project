// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef struct {
    u8 pad, attached, reserved[14];
    float quaternion[4], scale[4], extra[4];
    float angle[4], speed[4], target[4], size;
    int field74;
    u8 *owner;
} Manipulator;
extern void mobyDetachManipulator_Metropolis(void *, void *);
extern float springAngleToTarget_Metropolis(float *, float *, float, float, float, float, int);
extern void mobyAttachManipulator_Metropolis(void *, int, void *);
extern void quatFromEulerXYZ_Metropolis(float *, const float *);

void mobyUpdateManipulatorTween_Metropolis(u8 *obj, Manipulator *m, int joint, float stiffness, float damping)
{
    if (!m->owner) {
        m->owner = obj;
    } else if (m->owner != obj) {
        if (m->attached && m->owner[32] < 127)
            mobyDetachManipulator_Metropolis(m->owner, m);
        m->attached = 0;
        m->owner = obj;
    }
    if (m->target[0] == 0 && m->target[1] == 0 && m->target[2] == 0 && m->size == 1 &&
        __builtin_fabsf(m->angle[0]) < 0.005f && __builtin_fabsf(m->angle[1]) < 0.005f &&
        __builtin_fabsf(m->angle[2]) < 0.005f) {
        if (m->attached)
            mobyDetachManipulator_Metropolis(obj, m);
        return;
    }
    springAngleToTarget_Metropolis(m->angle, m->speed, m->target[0], stiffness, damping, 0, 0);
    springAngleToTarget_Metropolis(m->angle + 1, m->speed + 1, m->target[1], stiffness, damping, 0, 0);
    springAngleToTarget_Metropolis(m->angle + 2, m->speed + 2, m->target[2], stiffness, damping, 0, 0);
    if (!m->attached)
        mobyAttachManipulator_Metropolis(obj, joint, m);
    quatFromEulerXYZ_Metropolis(m->quaternion, m->angle);
    m->scale[0] = m->size;
    m->scale[1] = m->size;
    m->scale[2] = m->size;
    /* Each active update consumes the requested rotation and scale. */
    clearQuadword(m->target);
    m->size = 1;
}
