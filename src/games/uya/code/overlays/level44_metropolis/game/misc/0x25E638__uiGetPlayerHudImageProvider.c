// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
// shelf-hoist-only: D_001DD148
struct Provider
{
    char pad[0x20];
};

extern int D_001DD148;
extern struct Provider D_002B1FA0[4];
extern void uiInitStreamingHudImageProvider_Metropolis(struct Provider *);

struct Provider *uiGetPlayerHudImageProvider_Metropolis(int idx)
{
    if (D_001DD148 == 0)
    {
        struct Provider *p = D_002B1FA0;
        int i = 3;
        do
        {
            uiInitStreamingHudImageProvider_Metropolis(p);
            i--;
            p++;
        } while (i != -1);
        D_001DD148 = 1;
    }
    return &D_002B1FA0[idx];
}
