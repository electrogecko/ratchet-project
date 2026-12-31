// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct {
    int id, type, value;
    int pad[2];
    int owner, flags;
} Popup;

extern Popup D_003A18A0[];

int uiMsgStorePopupSlotRecord_Metropolis(int i, int id, int type, int value, int unused, int owner, int flags)
{
    Popup *p = &D_003A18A0[i];
    register int prevOwner __asm__("$8");
    register int prevFlags __asm__("$3");
    int result;

    if (p->id == id && (prevOwner = p->owner) == owner &&
        (prevFlags = p->flags) == flags && p->type == type) {
        /* Keep the refresh result available before either write. */
        result = 2;
        __asm__ ("" : : "r"(result) : "memory");
        p->type = type;
        p->value = value;
        return result;
    }

    if (!p->id) {
        p->value = value;
        p->id = id;
        p->type = type;
        return 1;
    }
    return 0;
}
