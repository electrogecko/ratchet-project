// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
// shelf-hoist-only: D_001DD160
struct Provider
{
    char pad[0x14];
};

extern int D_001DD160;
extern struct Provider D_002B2020[4];
extern void uiInitRadarImageProvider_Metropolis(struct Provider *);

struct Provider *uiGetRadarImageProvider_Metropolis(int idx)
{
    if (D_001DD160 == 0)
    {
        struct Provider *p = D_002B2020;
        int i = 3;
        do
        {
            uiInitRadarImageProvider_Metropolis(p);
            i--;
            p++;
        } while (i != -1);
        D_001DD160 = 1;
    }
    return &D_002B2020[idx];
}
