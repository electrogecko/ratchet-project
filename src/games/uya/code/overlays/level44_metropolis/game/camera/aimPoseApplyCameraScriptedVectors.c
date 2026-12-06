/* shelf-compile-profile: opt_stack */

typedef unsigned int u128 __attribute__((mode(TI)));

struct AimPoseScripted {
    unsigned char pad0[48];
    float pos[4];
    float pitch;
    unsigned char pad1[28];
    float yaw;
    unsigned char pad2[112];
    float yawOff;
    float pitchOff;
};

extern float angleAddWrapPi_Metropolis(float, float);
extern void cameraSetScriptedModeStartVector_Metropolis(void *, float *);
extern void cameraSetScriptedModeEndVector_Metropolis(void *, float *);

void aimPoseApplyCameraScriptedVectors_Metropolis(struct AimPoseScripted *pose, void *cam)
{
    float rot[4];
    float tmp[4];

    *(u128 *)tmp = 0;
    tmp[1] = pose->yaw;
    tmp[2] = pose->pitch;
    *(u128 *)rot = *(u128 *)tmp;
    rot[1] = angleAddWrapPi_Metropolis(rot[1], pose->yawOff);
    rot[2] = angleAddWrapPi_Metropolis(rot[2], pose->pitchOff);
    cameraSetScriptedModeStartVector_Metropolis(cam, pose->pos);
    cameraSetScriptedModeEndVector_Metropolis(cam, rot);
}
