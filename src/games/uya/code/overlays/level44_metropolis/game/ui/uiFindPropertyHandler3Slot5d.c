// shelf-compile-profile: g8_opt_stack_noczd_ps2eeas_g8
// shelf-hoist-only: D_001DE1CD

typedef struct { unsigned tag; void *handler; } Entry;
typedef struct { int reserved, count; Entry slots[3]; } Table;
extern char D_001DE1CD;

void *uiFindPropertyHandler3Slot5d_Metropolis(Table *t, unsigned tag)
{
    int i;
    for (i = 0; i < 3; ++i) {
        unsigned index = ((tag % 3) + ((tag & 1) + 1) * i) % 3;
        void *h = t->slots[index].handler;
        if (!h) return 0;
        if (t->slots[index].tag == tag && h != &D_001DE1CD) return h;
    }
    return 0;
}
