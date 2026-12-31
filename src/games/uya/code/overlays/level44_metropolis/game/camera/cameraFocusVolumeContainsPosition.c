// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    Vector matrix[4], inverse[4];
} Volume;

typedef struct {
    Volume base;
    float radius;
    float pad[3];
} Capsule;

extern Volume *D_00248680, *D_002486AC, *D_002486A4;
extern Capsule *D_0024869C;
extern void vecTransformByMatrix3_Metropolis(float *, float *, void *);
extern float vecLength3_Metropolis(float *);
extern float vecLength_Metropolis(float *);
extern float vecDistance_Metropolis(float *, float *);

static inline void relativePosition(float *delta, float *pos, float *center)
{
    register UyaQuadword a __asm__("vf2") = loadVector(pos);
    register UyaQuadword b __asm__("vf1") = loadVector(center);
    __asm__("vsub.xyz %0,%0,%1" : "+j"(a) : "j"(b));
    storeVector(delta, a);
}

static inline void endDelta(float *end, float *local, float *saved, Capsule *capsule)
{
    register UyaQuadword a __asm__("vf1"), b __asm__("vf2");

    a = loadVector(capsule->base.matrix[3]);
    b = loadVector(local);
    __asm__("vadd.xyz %0,%0,%1" : "+j"(b) : "j"(a));
    storeVector(local, b);

    a = loadVector(saved);
    b = loadVector(local);
    __asm__("vsub.xyz %0,%0,%1" : "+j"(a) : "j"(b));
    storeVector(end, a);
}

int cameraFocusVolumeContainsPosition_Metropolis(float *position, int *focus, float margin)
{
    Vector pos, end, delta, local;
    float *saved = pos;
    Capsule *capsule;
    float radius;
    int inside;

    *(UyaQuadword *)pos = *(UyaQuadword *)position;

    switch (focus[4]) {
    case 3: {
        Volume *v;

        v = &D_00248680[focus[5]];

        relativePosition(delta, pos, v->matrix[3]);
        delta[3] = 0.f;
        vecTransformByMatrix3_Metropolis(local, delta, v->inverse);

        return local[0] >= -1.f && local[0] <= 1.f &&
               local[1] >= -1.f && local[1] <= 1.f &&
               local[2] >= -1.f && local[2] <= 1.f;
    }

    case 6: {
        Volume *v;

        v = &D_002486AC[focus[5]];

        relativePosition(delta, pos, v->matrix[3]);
        delta[3] = 0.f;
        vecTransformByMatrix3_Metropolis(local, delta, v->inverse);

        inside = 0;
        if (vecLength3_Metropolis(local) < 1.f && local[2] >= -1.f && local[2] <= 1.f)
            inside = 1;
        return inside;
    }

    case 5: {
        Volume *v;

        v = &D_002486A4[focus[5]];
        /* Only the sphere expands by the caller-supplied margin. */
        radius = vecLength_Metropolis(v->matrix[0]) + margin;
        return vecDistance_Metropolis(pos, v->matrix[3]) < radius;
    }

    case 7:
        capsule = &D_0024869C[focus[5]];

        relativePosition(delta, pos, capsule->base.matrix[3]);
        delta[3] = 0.f;
        vecTransformByMatrix3_Metropolis(local, delta, capsule->base.inverse);
        if (vecLength3_Metropolis(local) < 1.f && local[2] >= -1.f && local[2] <= 1.f)
            return 1;

        /* Check the positive end first. */
        end[0] = 0.f;
        end[1] = 0.f;
        end[2] = 1.f;
        end[3] = 1.f;
        vecTransformByMatrix3_Metropolis(local, end, capsule);
        endDelta(end, local, saved, capsule);
        if (vecLength_Metropolis(end) < capsule->radius)
            return 1;

        end[0] = 0.f;
        end[1] = 0.f;
        end[2] = -1.f;
        end[3] = 1.f;
        vecTransformByMatrix3_Metropolis(local, end, capsule);
        endDelta(end, local, saved, capsule);
        if (vecLength_Metropolis(end) < capsule->radius)
            return 1;
        break;
    }
    return 0;
}
