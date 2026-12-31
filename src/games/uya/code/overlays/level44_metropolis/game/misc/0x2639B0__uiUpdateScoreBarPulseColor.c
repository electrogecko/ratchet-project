// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D821C
extern int D_00248C00[2];
extern float D_00248C08[2];
extern long D_00248C10[1];
extern float D_001D821C;
extern long vaColorLerpFunc_Metropolis(int, int, float);

void uiUpdateScoreBarPulseColor_Metropolis(int idx, long color)
{
    if (D_00248C00[idx] != 0)
    {
        D_00248C08[idx] += D_001D821C;
        if (D_00248C08[idx] > 1.0f)
        {
            D_00248C08[idx] = 0.0f;
        }
        D_00248C10[idx] = vaColorLerpFunc_Metropolis(0x80FFFFFF, (int)color, D_00248C08[idx]);
        D_00248C00[idx]--;
    }
    else
    {
        D_00248C10[idx] = color;
    }
}
