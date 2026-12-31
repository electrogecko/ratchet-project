// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D4CE8
struct S1A4560
{
    int f0;
    int f4;
    int f8;
    int fc;
    int f10;
    int f14;
    short f18;
    short f1a;
    int f1c;
    int f20;
    char pad[0x138];
    int f15c;
    int f160;
    int f164;
    int f168;
    int f16c;
};

extern struct S1A4560 D_1A4560;
extern int D_001D4CE8;
extern int D_00240578;

void func_004659B8(void)
{
    struct S1A4560 *s = &D_1A4560;
    if (s->f15c != 2)
    {
        return;
    }
    if (s->f164 >= 0)
    {
        return;
    }
    if (s->f16c != 0)
    {
        D_001D4CE8 = 0xE;
        return;
    }
    if (s->f8 != 2)
    {
        D_001D4CE8 = 4;
        return;
    }
    if (s->f18 == -2)
    {
        if (s->fc + s->f20 >= 0x258)
        {
            D_001D4CE8 = 0xE;
        }
        else
        {
            D_001D4CE8 = 0x15;
        }
    }
    else if (s->f18 >= -1)
    {
        D_00240578 = 0x12;
    }
}
