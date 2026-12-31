typedef struct {
    char pad[170];
    short oClass;
} Moby;
typedef struct Entry Entry;
typedef void (*Cleanup)(Entry *);
struct Entry {
    Cleanup release;
    int oClass;
    char pad[0xa428];
};

extern Entry D_003A1980[2];
extern int D_00242B88;

int mobyRegisterOClassEffectHandle_Metropolis(Moby *m, Cleanup cleanup, int *reused)
{
    int i, index;

    for (i = 0; i < 2; i++) {
        if (D_003A1980[D_00242B88].oClass == -1 || D_003A1980[D_00242B88].oClass == m->oClass) {
            index = D_00242B88;
            *reused = D_003A1980[index].oClass != -1;
            D_003A1980[index].oClass = m->oClass;
            D_003A1980[index].release = cleanup;
            D_00242B88 = (D_00242B88 + 1) % 2;
            return index;
        }
        D_00242B88 = (D_00242B88 + 1) % 2;
    }

    if (D_003A1980[D_00242B88].release)
        D_003A1980[D_00242B88].release(&D_003A1980[D_00242B88]);
    /* The cleanup callback may advance the cursor. */
    index = D_00242B88;
    *reused = 0;
    D_003A1980[index].oClass = m->oClass;
    D_003A1980[index].release = cleanup;
    D_00242B88 = (D_00242B88 + 1) % 2;
    return index;
}
