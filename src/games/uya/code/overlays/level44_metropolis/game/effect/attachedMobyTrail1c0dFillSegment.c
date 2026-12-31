// shelf-compile-profile: g16_opt_stack_vu0_fpu1_ps2eeas_g8

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef struct {
    float pos[4], velocity[4], origin[4], direction[4], angles[4];
    int age;
    u8 flags, alpha;
    short unused;
    float dx, dy;
} Segment;
extern float randomFloatRange_Metropolis(float, float);
extern int randomIntMod_Metropolis(int);
extern void randomDiscOffsetVector_Metropolis(float *, float);
extern void vecTransformByMatrix3_Metropolis(float *, float *, float *);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);

void attachedMobyTrail1c0dFillSegment_Metropolis(
    u8 *obj, int index, float *pos, float *matrix,
    float scale, float range, float rotation, float size, float speed)
{
    register u8 *saved __asm__("$19") = obj;
    register int idx __asm__("$18") = index;
    register float *mat __asm__("$20") = matrix;
    register u8 *p __asm__("$17") = *(u8 **)(saved + 104);
    register Segment *originSlot __asm__("$5");
    register Segment *directionSlot __asm__("$4");
    register Segment *velocitySlot __asm__("$6");
    register Segment *anglesSlot __asm__("$7");
    float velocity[4] __attribute__((aligned(16)));
    float point[4] __attribute__((aligned(16)));
    register Segment *base __asm__("$3");
    register Segment *s __asm__("$16");
    register int stride __asm__("$16");

    /* Retail uses the previous stack contents for modes outside 1 through 4. */
    switch (p[976]) {
    case 1:
        velocity[0] = randomFloatRange_Metropolis(2.f, 4.f) * scale * (1.f / 60);
        velocity[1] = randomFloatRange_Metropolis(3.f, p[978] + 4.f) * scale * (1.f / 60) * .5f;
        if (randomIntMod_Metropolis(2))
            velocity[1] = -velocity[1];
        velocity[2] = randomFloatRange_Metropolis(0.f, 1.f) * (1.f / 60);
        *(UyaQuadword *)point = *(UyaQuadword *)pos;
        break;
    case 2:
    case 3:
    case 4:
        randomDiscOffsetVector_Metropolis(velocity, scale * 4.f * (1.f / 60));
        velocity[2] = randomFloatRange_Metropolis(0.f, 4.f) * (1.f / 60);
        randomDiscOffsetVector_Metropolis(point, range);
        point[2] = randomFloatRange_Metropolis(0.f, range * .25f);
        storeLoadedSumXYZ(point, point, pos);
        break;
    }
    {
        register float *in __asm__("$5") = velocity;
        register float *m __asm__("$6") = mat;

        __asm__("" : "+r"(m));
        __asm__("" : "+r"(in));
        vecTransformByMatrix3_Metropolis(velocity, in, m);
    }

    /* Keep separate destination registers for the five aligned quadword copies. */
    stride = sizeof(Segment);
    base = (Segment *)(p + idx * stride);
    originSlot = base;
    s = base;
    directionSlot = base;
    velocitySlot = base;
    anglesSlot = base;
    __asm__("" : "+r"(originSlot), "+r"(s), "+r"(directionSlot), "+r"(velocitySlot), "+r"(anglesSlot));
    *(UyaQuadword *)base->pos = *(UyaQuadword *)point;
    {
        register UyaQuadword tmp __asm__("$2") = *(UyaQuadword *)point;
        *(UyaQuadword *)originSlot->origin = tmp;
    }
    {
        register UyaQuadword tmp __asm__("$3") = *(UyaQuadword *)velocity;
        *(UyaQuadword *)directionSlot->direction = tmp;
    }
    *(UyaQuadword *)velocitySlot->velocity = *(UyaQuadword *)velocity;
    *(UyaQuadword *)anglesSlot->angles = *(UyaQuadword *)(saved + 240);

    s->pos[3] = randomFloatRange_Metropolis(rotation * .75f, rotation * 1.25f) * 2.f * 3.14159265f / 60.f;
    s->velocity[3] = randomFloatRange_Metropolis(speed * .75f, speed * 2.f);
    s->angles[3] = randomFloatRange_Metropolis(size * .5f, size * 1.5f);
    s->age = 0;
    s->flags = 0;
    s->dy = 0.f;
    s->dx = 0.f;
    s->direction[2] = 0.f;
    s->alpha = 127;
    vecNormalizeToLength_Metropolis(s->direction, s->direction, 1.f);
}
