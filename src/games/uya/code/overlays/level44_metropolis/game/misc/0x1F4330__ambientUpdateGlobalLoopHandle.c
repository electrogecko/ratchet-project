// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
typedef int qword __attribute__((mode(TI)));
extern qword D_00249FC0;
extern char D_001FE280[];
extern char D_001FE1A0[];
extern int D_0024A490[];
extern int soundPlayAttachedToMoby_Metropolis(int, int, void *, int);
extern void soundStopHandle_Metropolis(int);

void ambientUpdateGlobalLoopHandle_Metropolis(char *moby)
{
    int *pv = *(int **)(moby + 8);
    int h;
    int playing;
    if (pv[1] != -1)
    {
        *(qword *)(D_001FE280 + (pv[1] << 7)) = D_00249FC0;
    }
    h = pv[1];
    {
        char *slot = D_001FE1A0 + (h << 7);
        playing = (*(char **)(slot + 0x100) == moby) && (*(unsigned char *)(slot + 0xD0) != 0);
    }
    if (D_0024A490[0] != 0)
    {
        if (!playing)
        {
            pv[1] = soundPlayAttachedToMoby_Metropolis(pv[0], 0x15, moby, 0x400);
        }
    }
    else
    {
        if (playing)
        {
            soundStopHandle_Metropolis(h);
            pv[1] = -1;
        }
    }
}
