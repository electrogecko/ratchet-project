// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DCA20
extern float D_001DCA20;
extern int vaGetLocalPlayerIndexForPlayer_Metropolis(char *);
extern void vehicleChildDetachPilot_Metropolis(char *, char *, int);
extern void vehicleChildDetachPassenger_Metropolis(char *, char *, int);
extern void playerRequestDeathDefault_Metropolis(char *);

void vehicleChildCheckDeathBarrier_Metropolis(char *veh, float offset)
{
    char *moby = *(char **)(veh + 0x2D0);
    float z = *(float *)(moby + 0x18);
    if (z + offset < *(float *)(veh + 0x298) || z < D_001DCA20)
    {
        if (vaGetLocalPlayerIndexForPlayer_Metropolis(*(char **)(veh + 0x2D8)) >= 0)
        {
            char *p = *(char **)(veh + 0x2D8);
            p[0x1A0A] = 2;
            vehicleChildDetachPilot_Metropolis(veh, *(char **)(veh + 0x2D8), 0);
            playerRequestDeathDefault_Metropolis(p);
            p[0x1A0A] = 1;
        }
        if (vaGetLocalPlayerIndexForPlayer_Metropolis(*(char **)(veh + 0x2DC)) >= 0)
        {
            char *p = *(char **)(veh + 0x2DC);
            p[0x1A0A] = 2;
            vehicleChildDetachPassenger_Metropolis(veh, *(char **)(veh + 0x2DC), 1);
            playerRequestDeathDefault_Metropolis(p);
            p[0x1A0A] = 1;
        }
        *(int *)(*(char **)(veh + 0x2D0) + 0x98) = 0;
        *(unsigned short *)(*(char **)(veh + 0x2D0) + 0x34) |= 0x41;
        (*(char **)(veh + 0x2D0))[0xBC] = 7;
        *(int *)(veh + 0x2F0) = 30;
    }
}
