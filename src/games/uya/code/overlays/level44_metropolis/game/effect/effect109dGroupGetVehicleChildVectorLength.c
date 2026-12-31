// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001DBE74

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    char pad[12];
    float radius;
    Vector pos;
} Moby;

typedef struct {
    char pad[624];
    Vector velocity;
} Child;

extern float D_001DBE74;
extern Child *vehicleChildFindByOwner_Metropolis(Moby *);
extern float vecLength_Metropolis(float *);
extern float vaFastArcTan_Metropolis(float, float);
extern float vecDistance3_Metropolis(float *, float *);
extern float angleAbsDelta_Metropolis(float, float);
extern float vecDot3_Metropolis(float *, float *);
extern float angleAddWrapPi_Metropolis(float, float);
extern float angleSubWrapPi_Metropolis(float, float);

float effect109dGroupGetVehicleChildVectorLength_Metropolis(Moby *obj, Moby *owner, float heading)
{
    register Child *child __asm__("$17") = vehicleChildFindByOwner_Metropolis(owner);
    float direction, distance, limit;
    register float angle __asm__("$f22");

    __asm__ ("" : "+r"(child));
    if (child) {
        if (vecLength_Metropolis(child->velocity) < 0.00833333377f)
            return 0.0f;
        direction = vaFastArcTan_Metropolis(child->velocity[0], child->velocity[1]);
        angle = vaFastArcTan_Metropolis(obj->pos[0] - owner->pos[0], obj->pos[1] - owner->pos[1]);
        distance = vecDistance3_Metropolis(owner->pos, obj->pos);
        if (distance > owner->radius * 3.0f)
            limit = 30.0f;
        else if (distance > owner->radius * 2.0f)
            limit = 60.0f;
        else
            limit = 90.0f;

        if (angleAbsDelta_Metropolis(direction, angle) < limit * 0.0174532925f && distance < D_001DBE74) {
            struct { Vector normal; UyaQuadword copy; } pair;
            Vector delta;
            UyaQuadword diff;

            /* Retail keeps the displacement beside the perpendicular vector. */
            pair.normal[0] = -child->velocity[1];
            pair.normal[1] = child->velocity[0];
            pair.normal[2] = 0.0f;
            diff = loadVector(obj->pos);
            __asm__ ("vsub.xyz %0,%0,%1" : "+j"(diff) : "j"(loadVector(owner->pos)));
            __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)delta) : "j"(diff) : "memory");
            pair.copy = *(UyaQuadword *)delta;

            {
                float side;
                if (vecDot3_Metropolis(child->velocity, pair.normal) > 0.0f)
                    side = angleAddWrapPi_Metropolis(angle, 1.57079637f);
                else
                    side = angleSubWrapPi_Metropolis(angle, -1.57079637f);
                angle = angleSubWrapPi_Metropolis(side, heading);
            }
            __asm__ ("" : "+f"(angle));
            return angle;
        }
    }

    return 0.0f;
}
