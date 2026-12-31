// shelf-compile-profile: g32_opt_stack_ps2eeas_g32
// shelf-hoist-only: D_001DB244

typedef unsigned char u8;

extern u8 *vaPlayerStructArray_Metropolis[8];
extern float D_001DB244;
extern int g_family2CurrentTick_Metropolis[];
extern float vecDistanceSquared_Metropolis(float *, float *);
extern int ammoPickupCanBeCollectedByPlayer_Metropolis(u8 *, u8 *);
extern void ammoPickupQueuePickupEvent_Metropolis(u8 *, int);
extern int ammoPickupHasQueuedResetEvent_Metropolis(u8 *);
extern void ammoPickupQueueResetEvent_Metropolis(u8 *);

int ammoPickupMasterCallback_Metropolis(u8 *obj, int init)
{
    int *state = *(int **)(obj + 104);
    int i;

    if (init) {
        state[0] = -1;
        *(unsigned int *)(state + 1) = 0xffffffff;
    } else {
        switch (obj[32]) {
        case 0:
            return 0;
        case 1:
        case 2:
            for (i = 0; i < 8; i++) {
                u8 *player = vaPlayerStructArray_Metropolis[i];

                if (player &&
                    vecDistanceSquared_Metropolis((float *)(player + 160), (float *)(obj + 16)) < D_001DB244 &&
                    ammoPickupCanBeCollectedByPlayer_Metropolis(player, obj)) {
                    ammoPickupQueuePickupEvent_Metropolis(obj, *(int *)player);
                    break;
                }
            }
            break;
        case 3:
            if (state[5] > 0 && state[6] > 0 &&
                g_family2CurrentTick_Metropolis[0] - state[6] > state[5] &&
                !ammoPickupHasQueuedResetEvent_Metropolis(obj))
                ammoPickupQueueResetEvent_Metropolis(obj);
            break;
        }
    }
    return 0;
}
