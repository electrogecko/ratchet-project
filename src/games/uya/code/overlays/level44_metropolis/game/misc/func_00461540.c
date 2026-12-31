// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DC9F0 D_001DC9F4
struct RecHeader
{
    int count;
    char pad[0x18];
    struct
    {
        unsigned int off;
        int a, b, c;
    } items[1];
};

extern unsigned int D_0025BA00[];
extern struct RecHeader *D_001DC9F0;
extern struct RecHeader *D_001DC9F4;
extern int D_00248280;
extern int D_00248284;

void func_00461540(unsigned int *hdr)
{
    if (hdr[0] != 0)
    {
        D_0025BA00[0] = (unsigned int)hdr + hdr[0];
    }
    if (hdr[1] != 0)
    {
        int i;
        D_001DC9F0 = (struct RecHeader *)((char *)hdr + hdr[1]);
        for (i = 0; i < D_001DC9F0->count; i++)
        {
            D_001DC9F0->items[i].off = (unsigned int)D_001DC9F0 + D_001DC9F0->items[i].off;
        }
    }
    else
    {
        D_00248280 = 0;
    }
    if (hdr[2] != 0)
    {
        int i;
        D_001DC9F4 = (struct RecHeader *)((char *)hdr + hdr[2]);
        for (i = 0; i < D_001DC9F4->count; i++)
        {
            D_001DC9F4->items[i].off = (unsigned int)D_001DC9F4 + D_001DC9F4->items[i].off;
        }
    }
    else
    {
        D_00248284 = 0;
    }
}
