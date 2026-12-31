// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
extern int *D_002412A0;
extern char *vaGetMissionDef_Metropolis(int);
extern int func_004531A0(void *, char *, float, float *);

int playerProbeNearestActiveCollisionVolume_Metropolis(void *pt, float *outDistSq, float radius)
{
    int i;
    int best = -1;
    float bestDist = 1024.0f;
    for (i = 0; i < *D_002412A0; i++)
    {
        char *m = vaGetMissionDef_Metropolis(i);
        if (m != 0)
        {
            char *sub = *(char **)(m + 0x2530);
            if (sub != 0)
            {
                float d;
                int r = func_004531A0(pt, sub + 0x3B0, radius, &d);
                if (r != -1)
                {
                    if (r > best) best = r;
                    if (d < bestDist) bestDist = d;
                }
            }
        }
    }
    if (outDistSq != 0)
    {
        *outDistSq = bestDist * bestDist;
    }
    return best;
}
