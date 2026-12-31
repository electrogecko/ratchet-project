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
extern int uiQueueHandleInGroup_Metropolis(void *, int);

int uiQueueHandleInActiveGroup_Metropolis(int id)
{
    int result = -1;
    void *group = uiGetEngineCurrentGroupHandle_Metropolis(current());
    if (group) {
        result = uiQueueHandleInGroup_Metropolis(group, id);

    }
    return result;
}
