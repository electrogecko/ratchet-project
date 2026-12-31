// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D5A10
typedef int qword __attribute__((mode(TI)));
extern int *D_001D5A10;
extern int playerProbeNearestActiveCollisionVolume_Metropolis(qword *, int, float);
extern char *vaGetMissionDef_Metropolis(int);
extern float vecDistanceSquared_Metropolis(char *, float *);

int fluxRifleCandidateNearLocalPlayer_Metropolis(char *moby, float *pos)
{
    qword tmp;
    int i;
    if (*(unsigned char *)(moby + 0x31) == 0)
    {
        return 0;
    }
    tmp = *(qword *)pos;
    pos[3] = 0.5f;
    if (playerProbeNearestActiveCollisionVolume_Metropolis(&tmp, 0, 36.0f) == 0)
    {
        return 0;
    }
    for (i = 0; i < *D_001D5A10; i++)
    {
        if (vecDistanceSquared_Metropolis(vaGetMissionDef_Metropolis(i) + 0xA0, pos) < 36.0f)
        {
            return 1;
        }
    }
    return 0;
}
