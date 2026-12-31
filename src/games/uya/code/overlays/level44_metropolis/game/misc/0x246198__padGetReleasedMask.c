// shelf-compile-profile: g8_opt_stack_noczd_ps2eeas_g8
struct Pad
{
    char pad0[0x1A0];
    unsigned int cur;
    unsigned int pressed;
    unsigned int released;
    char pad1AC[0x1A0];
    int idx;
    int count;
    unsigned int ring[7];
};

extern struct Pad g_padStates_Metropolis;

unsigned int padGetReleasedMask_Metropolis(struct Pad *pad)
{
    struct Pad *p;
    if (pad == 0)
    {
        p = &g_padStates_Metropolis;
    }
    else
    {
        p = pad;
    }
    if (p->count >= 2)
    {
        return ~p->ring[(p->idx + 6) % 7] & p->ring[(p->idx + 5) % 7];
    }
    if (p->count == 1)
    {
        return ~p->ring[(p->idx + 6) % 7] & p->cur;
    }
    return p->released;
}
