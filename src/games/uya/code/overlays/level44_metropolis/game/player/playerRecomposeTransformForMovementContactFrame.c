// shelf-compile-profile: g8_opt_stack_fpu2_ps2eeas_g8

#include "metropolis_quadword.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    char pad[32];
    Vector matrix[4];
    char pad1[80];
    Vector rotation;
    float pad2, velocity;
} Player;

extern float vecDot3_Metropolis(float *, float *);
extern float vaFastArcTan_Metropolis(float, float);
extern void vecCross_Metropolis(float *, float *, float *);
extern void matrixFromEuler4x4Scalar_Metropolis(Vector *, float *);
extern void matrixMultiply4x4_Metropolis(Vector *, Vector *, Vector *);
extern void vecTransformByMatrix4_Metropolis(float *, float *, Vector *);
extern float springAngleToTarget_Metropolis(float *, float *, int, float, float, float, float);
extern void matrixExtractEulerLikeRotation_Metropolis(Vector *, float *);

static inline float root(float x)
{
    __asm__ ("sqrt.s %0,%1" : "=f"(x) : "f"(x));
    return x;
}

void playerRecomposeTransformForMovementContactFrame_Metropolis(Player *p, float *normal, Vector *out, float *rotation, float spring, float damping, float bias)
{
    Vector yMatrix[4], zMatrix[4], euler, cross;
    float step = 0.0f;
    float dot, angle, yaw, pitch;

    *(UyaQuadword *)out[0] = *(UyaQuadword *)p->matrix[0];
    *(UyaQuadword *)out[1] = *(UyaQuadword *)p->matrix[1];
    *(UyaQuadword *)out[2] = *(UyaQuadword *)p->matrix[2];
    *(UyaQuadword *)out[3] = *(UyaQuadword *)p->matrix[3];
    dot = vecDot3_Metropolis(normal, out[2]);
    angle = vaFastArcTan_Metropolis(dot, root(1.0f - dot * dot));
    vecCross_Metropolis(cross, normal, out[2]);
    if (cross[2] < 0.99f) {
        yaw = vaFastArcTan_Metropolis(cross[0], cross[1]);
        euler[1] = euler[0] = 0.0f;
        euler[2] = -yaw;
        matrixFromEuler4x4Scalar_Metropolis(zMatrix, euler);
        matrixMultiply4x4_Metropolis(out, zMatrix, out);
        vecTransformByMatrix4_Metropolis(cross, cross, zMatrix);
        pitch = vaFastArcTan_Metropolis(cross[2], cross[0]);
        euler[2] = euler[0] = 0.0f;
        euler[1] = -pitch;
        matrixFromEuler4x4Scalar_Metropolis(yMatrix, euler);
        matrixMultiply4x4_Metropolis(out, yMatrix, out);
        vecTransformByMatrix4_Metropolis(cross, cross, yMatrix);
    } else {
        pitch = yaw = 0.0f;
    }

    /* Retail uses integer zero stores for the remaining Euler axes. */
    if (rotation) {
        euler[2] = angle;
        ((int *)euler)[0] = 0;
    } else {
        springAngleToTarget_Metropolis(&step, &p->velocity, 0, angle, spring, damping, bias);
        euler[2] = step;
        ((int *)euler)[0] = 0;
    }
    ((int *)euler)[1] = 0;
    matrixFromEuler4x4Scalar_Metropolis(zMatrix, euler);
    matrixMultiply4x4_Metropolis(out, zMatrix, out);
    euler[1] = pitch;
    ((int *)euler)[2] = 0;
    matrixFromEuler4x4Scalar_Metropolis(yMatrix, euler);
    matrixMultiply4x4_Metropolis(out, yMatrix, out);
    euler[2] = yaw;
    ((int *)euler)[1] = 0;
    matrixFromEuler4x4Scalar_Metropolis(zMatrix, euler);
    matrixMultiply4x4_Metropolis(out, zMatrix, out);
    if (rotation)
        matrixExtractEulerLikeRotation_Metropolis(out, rotation);
    else
        matrixExtractEulerLikeRotation_Metropolis(out, p->rotation);
}
