/* shelf-compile-profile: shared */

struct StreamScratch {
    int unk0;
    int state;
    unsigned char pad[68];
    int target;
    int buffered;
};

int streamScratchHasEnoughBuffered_Metropolis(struct StreamScratch *scratch)
{
    switch (scratch->state)
    {
        case 2:
        case 4:
            return scratch->buffered >= scratch->target;
        case 3:
            return scratch->buffered >= 4096;
        default:
            return 1;
    }
}
