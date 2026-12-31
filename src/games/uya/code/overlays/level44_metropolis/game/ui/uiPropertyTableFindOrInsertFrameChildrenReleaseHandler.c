// shelf-compile-profile: g8_opt_stack_noczd_ps2eeas_g8
// shelf-hoist-only: D_001DE1DC

typedef struct { unsigned tag; void *handler; } Entry;
typedef struct { int reserved, count; Entry slots[8]; } Table;
extern char D_001DE1DC;

void *uiPropertyTableFindOrInsertFrameChildrenReleaseHandler_Metropolis(Table *t, unsigned tag)
{
    int i;
    for (i = 0; i < 8; ++i) {
        unsigned index = ((tag & 7) + ((tag % 7) + 1) * i) & 7;
        void *h = t->slots[index].handler;
        if (!h) return 0;
        if (t->slots[index].tag == tag && h != &D_001DE1DC) return h;
    }
    return 0;
}
