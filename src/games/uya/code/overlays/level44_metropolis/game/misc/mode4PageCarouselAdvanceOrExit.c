/* shelf-compile-profile: g8_opt_stack_ps2eeas_g8 */
struct Mode4State
{
    char pad0[0x22];
    short idx;
    char pad24[4];
    short state;
    short pad2a;
    int f2c;
    char pad30[0x340];
    int f370;
    int f374;
};

struct Mode4Entry
{
    char pad0[0x18];
    int mode;
    int f1c;
    int f20;
    int f24;
};

extern int mode4PageCarouselAdvanceEntry_Metropolis(void);
extern struct Mode4State g_mode4State_Metropolis;
extern struct Mode4Entry g_mode4PageTable_Metropolis[];

void mode4PageCarouselAdvanceOrExit_Metropolis(void)
{
    if (mode4PageCarouselAdvanceEntry_Metropolis())
    {
        int idx = g_mode4State_Metropolis.idx;
        switch (g_mode4PageTable_Metropolis[idx].mode)
        {
            case 0:
                g_mode4State_Metropolis.f2c = g_mode4PageTable_Metropolis[idx].f24;
                break;
            case 1:
            case 2:
                g_mode4State_Metropolis.f2c = g_mode4State_Metropolis.f374 + g_mode4State_Metropolis.f370 * (g_mode4PageTable_Metropolis[idx].f1c - 1);
                break;
        }
    }
    else
    {
        g_mode4State_Metropolis.state = 5;
    }
}
