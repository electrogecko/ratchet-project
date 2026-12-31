// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    Vector forward, axis, side, pos;
    char pad[84];
    int index;
} Context;
typedef struct {
    Vector pad[2], offset;
    char pad1[1072];
} Camera;

extern Camera D_0024A0A0[];
extern void cameraCopyPlayerAnchor_Metropolis(Context *, float *);
extern void vecScale_Metropolis(float *, float *, float);
extern float vecDot3_Metropolis(float *, float *);
extern float vecLength_Metropolis(float *);
extern float vaFastArcSin_Metropolis(float);

float cameraMeasureTargetAngle_Metropolis(Context *c, float scale)
{
    Vector anchor, point, delta, projection;
    Camera *cam = &D_0024A0A0[c->index];
    float *axis = c->axis;
    float dot, length, angle;

    cameraCopyPlayerAnchor_Metropolis(c, anchor);
    vecScale_Metropolis(point, cam->offset, scale);
    {
        UyaQuadword target = loadVector(anchor);
        UyaQuadword origin = loadVector(c->pos);
        UyaQuadword current = loadVector(point);
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(current) : "j"(target));
        storeVector(point, current);
        current = loadVector(point);
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(current) : "j"(origin));
        storeVector(delta, current);
    }

    dot = vecDot3_Metropolis(delta, axis);
    vecScale_Metropolis(projection, axis, dot);
    storeLoadedDifferenceXYZ(delta, delta, projection);
    dot = vecDot3_Metropolis(delta, c->forward);
    length = vecLength_Metropolis(delta);
    if (length == 0.0f)
        return 0.0f;
    angle = 1.57079632679f - vaFastArcSin_Metropolis(dot / length);
    if (vecDot3_Metropolis(delta, c->side) < 0.0f)
        angle = -angle;
    return angle;
}
