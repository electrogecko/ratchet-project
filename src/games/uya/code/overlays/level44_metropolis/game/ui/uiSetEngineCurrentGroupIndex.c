/* shelf-compile-profile: g8_opt_stack */
typedef struct {
    void *groups[5];
    int currentIdx;
} UiGroupSet;

typedef struct {
    int pad00;
    UiGroupSet *groupSet;
} UiEngine;

int uiEngineIsLocked_Metropolis(UiEngine *engine);

int uiSetEngineCurrentGroupIndex_Metropolis(UiEngine *engine, unsigned int idx) {
    UiGroupSet *gs;
    if (uiEngineIsLocked_Metropolis(engine) != 0) {
        return 0;
    }
    gs = engine->groupSet;
    if (gs != 0 && idx < 8 && gs->groups[idx] != 0) {
        gs->currentIdx = idx;
        return 1;
    }
    return 0;
}
