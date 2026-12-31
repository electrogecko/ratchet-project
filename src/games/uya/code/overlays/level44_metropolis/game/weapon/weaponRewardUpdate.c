// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001DC0CC

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef unsigned short u16;
extern int *D_002412A0;
extern float D_001DC0CC;
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern void guberMobyEnsureStatic_Metropolis(u8 *, int, int);
extern int mobyConsumeStateEntryLatch_Metropolis(u8 *);
extern float angleAddWrapPi_Metropolis(float, float);
extern void quatSineHalfAngle_Metropolis(float *, float *, float);
extern void vecRotateByQuatVector_Metropolis(float *, float *, float *);
extern void matrixExtractEulerLikeRotation_Metropolis(float *, float *);
extern void weaponRewardDrawOrbitingEffects_Metropolis(u8 *);
extern int weaponRewardPlayerNeedsMaskedWeapon_Metropolis(u8 *, u8 *);
extern u8 *vaGetMissionDef_Metropolis(int);
extern float vecDistanceSquared_Metropolis(float *, float *);
extern int weaponRewardPlayerCanClaim_Metropolis(u8 *, u8 *, int);
extern void mobySetStateAndRememberPrevious_Metropolis(u8 *, int, int);

/* Share the caller's aligned vector across the two rotation paths. */
#define ROTATE_REWARD(obj, temp) { \
    if (*(float *)(obj + 240) == 0 && *(float *)(obj + 244) == 0) { \
        *(float *)(obj + 248) = angleAddWrapPi_Metropolis(*(float *)(obj + 248), .0785398185f); \
    } else { \
        quatSineHalfAngle_Metropolis(temp, (float *)(obj + 224), .0785398185f); \
        vecRotateByQuatVector_Metropolis((float *)(obj + 192), (float *)(obj + 192), temp); \
        vecRotateByQuatVector_Metropolis((float *)(obj + 208), (float *)(obj + 208), temp); \
        matrixExtractEulerLikeRotation_Metropolis((float *)(obj + 192), (float *)(obj + 240)); \
    } \
}

void weaponRewardUpdate_Metropolis(u8 *obj)
{
    float temp[4] __attribute__((aligned(16)));
    int i;

    switch (obj[32]) {
    case 0:
        vecNormalizeToLength_Metropolis(temp, (float *)(obj + 224), .75f);
        storeLoadedSumXYZ((float *)(obj + 16), (float *)(obj + 16), temp);
        guberMobyEnsureStatic_Metropolis(obj, -1, 1);
        mobySetStateAndRememberPrevious_Metropolis(obj, 1, -1);
        break;

    case 1:
        if (mobyConsumeStateEntryLatch_Metropolis(obj))
            *(u16 *)(obj + 52) &= ~0x41;
        ROTATE_REWARD(obj, temp);
        if (obj[49])
            weaponRewardDrawOrbitingEffects_Metropolis(obj);

        for (i = 0; i < *D_002412A0; i++) {
            u8 *player = vaGetMissionDef_Metropolis(i);
            if (player &&
                vecDistanceSquared_Metropolis((float *)(player + 160), (float *)(obj + 16)) < D_001DC0CC) {
                if (weaponRewardPlayerCanClaim_Metropolis(player, obj, 1)) {
                    *(u16 *)(obj + 52) |= 0x41;
                    mobySetStateAndRememberPrevious_Metropolis(obj, 2, -1);
                    break;
                }
                if (weaponRewardPlayerNeedsMaskedWeapon_Metropolis(player, obj)) {
                    mobySetStateAndRememberPrevious_Metropolis(obj, 2, -1);
                    break;
                }
            }
        }
        break;

    case 2:
        (*(u16 *)(obj + 150))++;
        if (obj[49]) {
            weaponRewardDrawOrbitingEffects_Metropolis(obj);
            ROTATE_REWARD(obj, temp);
        }
        if (*(u16 *)(obj + 150) > 90) {
            *(u16 *)(obj + 52) &= ~0x41;
            mobySetStateAndRememberPrevious_Metropolis(obj, 1, -1);
        }
        break;

    case 3:
        if (obj[49])
            weaponRewardDrawOrbitingEffects_Metropolis(obj);
        break;
    }
}
