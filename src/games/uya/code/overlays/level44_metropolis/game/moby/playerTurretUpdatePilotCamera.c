// shelf-compile-profile: g16_opt_stack_vu0_ps2eeas_g16
// shelf-hoist-only: D_1DB2F0 D_1DB318

#include "metropolis_vector.h"

typedef unsigned char u8;
extern struct {
    u8 pad[164];
    u8 settings[8];
} D_1A5990;
extern float D_1DB2F0[4];
extern float D_1DB318[2];
extern float D_00242AB0[4];
extern void vecTransformByMatrix3_Metropolis(float *, float *, u8 *);
extern void aimPoseUpdateFromTargetContext_Metropolis(u8 *, u8 *, float *, float *, float *, int, float);
extern void aimPoseApplyCameraScriptedVectors_Metropolis(u8 *, int);
extern void cameraRequestProjectionScaleTransition_Metropolis(int, int, int, float, float, float, float);

void playerTurretUpdatePilotCamera_Metropolis(u8 *obj)
{
    u8 *state = *(u8 **)(obj + 104);
    u8 *player = *(u8 **)(*(u8 **)(state + 504) + 728);
    int id = *(int *)(player + 9540);
    int setting;
    float position[4] __attribute__((aligned(16)));

    setting = D_1A5990.settings[id];
    if (player && (*(int *)(*(u8 **)(player + 9524) + 420) & 4))
        *(int *)(state + 496) ^= 1;

    vecTransformByMatrix3_Metropolis(position, D_1DB2F0, obj + 192);
    storeLoadedSumXYZ(position, position, (float *)(obj + 16));
    aimPoseUpdateFromTargetContext_Metropolis(
        state + 512, *(u8 **)(player + 9524), position, D_00242AB0, position, setting, 1.0f);

    if (player[6676]) {
        int camera = (*(u8 **)(*(u8 **)(state + 504) + 728))[9417];
        aimPoseApplyCameraScriptedVectors_Metropolis(state + 512, camera);
        cameraRequestProjectionScaleTransition_Metropolis(camera, 0, 0,
            D_1DB318[*(int *)(state + 496)] * 0.017453292f, 0.005f, 0.2f, 0.0f);
    }
}
