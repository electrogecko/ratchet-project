/* shelf-compile-profile: g8_opt_stack_nosplit */
typedef unsigned char u8;

typedef struct {
    int count;
    int owner;
    int unk08;
    int unk0C;
    int items[8];
} TargetList;

extern u8 *D_2495C0[8];

void effect109dOwnerTargetListAdd_Metropolis(int item, int owner) {
    int i;

    for (i = 0; i < 8; i++) {
        if (D_2495C0[i] != 0) {
            TargetList *tl = *(TargetList **)(D_2495C0[i] + 0x68);
            if (tl->owner == owner) {
                if (tl->count < 8) {
                    tl->items[tl->count] = item;
                    tl->count++;
                }
                return;
            }
        }
    }
}
