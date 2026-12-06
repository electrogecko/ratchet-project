/* shelf-compile-profile: g8_opt_stack */
typedef struct {
    int unk0;
    int unk4;
    struct {
        int unk8;
        void *unkC;
    } unk8[0x400];
} Map;
extern short D_001DE1C8[4];

void *uiRemoveWidgetIdMapEntry_Metropolis(Map *a0, int a1) {
    unsigned int h = a1 & 0x3FF;
    int i;
    for (i = 0; i < 0x400; i++) {
        unsigned int idx = (h + ((unsigned int)a1 % 0x3FF * i + i)) & 0x3FF;
        void *p = a0->unk8[idx].unkC;
        if (p == 0) {
            return 0;
        }
        if (p != (void *)((char *)D_001DE1C8 + 2) && a0->unk8[idx].unk8 == a1) {
            a0->unk8[idx].unkC = (void *)((char *)D_001DE1C8 + 2);
            a0->unk4--;
            return p;
        }
    }
    return 0;
}
