/* shelf-compile-profile: shared */

struct Mode4State_Metropolis {
    char pad0[34];
    short f22;
    short f24;
};

struct Mode4PageItem_Metropolis {
    int f00;
    int f04;
    int f08;
    char pad[40 - 12];
};

struct Mode4PageTable_Metropolis {
    struct Mode4PageItem_Metropolis items[32];
    int count;
};

extern struct Mode4State_Metropolis g_mode4State_Metropolis;
extern struct Mode4PageTable_Metropolis g_mode4PageTable_Metropolis;

int mode4PageCarouselResolveEntryOffset_Metropolis(int delta, int *outPage, int *outOff) {
    *outPage = g_mode4State_Metropolis.f22;
    *outOff = g_mode4State_Metropolis.f24 + delta;
    if (*outPage >= 0 && *outPage < g_mode4PageTable_Metropolis.count) {
        return g_mode4PageTable_Metropolis.items[*outPage].f08 >=
               (g_mode4PageTable_Metropolis.items[*outPage].f04 + *outOff);
    }
    return 0;
}
