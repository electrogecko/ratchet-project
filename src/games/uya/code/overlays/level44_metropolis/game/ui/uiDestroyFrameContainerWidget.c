// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8

typedef struct {
    void *children[16];
    int pad;
    void *extra;
    int count;
} Frame;

typedef struct {
    char pad[8];
    void *vtable;
    char tail[32];
    Frame *frame;
} Widget;
typedef struct Pool { void (**methods)(struct Pool *, Frame *); } Pool;
typedef struct { int pad, state, tail; } Engine;

extern Engine D_002493D0;
extern char D_00245E28[1], D_00245D90[1];
extern void uiFrameContainerReleaseChildren_Metropolis(Widget *);
extern void uiReleaseRefCountedObject_Metropolis(void *);
extern Engine *uiInitEngineState_Metropolis(void);
extern Pool *uiGetEngineGroupHandle_Metropolis(Engine *, int);
extern void cppOperatorDeleteNoop_Metropolis(Widget *);

static inline void release(void **slot)
{
    if (*slot)
        uiReleaseRefCountedObject_Metropolis(*slot);
    *slot = 0;
}

void uiDestroyFrameContainerWidget_Metropolis(Widget *widget, int flags)
{
    Frame *frame;
    Pool *pool;
    Engine *engine;
    void **slot;

    widget->vtable = D_00245E28;
    uiFrameContainerReleaseChildren_Metropolis(widget);
    release(&widget->frame->extra);

    frame = widget->frame;
    release(&frame->extra);
    if (frame) {
        slot = frame->children + 16;
        while (frame->children != slot)
            release(--slot);
    }

    if (D_002493D0.state) {
        register Engine *ret __asm__("$2") = &D_002493D0;

        engine = ret;
    } else {
        engine = uiInitEngineState_Metropolis();
    }

    pool = uiGetEngineGroupHandle_Metropolis(engine, 1);
    if (pool) {
        pool->methods[3](pool, widget->frame);
        widget->frame = 0;
    }

    widget->vtable = D_00245D90;
    if (flags & 1)
        cppOperatorDeleteNoop_Metropolis(widget);
}
