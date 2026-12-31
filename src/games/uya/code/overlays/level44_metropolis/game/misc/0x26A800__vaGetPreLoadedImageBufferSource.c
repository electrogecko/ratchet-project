// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
// shelf-hoist-only: D_001DD5B0
struct Source
{
    char pad[0xB4];
};

extern int D_001DD5B0;
extern struct Source D_002B2E30[4];
extern void uiInitPreloadedImageMenuSource_Metropolis(struct Source *);

struct Source *vaGetPreLoadedImageBufferSource_Metropolis(int idx)
{
    if (D_001DD5B0 == 0)
    {
        struct Source *p = D_002B2E30;
        int i = 3;
        do
        {
            uiInitPreloadedImageMenuSource_Metropolis(p);
            i--;
            p++;
        } while (i != -1);
        D_001DD5B0 = 1;
    }
    return &D_002B2E30[idx];
}
