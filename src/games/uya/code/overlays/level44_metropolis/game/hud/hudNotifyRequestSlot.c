typedef struct Slot {
    int unused, flags, pad[4];
    void (*draw)(struct Slot *);
    int reserved, id, style, mode, kind, x, y, z;
    int pad2[10], ticket, active, delay, age, pad3[2], timer, pad4[4];
} Slot;

extern Slot D_003B6310[];
extern int D_002412A8, D_00248360;
extern void hudNotifyActivateSlot_Metropolis(Slot *);

int hudNotifyRequestSlot_Metropolis(int request, int id, int x, int y, int z, int kind, int mode)
{
    int index = request & 15;
    Slot *slot = &D_003B6310[index];
    int style = request & 0xfff0;

    if (D_002412A8 == 5 && index != 2 && index != 0)
        return 0;

    if (slot->kind != kind || slot->mode != mode || slot->id != id ||
        slot->style != style || slot->x != x || slot->y != y || slot->z != z) {
        slot->kind = kind;
        slot->mode = mode;
        slot->id = id;
        slot->x = x;
        slot->y = y;
        slot->z = z;
        slot->ticket = D_00248360++;
        slot->active = 1;
        slot->style = style;
        slot->timer = 0;
        slot->age = 0;
        if (style & slot->flags & 32)
            hudNotifyActivateSlot_Metropolis(slot);
    }
    return slot->ticket;
}
