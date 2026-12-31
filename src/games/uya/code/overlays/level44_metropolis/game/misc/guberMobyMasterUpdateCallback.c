// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
struct GuberMaster
{
    char pad0[0x10];
    char *moby;
    void (*cb)(char *, int);
    int frame;
};
extern int g_family2CurrentTick_Metropolis[];
extern char *D_002485EC;
extern char *vaGuberGetObjectByMoby_Metropolis(char *);

void guberMobyMasterUpdateCallback_Metropolis(struct GuberMaster *master)
{
    char *moby = master->moby;
    void (*cb)(char *, int);
    if (moby == 0)
    {
        return;
    }
    cb = master->cb;
    if (cb == 0)
    {
        return;
    }
    if (g_family2CurrentTick_Metropolis[0] <= master->frame + 0x104)
    {
        return;
    }
    if (*(int *)(moby + 0x28) != 0 || moby == D_002485EC)
    {
        cb(moby, 0);
    }
    else
    {
        char *guber = vaGuberGetObjectByMoby_Metropolis(moby);
        if (guber != 0 && *(unsigned char *)(guber + 0x2C) != 0)
        {
            master->cb(master->moby, 0);
        }
    }
}
