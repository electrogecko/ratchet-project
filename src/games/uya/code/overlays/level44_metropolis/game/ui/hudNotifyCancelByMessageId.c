/* shelf-compile-profile: opt_stack */

typedef struct {
    unsigned char pad0[0x64];
    int id;
    unsigned char pad1[0x28];
} HudNotifySlot;

extern HudNotifySlot D_003B6310[13];
extern void hudNotifyRequestSlot_Metropolis(int slot, int a1, int a2, int a3, int t0, int t1, int t2);

int hudNotifyCancelByMessageId_Metropolis(int msgId) {
    int i;

    for (i = 0; i < 13; i++) {
        if (D_003B6310[i].id == msgId) {
            break;
        }
    }
    if (i < 13) {
        hudNotifyRequestSlot_Metropolis(i, 0xffff, 0, 0, 0, 0, 0);
        return 1;
    }
    return 0;
}
