// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    Vector pos, pad[2], last, gap, target, center, skip[4], previous, tail[6];
} Track;
typedef struct {
    Vector target, current;
    float yawRate, pitchRate, distanceRate, pad, height;
} Spring;
typedef struct {
    Vector eye, pad[5];
    Track track;
    Spring spring;
} State;
typedef struct {
    char pad[48];
    Vector pos;
    char skip[48];
    State *state;
    char gap[32];
    int index;
} Camera;
typedef struct { char pad[256]; int mode; char gap[34]; short fast; } Player;
typedef struct { char pad[32]; Vector up; char gap[192]; Player player; char skip[584]; } View;
extern View D_0024A0A0[];
extern Vector D_0025BA30;
extern float vecLength_Metropolis(float *);
extern void cameraUpdateForwardDistanceBoost_Metropolis(Camera *, float *, float *);
extern float cameraEaseScalarSpring_Metropolis(float, float, float *, float, float, float);
extern float vecDot3_Metropolis(float *, float *);
extern float vaFastArcSin_Metropolis(float);
extern float cameraEaseAngleSpring_Metropolis(float, float, float *, float, float, float);
extern void vecScale_Metropolis(float *, float *, float);
extern void vecCross_Metropolis(float *, float *, float *);
extern void vecRotateAroundAxis_Metropolis(float *, float *, float *, float);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern int vaCollsphereFix_Metropolis(float *, float, int, int);

static inline float magnitude(float x)
{
    float y;
    __asm__ ("abs.s %0,%1" : "=f"(y) : "f"(x));
    return y;
}

/* The correction is applied in place to four positions. Preserve each
 * position's w lane and the order of the VU0 memory accesses. */
static inline UyaQuadword readPosition(const float *p)
{
    UyaQuadword v;
    __asm__ volatile ("lqc2 %0,%1" : "=j"(v) : "m"(*(const UyaQuadword *)p));
    return v;
}

enum ShiftOrder { DELTA_FIRST, DELTA_FIRST_VF2, POSITION_FIRST };

static inline void shift(float *dst, const float *delta, enum ShiftOrder order)
{
    UyaQuadword x, y;
    if (order == POSITION_FIRST) {
        x = readPosition(dst);
        y = readPosition(delta);
    } else {
        y = readPosition(delta);
        x = readPosition(dst);
    }
    if (order == DELTA_FIRST_VF2) {
        register UyaQuadword v __asm__("vf2") = x;
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(v) : "j"(y));
        x = v;
    } else
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(x) : "j"(y));
    __asm__ volatile ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)dst) : "j"(x));
}

void cameraRecomputeEyeFromDistanceVector_Metropolis(Camera *cam)
{
    View *view = &D_0024A0A0[cam->index];
    Player *player = &D_0024A0A0[cam->index].player;
    State *state = cam->state;
    Track *track = &state->track;
    Spring *spring = &state->spring;
    Vector vertical, forward, up, flat, axis, rotated, offset, center, old, delta;
    float rate, limit;
    float desired, distance, dotA, dotB;
    register float result __asm__("$f20");
    register float halfPi __asm__("$f1");
    float pitch = 0.f, current, dot, lengths, sign;
    register float yaw __asm__("$f13");
    int i, hit;

    storeLoadedSumXYZ(state->eye, state->track.target, state->spring.target);
    desired = vecLength_Metropolis(spring->target);
    distance = vecLength_Metropolis(state->spring.current);
    cameraUpdateForwardDistanceBoost_Metropolis(cam, &rate, &limit);
    distance = cameraEaseScalarSpring_Metropolis(distance, desired, &state->spring.distanceRate, rate, limit, 0.f);

    dotA = vecDot3_Metropolis(spring->target, view->up);
    if (!(magnitude(desired) < 0.0001f)) {
        float f = dotA / desired;
        if (f > 1.f)
            f = 1.f;
        else if (f < -1.f)
            f = -1.f;
        pitch = vaFastArcSin_Metropolis(f);
    }

    dotB = vecDot3_Metropolis(spring->current, view->up);
    if (magnitude(distance) < 0.0001f)
        current = 0.f;
    else {
        float f = dotB / distance;
        if (f > 1.f)
            f = 1.f;
        else if (f < -1.f)
            f = -1.f;
        current = vaFastArcSin_Metropolis(f);
    }

    current = cameraEaseAngleSpring_Metropolis(current, pitch, &spring->pitchRate, 0.015f, 0.2f, 0.f);

    /* Project both directions onto the plane perpendicular to view up. */
    vecScale_Metropolis(vertical, view->up, dotA);
    storeLoadedDifferenceXYZ(forward, spring->target, vertical);
    vecScale_Metropolis(up, view->up, dotB);
    storeLoadedDifferenceXYZ(flat, spring->current, up);
    dot = vecDot3_Metropolis(forward, flat);
    lengths = vecLength_Metropolis(forward) * vecLength_Metropolis(flat);
    if (lengths < 0.0001f)
        yaw = 0.f;
    else {
        float angle = vaFastArcSin_Metropolis(dot / lengths);
        halfPi = 1.5707964f;
        yaw = halfPi - angle;
    }

    if (player->fast && player->mode != 125)
        result = cameraEaseAngleSpring_Metropolis(0.f, yaw, &spring->yawRate, 0.2f, 0.2f, 0.f);
    else
        result = cameraEaseAngleSpring_Metropolis(0.f, yaw, &spring->yawRate, 0.015f, 0.2f, 0.f);

    vecCross_Metropolis(axis, flat, view->up);
    sign = vecDot3_Metropolis(axis, forward) >= 0.f ? 1.f : -1.f;
    vecRotateAroundAxis_Metropolis(rotated, flat, view->up, result * sign);
    vecCross_Metropolis(axis, view->up, rotated);
    vecRotateAroundAxis_Metropolis(rotated, rotated, axis, current);
    vecNormalizeToLength_Metropolis(spring->current, rotated, distance);

    vecScale_Metropolis(offset, view->up, spring->height);
    storeLoadedSumXYZ(center, offset, track->center);
    storeLoadedSumXYZ(cam->pos, center, spring->current);
    *(UyaQuadword *)old = *(UyaQuadword *)cam->pos;

    hit = 0;
    for (i = 0; i < 3; i++) {
        if (vaCollsphereFix_Metropolis(cam->pos, 0.25f, 54, 0)) {
            *(UyaQuadword *)cam->pos = *(UyaQuadword *)D_0025BA30;
            hit = 1;
        } else
            break;
    }

    /* Propagate the total correction once, even after multiple contacts. */
    if (hit) {
        UyaQuadword saved = readPosition(old);
        UyaQuadword value = readPosition(cam->pos);
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(value) : "j"(saved));
        storeVector(delta, value);

        shift(track->pos, delta, DELTA_FIRST_VF2);
        shift(track->center, delta, DELTA_FIRST);
        shift(track->previous, delta, DELTA_FIRST_VF2);
        shift(track->last, delta, POSITION_FIRST);
    }
}
