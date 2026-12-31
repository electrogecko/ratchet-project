// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
extern void *D_00249710[2];
extern int D_00249750;
extern int effectChildListIsFull_Metropolis(void);
extern int randomIntMod_Metropolis(int);
extern void attachedMobyDeleteChildWithBurst_Metropolis(void *);
extern void effectChildListRemove_Metropolis(void *);

void effectChildListAdd_Metropolis(void *moby)
{
    if (effectChildListIsFull_Metropolis() == 0)
    {
        int i;
        for (i = 0; i < 16; i++)
        {
            if (D_00249710[i] == 0)
            {
                D_00249710[i] = moby;
                return;
            }
        }
    }
    else
    {
        int idx = randomIntMod_Metropolis(16);
        attachedMobyDeleteChildWithBurst_Metropolis(D_00249710[idx]);
        effectChildListRemove_Metropolis(D_00249710[idx]);
        D_00249710[idx] = moby;
    }
    D_00249750++;
}
