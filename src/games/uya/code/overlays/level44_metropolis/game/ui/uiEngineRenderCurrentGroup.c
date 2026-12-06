/* shelf-compile-profile: opt_stack */
extern void uiEnginePushRenderState_Metropolis(void);
extern void uiRenderGroupMenusAndLayers_Metropolis(void *group);
extern void uiEnginePopRenderState_Metropolis(void);

void uiEngineRenderCurrentGroup_Metropolis(void *engine) {
    unsigned char *state;
    void **slot;
    void *group;
    uiEnginePushRenderState_Metropolis();
    state = *(unsigned char **)((unsigned char *)engine + 4);
    slot = (void **)(state + (*(int *)(state + 0x14)) * 4);
    group = *slot;
    if (group != 0) {
        uiRenderGroupMenusAndLayers_Metropolis(group);
    }
    uiEnginePopRenderState_Metropolis();
}
