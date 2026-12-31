// shelf-compile-profile: g8_opt_stack_fpu2_ps2eeas_g8

typedef float Vec[4] __attribute__((aligned(16)));
typedef float Mat[16] __attribute__((aligned(16)));
extern void matrixCopy3x3To4x4_Metropolis(float *, const float *);
extern float vecDot3_Metropolis(const float *, const float *);
extern float vaFastArcTan_Metropolis(float, float);
extern void vecCross_Metropolis(float *, const float *, const float *);
extern void matrixFromEuler4x4Scalar_Metropolis(float *, const float *);
extern void matrixMultiply4x4_Metropolis(float *, const float *, const float *);
extern void vecTransformByMatrix4_Metropolis(float *, const float *, const float *);
extern float springAngleToTarget_Metropolis(float *, float *, float, float, float, float, int);
extern void matrixExtractEulerLikeRotation_Metropolis(const float *, float *);

void tankBuildWeaponAimRotation_Metropolis(float *base, float *rotation, float *speed, float *aim, float stiffness, float damping, float limit)
{
    Mat my, mz, current;
    Vec euler, axis;
    float turn = 0;
    float saved = rotation[2];
    float dot, angle, yaw, pitch, length;

    matrixCopy3x3To4x4_Metropolis(current, base);
    dot = vecDot3_Metropolis(aim, current + 8);
    __asm__("sqrt.s %0,%1" : "=f"(length) : "f"(1.0f - dot * dot));
    angle = vaFastArcTan_Metropolis(dot, length);
    vecCross_Metropolis(axis, aim, current + 8);
    /* Align the rotation axis before applying the spring step. */
    if (axis[2] < 0.99f) {
        yaw = vaFastArcTan_Metropolis(axis[0], axis[1]);
        euler[0] = 0;
        euler[1] = 0;
        euler[2] = -yaw;
        matrixFromEuler4x4Scalar_Metropolis(mz, euler);
        matrixMultiply4x4_Metropolis(current, mz, current);
        vecTransformByMatrix4_Metropolis(axis, axis, mz);
        pitch = vaFastArcTan_Metropolis(axis[2], axis[0]);
        euler[0] = 0;
        euler[2] = 0;
        euler[1] = -pitch;
        matrixFromEuler4x4Scalar_Metropolis(my, euler);
        matrixMultiply4x4_Metropolis(current, my, current);
        vecTransformByMatrix4_Metropolis(axis, axis, my);
    } else {
        yaw = 0;
        pitch = 0;
    }
    springAngleToTarget_Metropolis(&turn, speed, angle, stiffness, damping, limit, 0);
    euler[0] = 0;
    euler[1] = 0;
    euler[2] = turn;
    matrixFromEuler4x4Scalar_Metropolis(mz, euler);
    matrixMultiply4x4_Metropolis(current, mz, current);
    euler[2] = 0;
    euler[1] = pitch;
    matrixFromEuler4x4Scalar_Metropolis(my, euler);
    matrixMultiply4x4_Metropolis(current, my, current);
    euler[1] = 0;
    euler[2] = yaw;
    matrixFromEuler4x4Scalar_Metropolis(mz, euler);
    matrixMultiply4x4_Metropolis(current, mz, current);
    matrixExtractEulerLikeRotation_Metropolis(current, rotation);
    /* Preserve the input Z angle after extraction. */
    rotation[2] = saved;
}
