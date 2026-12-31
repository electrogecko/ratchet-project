// shelf-compile-profile: g16_opt_stack_ps2eeas_g16
// shelf-hoist-only: D_001D75C0

#include "metropolis_quadword.h"

typedef union { float v[4]; UyaQuadword q; } Vec;
typedef struct { Vec color, position; } Point;
typedef struct { int pad[4], state, pad2[3]; Vec previous; } Light;

extern Light D_00262B80[];
extern Point D_00262A80[];
extern Vec D_001D75C0, D_002629C0[];
extern float D_00249FD8[];
extern float angleAddWrapPi_Metropolis(float, float);
extern float vaFastCosf_Metropolis(float);
extern float vaFastSinf_Metropolis(float);
extern float vecDistance_Metropolis(Vec *, Vec *);
extern void AttachPointLight_Metropolis(int);
extern void ReattachPointLight_Metropolis(int);

void UpdatePointLights_Metropolis(void)
{
    int i;
    float angle;
    typedef struct { Vec pad[52], ambient, direction; } Lighting;
    Lighting *lights;

    D_002629C0[0].q = D_001D75C0.q;
    lights = (Lighting *)((unsigned)D_002629C0 - 52 * sizeof(Vec));
    angle = angleAddWrapPi_Metropolis(D_00249FD8[0], -.8f);
    lights->direction.v[0] = vaFastCosf_Metropolis(angle) * .866f;
    lights->direction.v[1] = vaFastSinf_Metropolis(angle) * .866f;
    lights->direction.v[2] = -.5f;
    lights->direction.v[3] = 0.f;

    for (i = 0; i < 8; i++) {
        Point *point = &D_00262A80[i];
        Light *light = &D_00262B80[i];

        if (!light->state)
            continue;
        if (vecDistance_Metropolis(&point->position, &light->previous) > 1.f ||
            __builtin_fabsf(point->position.v[3] - light->previous.v[3]) > 1.f) {
            light->previous.q = point->position.q;
            if (light->state == 1) {
                AttachPointLight_Metropolis(i);
                light->state = 2;
            } else if (light->state == 2)
                ReattachPointLight_Metropolis(i);
        }
    }
}
