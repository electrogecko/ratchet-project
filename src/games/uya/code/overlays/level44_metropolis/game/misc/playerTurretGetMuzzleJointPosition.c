// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DB320
extern char *D_002417C0;
extern float D_001DB320;
extern void mobyGetJointWorldPosition_Metropolis(char *, int, float *);
extern char *effectOClass0ea7Create_Metropolis(char *, void *, float *, int, void *, int, void *, float);

void playerTurretGetMuzzleJointPosition_Metropolis(char *moby, void *a1, void *a2, short a3, void *a4, unsigned int a5)
{
    float pos[4];
    char *pvar = *(char **)(moby + 0x68);
    char *shot;
    if (a3 == 0xA)
    {
        *(int *)(pvar + 0x1D8) = 0;
    }
    else
    {
        *(int *)(pvar + 0x1D8) = 1;
    }
    mobyGetJointWorldPosition_Metropolis(moby, *(int *)(pvar + 0x1D8), pos);
    shot = effectOClass0ea7Create_Metropolis(
        moby, a1, pos, 0x10001, a2, 1,
        (*(int *)(D_002417C0 + 0x180) != 2) ? a4 : 0,
        D_001DB320
    );
    if (shot != 0 && a5 != 0xFFFFFFFFU)
    {
        *(unsigned int *)(shot + 0x90) = a5;
    }
    *(int *)(pvar + 0x1D8) ^= 1;
}
