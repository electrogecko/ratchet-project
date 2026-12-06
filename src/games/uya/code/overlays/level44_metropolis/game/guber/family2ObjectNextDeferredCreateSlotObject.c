/* shelf-compile-profile: opt_stack */
typedef struct {
    int unk0;
    int unk4;
    int unk8[10];
} Slot;
extern Slot g_family2DeferredCreateSlots_Metropolis[];
void *family2ObjectFindByUid_Metropolis(int);

void *family2ObjectNextDeferredCreateSlotObject_Metropolis(int slot, int *idx) {
    while (*idx < g_family2DeferredCreateSlots_Metropolis[slot].unk4) {
        void *obj = family2ObjectFindByUid_Metropolis(g_family2DeferredCreateSlots_Metropolis[slot].unk8[*idx]);
        if (obj != 0) {
            return obj;
        }
        (*idx)++;
    }
    return 0;
}
