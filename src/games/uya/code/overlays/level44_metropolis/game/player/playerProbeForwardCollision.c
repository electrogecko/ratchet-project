/* shelf-compile-profile: opt_stack */
extern void playerBuildYawOffsetMovementPoint_Metropolis(unsigned char *p, float *out, int mode, float yaw, float pitch, float distance);
extern int vaCollLineFix_Metropolis(const float *from, const float *to, int flags, void *a, void *b);
extern float vecDistance_Metropolis(const float *a, const float *b);
extern float D_0025BA20[];

int playerProbeForwardCollision_Metropolis(unsigned char *p, float *outDistance, float yawA, float yawB)
{
    float pointA[4], pointB[4];

    playerBuildYawOffsetMovementPoint_Metropolis(p, pointA, 1, *(float *)(p + 0x1F4) - 0.02f, 0.0f, yawA);
    playerBuildYawOffsetMovementPoint_Metropolis(p, pointB, 1, yawB, 0.0f, yawA);
    if (vaCollLineFix_Metropolis(pointA, pointB, 2, 0, 0) != 0) {
        if (outDistance != 0) {
            *outDistance = vecDistance_Metropolis(pointA, D_0025BA20);
        }
        return 1;
    }
    return 0;
}
