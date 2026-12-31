// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
struct ObjTable
{
    char pad0[0x40];
    int defMoby[8];
    int trackedMoby[18];
    int trackedTeam[8];
};

struct RadarSys
{
    char pad0[0x20C];
    struct ObjTable *table;
};

struct PlayerHud
{
    char pad0[0xC60];
    int defSlot;
    int trackedSlot;
};

struct Player
{
    char pad0[0x2548];
    int team;
    char pad254c[0xC];
    struct PlayerHud *hud;
};

extern struct RadarSys D_0034F2E0;
extern char *D_002485DC;
extern int uiRadarSelectDefaultObjectiveSlotForPlayer_Metropolis(struct Player *);
extern void uiRadarProjectMobyPosition_Metropolis(char *, void *, void *);

void uiRadarResolveTrackedObjectivePosition_Metropolis(struct Player *player, void *a1, void *a2)
{
    char *moby;
    int slot = player->hud->trackedSlot;
    if (slot >= 0 && D_0034F2E0.table->trackedTeam[slot] == player->team)
    {
        moby = D_002485DC + (D_0034F2E0.table->trackedMoby[slot] << 8);
    }
    else
    {
        player->hud->trackedSlot = -1;
        player->hud->defSlot = uiRadarSelectDefaultObjectiveSlotForPlayer_Metropolis(player);
        moby = D_002485DC + (D_0034F2E0.table->defMoby[player->hud->defSlot] << 8);
    }
    uiRadarProjectMobyPosition_Metropolis(moby, a1, a2);
}
