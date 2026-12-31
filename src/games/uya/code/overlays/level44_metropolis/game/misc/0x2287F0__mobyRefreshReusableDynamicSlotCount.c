// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
struct Moby
{
    char pad0[0x20];
    unsigned char state;
    char pad21[0x7F];
    unsigned int expireTime;
    char padA4[0x5C];
};
extern struct Moby *D_2485E0;
extern struct Moby *D_002485E4;
extern unsigned int D_002412AC;
extern int D_00248500;

void mobyRefreshReusableDynamicSlotCount_Metropolis(void)
{
    struct Moby *m = D_2485E0;
    int seenFF = 0;
    D_00248500 = 0;
    while (m < D_002485E4)
    {
        if ((m->state >= 0xFE && m->expireTime <= D_002412AC) || seenFF != 0)
        {
            D_00248500++;
            if (m->state == 0xFF)
            {
                seenFF = 1;
            }
        }
        m++;
    }
}
