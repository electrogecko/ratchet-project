// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned char u8;
typedef struct {
    int pad[12], field30, reserved[16], lastTakeTick, pad2[2], weapon;
} Pickup;
typedef struct {
    u8 pad[32], state, reserved[19];
    unsigned short flags;
    u8 pad2[50];
    Pickup *data;
    u8 pad3[44];
    int collision;
} Moby;
extern int g_family2CurrentTick_Metropolis[];
extern void weaponPickupPlayHitFeedback_Metropolis(Moby *, int, int);
extern void soundStopHandlesForOwner_Metropolis(Moby *, int);
extern void mobySetStateAndRememberPrevious_Metropolis(Moby *, int, int);
extern int weaponPickupIsRandomWeaponPickupOClass_Metropolis(Moby *);
extern void guberEventReadBytes_Metropolis(u8 *, void *, int);
extern int weaponPickupHasFixedWeaponId_Metropolis(Moby *);
extern int weaponPickupIsOClass1b0b_Metropolis(Moby *);
extern void weaponPickupEnsureLinkedHeldVisual_Metropolis(Moby *);
extern void *vaFindPlayerByHandle_Metropolis(int);
extern int weaponPickupTryGrantOrConsumeForPlayer_Metropolis(Moby *, void *);
extern void weaponPickupDeleteLinkedHeldMoby_Metropolis(Moby *);
extern void weaponPickupDeleteOrDeactivateMoby_Metropolis(Moby *, int, int);
extern void soundPlayExtraGlobalDefinition_Metropolis(int, int, Moby *, int);
extern int weaponPickupIsOClass1af2_Metropolis(Moby *);

void weaponPickupHandleGuberEvent_Metropolis(Moby *moby, unsigned *event)
{
    Pickup *pickup = moby->data;
    u8 id;
    int handle;
    void *player;

    switch (*event & 15) {
    case 0: /* Initialize the pickup and its held visual. */
        if (moby->state == 1 || moby->state == 2) {
            pickup->field30 = 0;
            moby->flags &= ~0x1000;
            if (moby->state == 1) {
                weaponPickupPlayHitFeedback_Metropolis(moby, 0, 0);
            } else {
                moby->collision = 0;
                moby->flags |= 0x41;
                soundStopHandlesForOwner_Metropolis(moby, 1);
                mobySetStateAndRememberPrevious_Metropolis(moby, 4, -1);
            }
            if (weaponPickupIsRandomWeaponPickupOClass_Metropolis(moby)) {
                guberEventReadBytes_Metropolis((u8 *)event, &id, 1);
                pickup->weapon = id;
            }
            if (weaponPickupHasFixedWeaponId_Metropolis(moby) || weaponPickupIsOClass1b0b_Metropolis(moby) || weaponPickupIsRandomWeaponPickupOClass_Metropolis(moby))
                weaponPickupEnsureLinkedHeldVisual_Metropolis(moby);
        }
        break;
    case 1: /* Resolve the player and remove the visible pickup. */
        guberEventReadBytes_Metropolis((u8 *)event, &handle, 4);
        player = vaFindPlayerByHandle_Metropolis(handle);
        if (moby->state == 4 || moby->state == 5)
            weaponPickupTryGrantOrConsumeForPlayer_Metropolis(moby, player);
        moby->collision = 0;
        moby->flags |= 0x41;
        moby->flags &= ~0x1000;
        soundStopHandlesForOwner_Metropolis(moby, 1);
        weaponPickupDeleteLinkedHeldMoby_Metropolis(moby);
        pickup->lastTakeTick = *g_family2CurrentTick_Metropolis;
        mobySetStateAndRememberPrevious_Metropolis(moby, 6, -1);
        break;
    case 2: /* Cleanup. */
        weaponPickupDeleteOrDeactivateMoby_Metropolis(moby, -1, 0);
        soundPlayExtraGlobalDefinition_Metropolis(21, 0, moby, 0);
        if (weaponPickupIsOClass1af2_Metropolis(moby))
            weaponPickupEnsureLinkedHeldVisual_Metropolis(moby);
        break;
    }
}
