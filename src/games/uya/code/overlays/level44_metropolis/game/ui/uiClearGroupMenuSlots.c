/* shelf-compile-profile: opt_stack */

struct UiGroupMenuSlotsData {
    unsigned char pad0[220];
    void *f0dc[16];
    int f11c[16];
    int f15c[16];
    unsigned char f19c[16];
    unsigned char f1ac[16];
};

struct UiGroupMenuSlots {
    struct UiGroupMenuSlotsData *data;
};

extern void uiClearMenuHandleState_Metropolis(void *);

void uiClearGroupMenuSlots_Metropolis(struct UiGroupMenuSlots *g)
{
    int i;

    for (i = 0; i < 16; i++)
    {
        if (g->data->f0dc[i] != 0)
        {
            uiClearMenuHandleState_Metropolis(g->data->f0dc[i]);
        }
        g->data->f0dc[i] = 0;
        g->data->f11c[i] = 0;
        g->data->f15c[i] = 0;
        g->data->f1ac[i] = 0;
        g->data->f19c[i] = 0;
    }
}
