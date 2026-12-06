/* shelf-compile-profile: opt_stack */

typedef struct {
    int f0;
    int f1;
    int f2;
    int f3;
    int f4;
    int f5;
    int f6;
    int f7;
    int f8;
    int f9;
} CarouselPage;

extern CarouselPage g_mode4PageTable_Metropolis[];

void mode4PageCarouselRegisterPage_Metropolis(int a0, int a1, int a2, int a3, int t0, int t1, int t2, int t3, int sp0, int sp8, unsigned int sp10) {
    if (sp10 < 32) {
        g_mode4PageTable_Metropolis[sp10].f0 = a0;
        g_mode4PageTable_Metropolis[sp10].f1 = a1;
        g_mode4PageTable_Metropolis[sp10].f2 = a2;
        g_mode4PageTable_Metropolis[sp10].f3 = a3;
        g_mode4PageTable_Metropolis[sp10].f4 = t0;
        g_mode4PageTable_Metropolis[sp10].f5 = t1;
        g_mode4PageTable_Metropolis[sp10].f6 = t2;
        g_mode4PageTable_Metropolis[sp10].f7 = t3;
        g_mode4PageTable_Metropolis[sp10].f8 = sp0;
        g_mode4PageTable_Metropolis[sp10].f9 = sp8 * 45 + 240;
    }
}
