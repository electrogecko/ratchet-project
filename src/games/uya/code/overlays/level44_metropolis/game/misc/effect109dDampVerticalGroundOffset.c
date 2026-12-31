// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DB750 D_001DB754
typedef int qword __attribute__((mode(TI)));
extern float D_001DB750, D_001DB754;
extern void dampFloatTowardTargetWithSnap_Metropolis(float *, float *, float, float, float, float);
extern int effect109dProbeAdjustedGroundPoint_Metropolis(char *, qword *);

void effect109dDampVerticalGroundOffset_Metropolis(char *moby)
{
    char *pvar = *(char **)(moby + 0x68);
    float oldZ = *(float *)(moby + 0x18);
    qword pos;
    float step = D_001DB750 * (1.0f / 3600.0f);
    dampFloatTowardTargetWithSnap_Metropolis(
        (float *)(moby + 0x18),
        (float *)(pvar + 0x268),
        *(float *)(pvar + 0x2E8),
        step,
        step,
        D_001DB754 * (1.0f / 60.0f)
    );
    pos = *(qword *)(moby + 0x10);
    if (effect109dProbeAdjustedGroundPoint_Metropolis(moby, &pos) == 0)
    {
        *(float *)(moby + 0x18) = oldZ;
    }
}
