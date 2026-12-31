// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct { int reserved, ready, data[8]; } Engine;
extern Engine D_002493D0;
extern Engine *uiInitEngineState_Metropolis(void);

static inline Engine *current(void)
{
    if (D_002493D0.ready) return &D_002493D0;
    return uiInitEngineState_Metropolis();
}

extern void *uiGetEngineCurrentGroupHandle_Metropolis(Engine *);
extern int vaSetLayer_Metropolis(void *, int, int value);

int vaSetLayerInActiveGroup_Metropolis(int id, int value)
{
    int result = 0;
    void *group = uiGetEngineCurrentGroupHandle_Metropolis(current());
    if (group) {
        result = vaSetLayer_Metropolis(group, id, value);

    }
    return result;
}
