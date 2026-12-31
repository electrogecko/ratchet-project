/* shelf-compile-profile: g8_opt_stack_ps2eeas_g8 */
extern char *mobyGetLinkedStateObjectValue_Metropolis(char *);
extern float effectMotionDistanceToAnchor_Metropolis(char *);
extern int D_001D72AC;

int mobyAttitudeShouldEmitLimitEffect_Metropolis(char *moby, char *a1)
{
    char *obj;
    int ret;
    if (*(float *)(moby + 0x18) <= *(float *)(a1 + 0x90))
    {
        return 0;
    }
    obj = mobyGetLinkedStateObjectValue_Metropolis(moby);
    if (obj == 0)
    {
        return 0;
    }
    ret = 0;
    if (D_001D72AC != 0)
    {
        if (effectMotionDistanceToAnchor_Metropolis(moby + 0x10) < *(float *)(obj + 0x40) - 0.5f)
        {
            ret = 1;
        }
    }
    else
    {
        if (*(float *)(moby + 0x18) < *(float *)(obj + 0x40) - 0.5f)
        {
            ret = 1;
        }
    }
    return ret;
}
