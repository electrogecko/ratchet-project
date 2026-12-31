// shelf-compile-profile: g8_opt_stack_noczd_ps2eeas_g8
// shelf-hoist-only: D_001DE1D7

typedef struct { unsigned tag; void *handler; } Entry;
typedef struct { int reserved, count; Entry slots[3]; } Table;
extern char D_001DE1D7;
extern void *uiFindPropertyHandler3Slot67_Metropolis(Table *, unsigned);

int uiRegisterPropertyHandler3Slot67_Metropolis(Table *t, unsigned tag, void *handler)
{
    int i;
    if (t->count >= 3 || uiFindPropertyHandler3Slot67_Metropolis(t, tag)) return 0;
    for (i = 0; i < 3; ++i) {
        unsigned index = ((tag % 3) + ((tag & 1) + 1) * i) % 3;
        void *h = t->slots[index].handler;
        if (!h || h == &D_001DE1D7) {
            t->slots[index].handler = handler;
            t->slots[index].tag = tag;
            ++t->count;
            return 1;
        }
    }
    return 0;
}
