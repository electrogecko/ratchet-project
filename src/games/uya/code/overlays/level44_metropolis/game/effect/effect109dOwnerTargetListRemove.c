// shelf-compile-profile: g8_opt_stack_nosplit_eeas_loop6_g8

typedef struct {
    int count;
    int owner;
    int unk08;
    int unk0C;
    void *items[8];
} TargetList;

extern unsigned char *D_2495C0[8];
extern void effect109dRefreshOwnerTargetLists_Metropolis(void);

void effect109dOwnerTargetListRemove_Metropolis(void *item, int owner)
{
    int i;

    for (i = 0; i < 8; i++) {
        if (D_2495C0[i]) {
            TargetList *list = *(TargetList **)(D_2495C0[i] + 0x68);

            if (list->owner == owner) {
                int j;

                for (j = 0; j < list->count; j++) {
                    if (list->items[j] == item) {
                        int k;

                        for (k = j + 1; k < list->count; k++)
                            list->items[k - 1] = list->items[k];
                        /* Keep the removed item live through compaction. */
                        __asm__ ("" : : "r"(item));
                        list->count--;
                        effect109dRefreshOwnerTargetLists_Metropolis();
                        return;
                    }
                }
            }
        }
    }
    effect109dRefreshOwnerTargetLists_Metropolis();
}
