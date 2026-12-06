/* shelf-compile-profile: opt_stack */

struct Color4 {
    char b[16];
};

struct Inner {
    struct Color4 c;
    char pad[444 - 16];
    int f444;
    char pad2[452 - 448];
    char f452[8652 - 452];
    char f8652;
};

struct Group {
    struct Inner *inner;
};

extern struct Color4 D_00245D60;

extern void uiClearWidgetIdMap_Metropolis(void *);
extern void uiClearGroupMenuSlots_Metropolis(struct Group *);
extern void uiClearGroupLayerRefs_Metropolis(struct Group *);
extern void uiClearGroupProviderRefs_Metropolis(struct Group *);

static inline struct Color4 default_color(void) {
    return D_00245D60;
}

void uiResetGroupState_Metropolis(struct Group *g) {
    uiClearWidgetIdMap_Metropolis(g->inner->f452);
    uiClearWidgetIdMap_Metropolis(&g->inner->f8652);
    uiClearGroupMenuSlots_Metropolis(g);
    uiClearGroupLayerRefs_Metropolis(g);
    uiClearGroupProviderRefs_Metropolis(g);
    g->inner->c = default_color();
    g->inner->f444 = -1;
}
