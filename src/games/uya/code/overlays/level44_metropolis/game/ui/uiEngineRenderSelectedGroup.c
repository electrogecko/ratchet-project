// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
// shelf-hoist-only: D_001D7E96

typedef struct { int reserved, ready, data[8]; } Engine;
extern Engine D_002493D0;
extern Engine *uiInitEngineState_Metropolis(void);

static inline Engine *current(void)
{
    if (D_002493D0.ready) return &D_002493D0;
    return uiInitEngineState_Metropolis();
}

extern volatile int D_00248398;
extern int D_0024805C;
extern unsigned char D_001D7E96;
extern void guiSetWideScaleFlag_Metropolis(int flag);
extern int uiSetEngineCurrentGroupIndex_Metropolis(Engine *, unsigned);
extern void uiEngineRenderCurrentGroup_Metropolis(void *);

void uiEngineRenderSelectedGroup_Metropolis(unsigned index)
{
    if (D_00248398 || D_0024805C) {
        D_00248398 = 0;
        return;
    }

    guiSetWideScaleFlag_Metropolis(1);
    if (D_001D7E96)
        return;

    /* Recheck engine readiness after group selection. */
    uiSetEngineCurrentGroupIndex_Metropolis(current(), index);
    uiEngineRenderCurrentGroup_Metropolis(current());
}
