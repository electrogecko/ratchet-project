// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
struct PClass
{
    char pad0[0x48];
    unsigned char *seqs[1];
};

extern void mobyAnimRefreshFramePointers_Metropolis(unsigned char *);

void mobyAnimSetSequenceImmediate_Metropolis(unsigned char *moby, int seq, int frame)
{
    struct PClass *pc = *(struct PClass **)(moby + 0x24);
    int count = pc->seqs[seq][0x10];
    moby[0x42] = seq;
    if (frame >= count)
    {
        frame = count - 1;
    }
    moby[0x40] = frame;
    moby[0x41] = frame + 1;
    if (moby[0x41] > pc->seqs[seq][0x10] - 1)
    {
        moby[0x41] = pc->seqs[seq][0x10] - 1;
    }
    moby[0x43] = seq;
    *(float *)(moby + 0x44) = 0.0f;
    if (moby[0x41] >= (*(struct PClass **)(moby + 0x24))->seqs[seq][0x10])
    {
        moby[0x41] = 0;
    }
    mobyAnimRefreshFramePointers_Metropolis(moby);
    *(float *)(moby + 0x4C) = **(float **)(moby + 0x58);
    moby[0x60] &= 0xFD;
    moby[0x6C] = (*(struct PClass **)(moby + 0x24))->seqs[seq][0x11];
}
