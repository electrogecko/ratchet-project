/* shelf-compile-profile: opt_stack */

typedef struct {
    unsigned char pad0[0x22];
    short unk22;
    short unk24;
} CarouselState;

typedef struct {
    unsigned char pad0[0x1c];
    int unk1c;
    unsigned char pad1[0x8];
} CarouselPage;

typedef struct {
    CarouselPage pages[32];
    int count;
} PageTable;

extern CarouselState g_mode4State_Metropolis;
extern PageTable g_mode4PageTable_Metropolis;
extern int mode4PageCarouselResolveEntryOffset_Metropolis(int id, int *outPage, int *outSub);

int mode4PageCarouselAdvanceEntry_Metropolis(void) {
    int sp0;
    int sp4;

    if (g_mode4State_Metropolis.unk22 == -1) {
        g_mode4State_Metropolis.unk22 = 0;
        g_mode4State_Metropolis.unk24 = 0;
        return 1;
    }
    if (mode4PageCarouselResolveEntryOffset_Metropolis(g_mode4PageTable_Metropolis.pages[g_mode4State_Metropolis.unk22].unk1c, &sp0, &sp4) != 0) {
        if (g_mode4PageTable_Metropolis.pages[g_mode4State_Metropolis.unk22].unk1c != 0) {
            g_mode4State_Metropolis.unk22 = (unsigned short)sp0;
            g_mode4State_Metropolis.unk24 = (unsigned short)sp4;
            return 1;
        }
    }
    g_mode4State_Metropolis.unk24 = 0;
    g_mode4State_Metropolis.unk22++;
    return g_mode4State_Metropolis.unk22 < g_mode4PageTable_Metropolis.count;
}
