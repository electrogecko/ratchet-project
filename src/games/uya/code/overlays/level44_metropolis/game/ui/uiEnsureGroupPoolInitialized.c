// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
// shelf-hoist-only: D_001DDA80

typedef struct { // 0x41DC
    /* 0x0000 */ char data[0x41DC];
} Group;

extern Group D_2E1CA0[];
extern int D_001DDA80;
extern void uiInitWidgetIdMap_Metropolis(void *);
extern void uiReleaseAllGroupLayerRefs_Metropolis(void);
extern void func_118ED0(void (*)(void));

Group *uiEnsureGroupPoolInitialized_Metropolis(int index)
{
    if (!D_001DDA80) {
        Group *g = D_2E1CA0;
        int n = 4;
        do {
            int *p = (int *)(g->data + 0x50);
            int i = 34;
            do {
                *p++ = 0;
            } while (--i != -1);
            uiInitWidgetIdMap_Metropolis(g->data + 0x1c4);
            uiInitWidgetIdMap_Metropolis(g->data + 0x21cc);
            ++g;
        } while (--n != -1);
        D_001DDA80 = 1;
        func_118ED0(uiReleaseAllGroupLayerRefs_Metropolis);
    }
    return &D_2E1CA0[index];
}
