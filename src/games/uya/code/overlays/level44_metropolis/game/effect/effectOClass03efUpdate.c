// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    u8 pad[16];
    Vector pos;
    u8 spare[156], view;
} Effect;

typedef struct {
    u8 pad[24];
    float angle;
    u8 pad2[52];
    u8 *target;
    u8 pad3[316];
    Vector origin;
    u8 pad4[8];
    float heading;
    u8 pad5[148];
    u8 *camera;
    u8 pad6[28];
    float speed;
    u8 pad7[508];
} View;

extern View D_0024A040[];
extern float vecDot3_Metropolis(float *, float *);
extern void vecScale_Metropolis(float *, float *, float);
extern float vecLength_Metropolis(float *);
extern float angleAbsDelta_Metropolis(float, float);

void effectOClass03efUpdate_Metropolis(Effect *obj)
{
    View *view = &D_0024A040[obj->view];
    Vector delta, projected;
    float dist;
    float threshold;

    if (view->target) {
        *(UyaQuadword *)obj->pos = *(UyaQuadword *)(view->target + 48);
        storeLoadedDifferenceXYZ(delta, obj->pos, view->origin);
        dist = vecDot3_Metropolis(delta, (float *)(view->camera + 224));
        vecScale_Metropolis(projected, (float *)(view->camera + 224), dist);

        /* Keep the distance comparison constant live through the EE absolute value. */
        threshold = 2.5f;
        __asm__ ("abs.s %0,%0" : "+f"(dist) : "f"(threshold));
        storeDifferenceXYZ(delta, delta, projected);
        if (dist < threshold) {
            if (vecLength_Metropolis(delta) < 0.1f ||
                angleAbsDelta_Metropolis(view->heading, view->angle) < 2.3561945f ||
                view->speed < 0.0016666668f) {
                obj->pos[2] = 15.0f;
                obj->pos[1] = 15.0f;
                obj->pos[0] = 15.0f;
                return;
            }

            dist = vecDot3_Metropolis(obj->pos, (float *)(view->camera + 224));
            vecScale_Metropolis(projected, (float *)(view->camera + 224), dist);
            storeLoadedDifferenceXYZ(delta, obj->pos, projected);

            dist = vecDot3_Metropolis(view->origin, (float *)(view->camera + 224));
            vecScale_Metropolis(projected, (float *)(view->camera + 224), dist);
            storeSumXYZ(obj->pos, delta, projected);
        }
    } else {
        obj->pos[2] = 5.0f;
        obj->pos[1] = 5.0f;
        obj->pos[0] = 5.0f;
    }
}
