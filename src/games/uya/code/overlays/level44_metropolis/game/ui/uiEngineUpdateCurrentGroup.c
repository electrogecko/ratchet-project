/* shelf-compile-profile: opt_stack */
extern void uiUpdateGroupMenusAndLayers_Metropolis(void *group);

void uiEngineUpdateCurrentGroup_Metropolis(void *engine) {
    unsigned char *state = *(unsigned char **)((unsigned char *)engine + 4);
    void **slot = (void **)(state + (*(int *)(state + 0x14)) * 4);
    void *group = *slot;
    if (group != 0) {
        uiUpdateGroupMenusAndLayers_Metropolis(group);
    }
}
