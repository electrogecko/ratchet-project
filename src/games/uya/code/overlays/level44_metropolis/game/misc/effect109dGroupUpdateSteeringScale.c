// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DBEE0 D_001DBEDC D_001DBE68
typedef int qword __attribute__((mode(TI)));
extern float D_001DBEE0, D_001DBEDC, D_001DBE68;
extern float vaFastArcTan_Metropolis(float, float);
extern float angleAbsDelta_Metropolis(float, float);
extern void effect109dGroupUpdateAll109fOffset_Metropolis(char *);
extern void effect109dGroupMaybeAverage109dPosition_Metropolis(char *);

void effect109dGroupUpdateSteeringScale_Metropolis(char *moby)
{
    char *pvar = *(char **)(moby + 0x68);
    char *target = *(char **)(*(char **)(pvar + 0x8) + 0x2524);
    float ang = vaFastArcTan_Metropolis(*(float *)(target + 0x10) - *(float *)(pvar + 0x80),
                                        *(float *)(target + 0x14) - *(float *)(pvar + 0x84));
    float deg = (angleAbsDelta_Metropolis(ang, *(float *)(pvar + 0x74)) * 180.0f) / 3.1415927f;
    effect109dGroupUpdateAll109fOffset_Metropolis(moby);
    effect109dGroupMaybeAverage109dPosition_Metropolis(moby);
    if (deg > 1.0471976f)
    {
        D_001DBE68 = D_001DBEE0 * D_001DBEDC;
    }
    else
    {
        D_001DBE68 = D_001DBEE0;
    }
    *(qword *)(pvar + 0x80) = *(qword *)(*(char **)(*(char **)(pvar + 0x8) + 0x2524) + 0x10);
}
