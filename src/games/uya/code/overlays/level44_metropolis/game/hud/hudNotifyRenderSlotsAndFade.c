typedef struct Slot {
    int unused, flags, pad[4];
    void (*draw)(struct Slot *);
    int reserved, id, style, mode, kind, x, y, z;
    int pad2[10], ticket, active, delay, age, pad3[2], timer, pad4[4];
} Slot;

extern Slot D_003B6310[];
extern int D_00248398, D_0024805C, D_0024836C;
extern int D_002482B8, D_002482BC, D_002482C0, D_002412A8;

void hudNotifyRenderSlotsAndFade_Metropolis(void)
{
    Slot *slot;
    int i;

    if (D_00248398 || D_0024805C) {
        D_00248398 = 0;
        __asm__ volatile ("" : : : "memory");
    } else {
        D_0024836C = 0xfffff0;
        slot = D_003B6310;
        for (i = 12; i >= 0; i--, slot++) {
            if (slot->draw)
                slot->draw(slot);
        }

        if ((D_002482B8 || D_002482BC) && !D_002412A8) {
            if (D_002482B8) {
                D_002482BC += 16;
                if (D_002482BC > 128)
                    D_002482BC = 128;
            } else {
                D_002482BC -= 16;
                if (D_002482BC < 0)
                    D_002482BC = 0;
            }

            if (D_002482B8)
                D_002482B8--;
            if (D_002482B8 == 1000)
                D_002482B8 = 0;
        } else
            D_002482C0 = 100;
    }
}
