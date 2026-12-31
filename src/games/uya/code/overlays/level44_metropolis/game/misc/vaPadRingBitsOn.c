// shelf-compile-profile: g8_opt_stack_noczd_ps2eeas_g8
struct PadData
{
    char pad0[0x18E];
    short ringHead;
    int ringCount;
    char pad194[0x4C];
    unsigned int ring[30];
};
extern struct PadData g_padStates_Metropolis;

unsigned int vaPadRingBitsOn_Metropolis(unsigned int mask, int frames, int *outIdx, struct PadData *pad)
{
    int i;
    int limit;
    if (pad == 0)
    {
        pad = &g_padStates_Metropolis;
    }
    if (pad->ringCount < frames)
    {
        frames = pad->ringCount;
    }
    limit = frames + 1;
    for (i = 1; i < limit; i++)
    {
        int idx = (pad->ringHead - i + 30) % 30;
        if ((pad->ring[idx] & mask) != 0)
        {
            if (outIdx != 0)
            {
                *outIdx = i - 1;
            }
            return pad->ring[idx] & mask;
        }
    }
    return 0;
}
