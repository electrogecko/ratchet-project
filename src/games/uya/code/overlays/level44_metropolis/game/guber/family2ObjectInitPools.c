// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
// shelf-hoist-only: D_001DDD5C

typedef struct Family2Node {
    char pad[128];
    struct Family2Node *prev, *next;
    char tail[8];
} Family2Node;

extern Family2Node D_3388D0[], D_33C110[];
/* Linker aliases one record before each pool. Only indexed for i > 0. */
extern Family2Node D_338840[], D_33C080[];
extern Family2Node *D_2495E0, *D_2495E8, *D_002495E4;
extern int D_001DDD5C;
extern void family2ObjectNoopMaintenance_Metropolis(void);

void family2ObjectInitPools_Metropolis(void)
{
    int i;

    for (i = 0; i < 100; i++) {
        if (i == 0) {
            D_3388D0[0].prev = 0;
            D_33C110[0].prev = 0;
        } else {
            D_3388D0[i].prev = &D_338840[i];
            D_33C110[i].prev = &D_33C080[i];
        }
        if (i == 99) {
            D_3388D0[99].next = 0;
            D_33C110[99].next = 0;
        } else {
            D_3388D0[i].next = &D_3388D0[i + 1];
            D_33C110[i].next = &D_33C110[i + 1];
        }
    }

    {
        register Family2Node *first __asm__("$2") = D_3388D0;

        /* Release the high address register before materializing the second head. */
        __asm__ ("" : : : "$13");
        D_2495E0 = first;
        D_2495E8 = D_33C110;
    }
    D_002495E4 = 0;
    D_001DDD5C = 0;
    family2ObjectNoopMaintenance_Metropolis();
}
