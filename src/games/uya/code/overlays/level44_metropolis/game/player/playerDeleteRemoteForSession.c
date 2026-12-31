// shelf-compile-profile: g32_opt_stack_ps2eeas_g32

typedef struct {
    int id;
    char pad[428], name[16];
} Session;

typedef struct {
    char pad[6676];
    unsigned char active;
    char pad1[2831];
    void *moby;
    char pad2[48];
    Session *session;
} Player;

extern struct { char pad[2005]; unsigned char status[8]; } D_001A5E50;
extern Player *D_002494A0[8];
extern int func_197638(void);
extern void matchHudQueueTimedTextMessage_Metropolis(char *);
extern void playerDeleteWeaponMobySlots_Metropolis(Player *);
extern void mobyUnregisterTrackedSlotMoby_Metropolis(void *);
extern void vaMobyDeleteFunc_Metropolis(void *);
extern void playerClearVehicleChildPendingState_Metropolis(Player *, int);
extern void family2ObjectMigrateAbandonedOwners_Metropolis(void);
extern void guberMobyHandlePlayerLeft_Metropolis(int, int);

void playerDeleteRemoteForSession_Metropolis(Session *session)
{
    int i;

    for (i = 0; i < 8; ++i) {
        Player *player;

        if (!D_002494A0[i] || !D_002494A0[i]->session || D_002494A0[i]->session != session)
            continue;
        if (D_002494A0[i]->active && func_197638())
            continue;

        player = D_002494A0[i];
        if (D_001A5E50.status[i] != 2) {
            D_001A5E50.status[i] = 2;
            matchHudQueueTimedTextMessage_Metropolis(session->name);
        }

        playerDeleteWeaponMobySlots_Metropolis(player);
        mobyUnregisterTrackedSlotMoby_Metropolis(player->moby);
        vaMobyDeleteFunc_Metropolis(player->moby);
        player->moby = 0;
        player->session = 0;
        D_002494A0[i] = 0;
        playerClearVehicleChildPendingState_Metropolis(player, session->id);
        family2ObjectMigrateAbandonedOwners_Metropolis();
        guberMobyHandlePlayerLeft_Metropolis(i, session->id);
        break;
    }
}
