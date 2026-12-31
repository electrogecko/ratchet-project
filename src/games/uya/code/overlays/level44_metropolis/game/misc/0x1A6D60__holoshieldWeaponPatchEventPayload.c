// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
extern float vecLength_Metropolis(float *);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);

void holoshieldWeaponPatchEventPayload_Metropolis(char *moby, char *ev)
{
    char *pv = *(char **)(moby + 0x68);
    char *player = *(char **)(pv + 0x50);
    if (player != 0 && *(unsigned char *)(player + 0x1A14) != 0)
    {
        int a = *(unsigned char *)(player + 0x44EE);
        int b = *(unsigned char *)(player + 0x44ED);
        if (a == 3)
        {
            b += 2;
        }
        else
        {
            b += 1;
        }
        b %= 256;
        a = (a + 1) % 4;
        *(int *)(ev + 8) = (b << 8) | a;
        if (*(unsigned char *)(ev + 3) == 8)
        {
            float *v = (float *)(pv + 0x20);
            if (vecLength_Metropolis(v) > (1.0f / 3.0f))
            {
                vecNormalizeToLength_Metropolis(v, v, 1.0f / 3.0f);
            }
            {
                float *dst = (float *)(ev + 0x18);
                dst[0] = *(float *)(pv + 0x20);
                dst[1] = v[1];
                dst[2] = v[2];
            }
        }
    }
}
