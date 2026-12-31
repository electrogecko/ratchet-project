// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: g_modeOverlayPromptFlags_Metropolis g_modeOverlayQueuedReturnMode_Metropolis D_001D7964
struct SaveState
{
    int f00;
    int f04;
    int f08;
    int f0c;
    int f10;
    int f14;
    short f18;
    short f1a;
    int f1c;
    int f20;
    char pad24[0x138];
    int f15c;
    int f160;
    int f164;
    int f168;
    int f16c;
};

extern struct SaveState D_1A4560;
extern int g_modeOverlayPromptFlags_Metropolis;
extern int D_00240578;
extern int D_0024057C;
extern int g_modeOverlayQueuedReturnMode_Metropolis;
extern void (*D_001D7964)(void);

void modeOverlayResolveReturnState_Metropolis(void)
{
    if (D_1A4560.f15c != 2)
    {
        return;
    }
    if (D_1A4560.f164 >= 0)
    {
        return;
    }
    if (D_1A4560.f16c != 0)
    {
        D_00240578 = 0x18;
        g_modeOverlayPromptFlags_Metropolis |= 0x40;
    }
    else if (D_1A4560.f08 != 2)
    {
        D_00240578 = 4;
    }
    else
    {
        short s = D_1A4560.f18;
        if (s == -2)
        {
            if (D_1A4560.f0c + D_1A4560.f20 < 600)
            {
                D_00240578 = 0x15;
            }
            else
            {
                D_00240578 = 0x18;
                g_modeOverlayPromptFlags_Metropolis = D_0024057C | 0x40;
            }
        }
        else if (s >= -1)
        {
            if (s == -1)
            {
                if ((D_0024057C & 0x1000) != 0)
                {
                    D_1A4560.f18 = g_modeOverlayQueuedReturnMode_Metropolis;
                    g_modeOverlayQueuedReturnMode_Metropolis = -1;
                    D_0024057C &= ~0x1000;
                }
            }
            D_00240578 = 0x12;
        }
    }
    if (D_001D7964 != 0)
    {
        D_001D7964();
        D_001D7964 = 0;
    }
}
