// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
struct Moby
{
    char pad0[0x68];
    int *pvar;
    char pad6c[0x94];
};
struct GameState
{
    char pad0[0x88];
    int nodeTeams[8];
    int turretTeams[8];
};

extern struct Moby *D_002485DC;
extern struct GameState *g_34f4ec[16];
extern int mobyIsOClass0cbe_Metropolis(struct Moby *);
extern int mobyIsOClass1a47_Metropolis(struct Moby *);

int nodeOrTurretGetLinkedTeamValue_Metropolis(char *obj)
{
    int idx = *(int *)(obj + 0x24C);
    int ret = -1;
    if (idx >= 0)
    {
        if (mobyIsOClass0cbe_Metropolis(&D_002485DC[idx]) != 0)
        {
            ret = g_34f4ec[0]->nodeTeams[D_002485DC[*(int *)(obj + 0x24C)].pvar[7]];
        }
        else if (mobyIsOClass1a47_Metropolis(&D_002485DC[*(int *)(obj + 0x24C)]) != 0)
        {
            ret = g_34f4ec[0]->turretTeams[D_002485DC[*(int *)(obj + 0x24C)].pvar[11]];
        }
    }
    return ret;
}
