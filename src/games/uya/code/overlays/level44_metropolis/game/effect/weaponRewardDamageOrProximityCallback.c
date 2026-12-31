// shelf-compile-profile: g32_opt_stack_ps2eeas_g32
// shelf-hoist-only: D_001DC0FC D_001DC0CC

typedef unsigned char u8;
extern int D_001DC0FC;
extern float D_001DC0CC;
extern int g_family2CurrentTick_Metropolis[];
extern u8 *vaPlayerStructArray_Metropolis[8];
extern void mobySetStateAndRememberPrevious_Metropolis(u8 *, int, int);
extern int weaponRewardHasQueuedCleanupEvent_Metropolis(u8 *);
extern void weaponRewardQueueCleanupEvent_Metropolis(u8 *);
extern float vecDistanceSquared_Metropolis(float *, float *);
extern int weaponRewardPlayerCanClaim_Metropolis(u8 *, u8 *, int);
extern int weaponRewardPlayerNeedsMaskedWeapon_Metropolis(u8 *, u8 *);
extern void weaponRewardQueueClaimEvent_Metropolis(u8 *, int);
extern int mobyConsumeStateEntryLatch_Metropolis(u8 *);
extern int weaponRewardHasQueuedMaskEvent_Metropolis(u8 *);
extern void weaponRewardQueueMaskEvent_Metropolis(u8 *);

int weaponRewardDamageOrProximityCallback_Metropolis(u8 *obj, int reset)
{
    int *p = *(int **)(obj + 104);
    int i;

    if (reset) {
        p[0] = -1;
        *(unsigned int *)(p + 1) = 0xffffffffu;
        p[3] = g_family2CurrentTick_Metropolis[0];
        return 0;
    }

    switch (obj[32]) {
    case 0:
        break;
    case 1:
    case 2:
        if (p[3] + D_001DC0FC < g_family2CurrentTick_Metropolis[0]) {
            mobySetStateAndRememberPrevious_Metropolis(obj, 4, -1);
            if (!weaponRewardHasQueuedCleanupEvent_Metropolis(obj))
                weaponRewardQueueCleanupEvent_Metropolis(obj);
            break;
        }
        for (i = 0; i < 8; ++i) {
            u8 *player = vaPlayerStructArray_Metropolis[i];
            if (player && vecDistanceSquared_Metropolis((float *)(player + 160), (float *)(obj + 16)) < D_001DC0CC &&
                (weaponRewardPlayerCanClaim_Metropolis(player, obj, 1) ||
                 weaponRewardPlayerNeedsMaskedWeapon_Metropolis(player, obj))) {
                weaponRewardQueueClaimEvent_Metropolis(obj, *(int *)player);
                break;
            }
        }
        break;
    case 3:
        if (mobyConsumeStateEntryLatch_Metropolis(obj) && !weaponRewardHasQueuedMaskEvent_Metropolis(obj))
            weaponRewardQueueMaskEvent_Metropolis(obj);
        break;
    }
    return 0;
}
