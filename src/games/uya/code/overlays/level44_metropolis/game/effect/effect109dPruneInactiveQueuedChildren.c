/* shelf-compile-profile: g8_opt_stack */
typedef struct {
    char pad0[0x20];
    unsigned char unk20;
} Child;
typedef struct {
    char pad0[0x2FC];
    int unk2FC;
    char pad300[0x10];
    Child *unk310[16];
} Sub68;
typedef struct {
    char pad0[0x68];
    Sub68 *unk68;
} Moby;

void effect109dPruneInactiveQueuedChildren_Metropolis(Moby *a0) {
    Sub68 *a2 = a0->unk68;
    int i;
    for (i = 0; i < a2->unk2FC; i++) {
        unsigned char t = a2->unk310[i]->unk20;
        if (t == 0xFD || t == 0xFE || t == 0x25) {
            int j;
            for (j = i + 1; j < a2->unk2FC; j++) {
                a2->unk310[j - 1] = a2->unk310[j];
            }
            a2->unk2FC--;
        } else {
            continue;
        }
    }
}
