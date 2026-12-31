// shelf-compile-profile: g32_opt_stack_eeas_loop6_g32

typedef unsigned char u8;
typedef struct {
    int pad[8];
    void *owner;
    int flags, pad2;
    float amount;
} Damage;
extern u8 *D_002494A0[8];
extern int g_family2CurrentTick_Metropolis[];
extern Damage *vaMobyGetDamageFunc_Metropolis(u8 *, int, int);
extern int weaponPickupHasQueuedInitEvent_Metropolis(u8 *);
extern void weaponPickupPlayHitFeedback_Metropolis(u8 *, int, Damage *);
extern void mobySetStateAndRememberPrevious_Metropolis(u8 *, int, int);
extern u8 *vaGetFilteredDamagerGuberObject_Metropolis(void *, int);
extern void weaponPickupQueueInitEvent_Metropolis(u8 *, u8 *);
extern float vecDistanceSquared_Metropolis(const void *, const void *);
extern int weaponPickupPlayerCanTake_Metropolis(u8 *, u8 *);
extern void weaponPickupQueuePlayerTakeEvent_Metropolis(u8 *, int);
extern int weaponPickupHasQueuedCleanupEvent_Metropolis(u8 *);
extern void weaponPickupQueueCleanupEvent_Metropolis(u8 *);

int weaponPickupDamageOrProximityCallback_Metropolis(u8 *moby)
{
    int *data = *(int **)(moby + 104);
    Damage *damage = vaMobyGetDamageFunc_Metropolis(moby, 0x0b030001, 0);
    int i;

    if (damage && damage->flags == 0x02000000)
        damage = 0;
    moby[168] = 255;
    switch (moby[32]) {
    case 1:
        if (damage && damage->amount > 0 && !weaponPickupHasQueuedInitEvent_Metropolis(moby)) {
            int queue = 1;
            u8 *owner;
            weaponPickupPlayHitFeedback_Metropolis(moby, 0, damage);
            mobySetStateAndRememberPrevious_Metropolis(moby, 2, -1);
            owner = 0;
            if (damage->owner) {
                owner = vaGetFilteredDamagerGuberObject_Metropolis(damage->owner, 0);
                if (owner && !owner[6676])
                    queue = 0;
            }
            if (queue)
                weaponPickupQueueInitEvent_Metropolis(moby, owner);
        }
        break;
    case 2:
        break;
    case 3:
        break;
    /* Queue at most one take event per callback. */
    case 4:
    case 5:
        for (i = 0; i < 8; ++i) {
            u8 *player = D_002494A0[i];
            if (player && vecDistanceSquared_Metropolis(player + 160, moby + 16) < 4.0f &&
                weaponPickupPlayerCanTake_Metropolis(player, moby)) {
                weaponPickupQueuePlayerTakeEvent_Metropolis(moby, *(int *)player);
                break;
            }
        }
        break;
    case 6:
        if (data[33] && data[28] > 0 && *g_family2CurrentTick_Metropolis - data[29] > data[28] &&
            !weaponPickupHasQueuedCleanupEvent_Metropolis(moby))
            weaponPickupQueueCleanupEvent_Metropolis(moby);
        break;
    }
    return 0;
}
