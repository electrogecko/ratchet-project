// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct { int reserved, ready, data[8]; } Engine;
extern Engine D_002493D0;
extern Engine *uiInitEngineState_Metropolis(void);

static inline Engine *current(void)
{
    if (D_002493D0.ready) return &D_002493D0;
    return uiInitEngineState_Metropolis();
}

typedef void (*Release)(void *, void *);

extern Release **uiGetEngineGroupHandle_Metropolis(Engine *, int);
extern int D_00245EE8[1], g_245d90[1];
extern void cppOperatorDeleteNoop_Metropolis(void *);

void uiDestroyTextAreaWidget_Metropolis(char *widget, int flags)
{
    Release **group;
    *(int **)(widget + 8) = D_00245EE8;
    group = uiGetEngineGroupHandle_Metropolis(current(), 1);
    if (group) {
        (*group)[3](group, *(void **)(widget + 44));
        *(void **)(widget + 44) = 0;
    }
    *(int **)(widget + 8) = g_245d90;
    if (flags & 1) cppOperatorDeleteNoop_Metropolis(widget);
}
