// shelf-compile-profile: g8_opt_stack_noczd_ps2eeas_g8
// shelf-hoist-only: D_001DE1D3

typedef struct { unsigned tag; void *handler; } Entry;
typedef struct { int reserved, count; Entry slots[8]; } Table;
extern char D_001DE1D3;
extern void *uiPropertyTableFindOrInsertComputedRectGetHandler_Metropolis(Table *, unsigned);

int uiRegisterComputedRectGetPropertyHandler_Metropolis(Table *t, unsigned tag, void *handler)
{
    int i;
    if (t->count >= 8 || uiPropertyTableFindOrInsertComputedRectGetHandler_Metropolis(t, tag)) return 0;
    for (i = 0; i < 8; ++i) {
        unsigned index = ((tag & 7) + ((tag % 7) + 1) * i) & 7;
        void *h = t->slots[index].handler;
        if (!h || h == &D_001DE1D3) {
            t->slots[index].handler = handler;
            t->slots[index].tag = tag;
            ++t->count;
            return 1;
        }
    }
    return 0;
}
