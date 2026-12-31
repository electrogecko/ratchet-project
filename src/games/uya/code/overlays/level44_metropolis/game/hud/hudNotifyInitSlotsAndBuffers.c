typedef struct Slot {
    int unused, flags, pad[4];
    void (*draw)(struct Slot *);
    int reserved, id, style, mode, kind, x, y, z;
    int pad2[10], ticket, active, delay, age, pad3[2], timer, pad4[4];
} Slot;

extern Slot D_003B6310[];
extern int D_00248360, D_00248364;
extern char D_242CA8[];
extern unsigned char *D_002483D8, *D_002483DC, *D_002483E0, *D_002483E4;
extern int *D_002483EC, *D_002483F8, *D_002483FC;
extern int D_002483F0, D_002483F4;
extern int hudNotifyRequestSlot_Metropolis(int, int, int, int, int, int, int);
extern void *hudScratchAllocAligned_Metropolis(int, int, char *, int);
extern void memClearBlock16_Metropolis(void *, int);
extern void memFill32_Metropolis(void *, int, int);
extern void hudNotifyResetPromptState_Metropolis(int);

void hudNotifyInitSlotsAndBuffers_Metropolis(void)
{
    int i;

    D_00248360 = 0;
    D_00248364 = 0;
    for (i = 0; i < 13; i++) {
        D_003B6310[i].ticket = -1;
        D_003B6310[i].id = 65536;
        hudNotifyRequestSlot_Metropolis(i, 65535, 0, 0, 0, 0, 1);
        D_003B6310[i].timer = 0;
        D_003B6310[i].delay = -6;
        D_003B6310[i].flags = 0;
        D_003B6310[i].style = 0;
    }

    if (!D_002483D8) {
        D_002483D8 = hudScratchAllocAligned_Metropolis(0, 0, D_242CA8, 382);
        D_002483E4 = hudScratchAllocAligned_Metropolis(0, 0, D_242CA8, 383);
        D_002483EC = hudScratchAllocAligned_Metropolis(0, 0, D_242CA8, 384);
    }

    D_002483DC = D_002483D8;
    D_002483E0 = D_002483D8;
    if (D_002483D8) {
        memClearBlock16_Metropolis(D_002483D8, 0);
        D_002483F0 = 0;
        D_002483F4 = 0;
        D_002483F8 = D_002483EC;
        D_002483FC = D_002483EC;
        memFill32_Metropolis(D_002483EC, 0, 0);
    }

    /* Retail assumes the first buffer is available here. */
    D_002483D8[32] = 255;
    hudNotifyResetPromptState_Metropolis(0);
}
