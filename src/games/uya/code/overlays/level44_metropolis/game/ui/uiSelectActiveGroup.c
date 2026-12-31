// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct {int pad, ready, rest[8];} Engine;
extern Engine D_002493D0;
extern Engine *uiInitEngineState_Metropolis(void);
extern int uiSetEngineCurrentGroupIndex_Metropolis(Engine *, int);

static inline Engine *current(void)
{
    if (D_002493D0.ready) return &D_002493D0;
    return uiInitEngineState_Metropolis();
}

int uiSelectActiveGroup_Metropolis(int id)
{
    Engine *e = current();
    return uiSetEngineCurrentGroupIndex_Metropolis(e, id);
}
