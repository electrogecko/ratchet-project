// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D7E95

typedef struct { int reserved, ready, data[8]; } Engine;
extern Engine D_002493D0;
extern Engine *uiInitEngineState_Metropolis(void);

static inline Engine *current(void)
{
    if (D_002493D0.ready) return &D_002493D0;
    return uiInitEngineState_Metropolis();
}

extern unsigned char D_001D7E95;
extern int uiSelectActiveGroup_Metropolis(int);
extern void uiEngineUpdateCurrentGroup_Metropolis(Engine *);
extern void *uiGetWidgetIdScanIterator_Metropolis(int);
extern void uiWidgetIdScanAdvance_Metropolis(void *, int);

void uiEngineUpdateSelectedGroupAndScanWidgets_Metropolis(int group)
{
    if (!D_001D7E95) {
        uiSelectActiveGroup_Metropolis(group);
        uiEngineUpdateCurrentGroup_Metropolis(current());
        uiWidgetIdScanAdvance_Metropolis(uiGetWidgetIdScanIterator_Metropolis(0), 20);
    }
}
