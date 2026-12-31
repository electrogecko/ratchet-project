// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
extern int vaGuberGetUID_Metropolis(void *);

void gravityBombLauncherPatchShotEventPayload_Metropolis(char *moby, char *ev)
{
    if (*(unsigned char *)(ev + 3) == 8)
    {
        char *pv = *(char **)(moby + 0x68);
        {
            float *dst = (float *)(ev + 0x18);
            float *src = (float *)(pv + 0x20);
            dst[0] = *(float *)(pv + 0x20);
            dst[1] = src[1];
            dst[2] = src[2];
        }
        if (*(void **)(pv + 0x44) != 0)
        {
            *(int *)(ev + 8) = vaGuberGetUID_Metropolis(*(void **)(pv + 0x44));
        }
        else
        {
            char *p40 = *(char **)(pv + 0x40);
            if (p40 != 0 && *(short *)(p40 + 0x2D8) != 0)
            {
                *(unsigned char *)(ev + 2) |= 0x80;
            }
            *(unsigned int *)(ev + 8) = 0xFFFFFFFFU;
        }
        {
            float *dst = (float *)(ev + 0xC);
            dst[0] = *(float *)(pv + 0x0);
            dst[1] = *(float *)(pv + 0x4);
            dst[2] = *(float *)(pv + 0x8);
        }
    }
}
