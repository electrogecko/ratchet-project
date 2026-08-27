typedef struct GuberMoby GuberMoby;

extern void guberMobyResetFields_Metropolis(GuberMoby *guberMoby);
extern void guberMobyUpdateMasterMigration_Metropolis(GuberMoby *guberMoby);

void guberMobyResetCallback_Metropolis(GuberMoby *guberMoby)
{
    guberMobyResetFields_Metropolis(guberMoby);
}

void guberMobyUpdateCallback_Metropolis(GuberMoby *guberMoby)
{
    guberMobyUpdateMasterMigration_Metropolis(guberMoby);
}
