// shelf-compile-profile: g32_opt_stack_ps2eeas_g32

typedef struct {
    signed char scorer, pad, victim, weapon, icon;
    char pad1[3];
    unsigned uid;
} Event;

typedef struct {
    unsigned short kills, deaths;
} Totals;

typedef struct {
    char pad[24];
    Totals totals[8];
    char pad1[64];
    Totals weapons[8][9];
    unsigned short uncredited[8];
    char pad2[72];
    int blocked;
} Match;

typedef struct {
    char pad[6676];
    unsigned char active;
} Player;

extern Match D_0034F2E0;
extern Player *D_002494A0[8];
extern int weaponAvailabilityMapWeaponIdToBitIndex_Metropolis(int);
extern void playerApplyWeaponRewardPacket_Metropolis(Player *, Event *);
extern void matchHudPushScoreEvent_Metropolis(int, int, int);
extern void matchStatePostScoreEventDelaySpin_Metropolis(void);

void matchStateApplyForwardedScoreEvent_Metropolis(Event *event)
{
    int weapon = weaponAvailabilityMapWeaponIdToBitIndex_Metropolis(event->weapon);

    if (D_0034F2E0.blocked)
        return;

    if (event->scorer >= 0) {
        Player *player;
        D_0034F2E0.totals[event->scorer].kills++;
        player = D_002494A0[event->scorer];
        if (player && player->active)
            playerApplyWeaponRewardPacket_Metropolis(player, event);
        if (weapon >= 0)
            D_0034F2E0.weapons[event->scorer][weapon].kills++;
    }

    if (event->victim >= 0) {
        D_0034F2E0.totals[event->victim].deaths++;
        if (weapon >= 0)
            D_0034F2E0.weapons[event->victim][weapon].deaths++;
        if (event->uid == 0xffffffffu)
            D_0034F2E0.uncredited[event->victim]++;
    }

    matchHudPushScoreEvent_Metropolis(event->scorer, event->victim, event->icon);
    matchStatePostScoreEventDelaySpin_Metropolis();
}
