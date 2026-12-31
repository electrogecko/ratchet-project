// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DC7EC

typedef struct { // 0x10
    /* 0x00 */ unsigned long tex;
    /* 0x08 */ unsigned long other;
} Entry;

typedef struct { // 0x14
    /* 0x00 */ char pad[12];
    /* 0x0c */ short count;
    /* 0x0e */ short unused;
    /* 0x10 */ Entry *table;
} Model;

extern int *D_00249150, *D_00248FB0;
extern Model *D_00248FA0;
extern int D_00240470, D_00240474, D_001DC7EC;

void gfxBeginDynamicModelPass_Metropolis(void)
{
    int i;
    Model *model = D_00248FA0;

    /* Save the packet address before reserving its header. */
    *(int *volatile *)&D_00248FB0 = D_00249150;
    D_00249150 += 4;
    D_00240470 = D_00240474;
    D_001DC7EC = 0;

    for (i = 0; i < model->count; i++)
        model->table[i].tex = 0;
}
