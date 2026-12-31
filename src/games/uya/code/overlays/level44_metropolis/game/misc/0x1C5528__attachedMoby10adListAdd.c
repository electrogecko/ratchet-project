// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
extern void *D_00249860[2];
extern int D_002498A0;
extern int attachedMoby10adListIsFull_Metropolis(void);
extern int randomIntMod_Metropolis(int);
extern void attachedMobyResolveAndDeleteOClass10ad_Metropolis(void *, int, int);
extern void attachedMoby10adListRemove_Metropolis(void *);

void attachedMoby10adListAdd_Metropolis(void *moby)
{
    if (attachedMoby10adListIsFull_Metropolis() == 0)
    {
        int i;
        for (i = 0; i < 16; i++)
        {
            if (D_00249860[i] == 0)
            {
                D_00249860[i] = moby;
                return;
            }
        }
    }
    else
    {
        int idx = randomIntMod_Metropolis(16);
        attachedMobyResolveAndDeleteOClass10ad_Metropolis(D_00249860[idx], 0, 0);
        attachedMoby10adListRemove_Metropolis(D_00249860[idx]);
        D_00249860[idx] = moby;
    }
    D_002498A0++;
}
