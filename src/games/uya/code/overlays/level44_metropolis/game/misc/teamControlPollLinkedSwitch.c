// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DCD4C
struct TeamTable
{
    char pad0[0xA8];
    int teams[8];
};

extern char *D_001DCD4C;
extern struct TeamTable *g_34f4ec[];
extern int teamControlHasQueuedTeamEvent_Metropolis(char *);
extern void teamControlQueueTeamEvent_Metropolis(char *, int, int);

int teamControlPollLinkedSwitch_Metropolis(char *moby, int a1)
{
    char *pvar = *(char **)(moby + 0x68);
    if (a1 != 0)
    {
        return 0;
    }
    if (*(int *)(pvar + 0x20) != 0)
    {
        return 0;
    }
    if (*(int *)(pvar + 0x3C) >= 0)
    {
        char *swPvar = *(char **)(D_001DCD4C + (*(int *)(pvar + 0x3C) << 8) + 0x68);
        float val = *(float *)swPvar;
        if (val == 1.0f || val == 0.0f)
        {
            int newTeam = 0;
            if (val == 1.0f)
            {
                newTeam = 1;
            }
            if (g_34f4ec[0]->teams[*(int *)(pvar + 0x2C)] != newTeam)
            {
                if (teamControlHasQueuedTeamEvent_Metropolis(moby) == 0)
                {
                    teamControlQueueTeamEvent_Metropolis(moby, newTeam, *(int *)(swPvar + 0x5C));
                }
            }
        }
    }
    return 0;
}
