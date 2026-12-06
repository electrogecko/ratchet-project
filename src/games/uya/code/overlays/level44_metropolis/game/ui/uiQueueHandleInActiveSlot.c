/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef struct {
    u8 pad0[0x11c];
    int f11c[36];
    u8 f1ac[36];
} GroupData;
typedef struct {
    GroupData* f0;
} Group;
int uiGetGroupActiveMenuSlot_Metropolis(Group*);
int uiQueueHandleInActiveSlot_Metropolis(Group* a0, int a1) {
    int idx = uiGetGroupActiveMenuSlot_Metropolis(a0);
    if (idx < 0) {
        return 0;
    }
    if (a0->f0->f11c[idx] == 0 && a0->f0->f1ac[idx] == 0) {
        a0->f0->f11c[idx] = a1;
        return 1;
    }
    return 0;
}
