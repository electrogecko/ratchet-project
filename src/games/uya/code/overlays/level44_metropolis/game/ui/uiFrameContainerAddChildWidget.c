// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
// shelf-hoist-only: D_001DA560

typedef struct Widget Widget;
typedef struct {
    Widget *children[16];
    int pad;
    Widget *extra;
    int count;
} Container;

struct Widget {
    char pad[8];
    int (**methods)(Widget *, int);
    char tail[32];
    Container *container;
};
typedef struct { int pad, state, tail; } Engine;

extern Engine D_002493D0;
extern int D_001DA560;
extern Engine *uiInitEngineState_Metropolis(void);
extern void *uiGetEngineCurrentGroupHandle_Metropolis(Engine *);
extern Widget *uiFindWidgetByIdInGroup_Metropolis(void *, int);
extern void uiReleaseRefCountedObject_Metropolis(Widget *);
extern void uiRetainRefCountedObject_Metropolis(Widget *);

static inline Engine *getEngine(void)
{
    if (D_002493D0.state)
        return &D_002493D0;
    return uiInitEngineState_Metropolis();
}

int uiFrameContainerAddChildWidget_Metropolis(Widget *owner, int id)
{
    Widget *child = uiFindWidgetByIdInGroup_Metropolis(
        uiGetEngineCurrentGroupHandle_Metropolis(getEngine()), id);
    register int i __asm__("$7");
    register int found __asm__("$6");
    Container *c;
    register Container *dst __asm__("$9");
    Widget **slot;
    register int more __asm__("$4");

    if (!child || !child->methods[4](child, D_001DA560))
        child = 0;
    if (!child)
        return 0;

    c = owner->container;
    dst = c;
    found = 0;
    i = 0;
    if (c->count > 0) {
        do {
            int offset = i * 4;

            if (*(Widget **)(offset + (unsigned)c) == child)
                found++;
            i++;
            more = i < ((volatile Container *)c)->count;
        } while (more);
    }

    if (found)
        return 0;

    if (dst->count < 16) {
        slot = (Widget **)(dst->count * 4 + (unsigned)dst);
        if (*slot)
            uiReleaseRefCountedObject_Metropolis(*slot);
        *slot = child;
        if (child)
            uiRetainRefCountedObject_Metropolis(child);
        owner->container->count++;
        return 1;
    }
    return 0;
}
