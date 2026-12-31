// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

typedef struct { int reserved, ready, data[8]; } Engine;
extern Engine D_002493D0;
extern Engine *uiInitEngineState_Metropolis(void);
static inline Engine *current(void)
{
    if (D_002493D0.ready)
        return &D_002493D0;
    return uiInitEngineState_Metropolis();
}

typedef struct Group Group;
typedef struct { int pad[2]; void *(*alloc)(Group *, int); } Ops;
struct Group { Ops *ops; };
typedef struct {
    int slots[16];
    int field40, field44, field48, reserved4C, field50, field54;
    float scaleX, scaleY;
} FrameData;

typedef struct {
    int unk0;
    int unk4;
    int (**vtable)();
} Widget;

extern void *uiInitBaseWidget_Metropolis(void *);
extern int D_00245E28[1];
extern Group *uiGetEngineGroupHandle_Metropolis(Engine *, int);
extern void *cppPlacementNewReturnBlock_Metropolis(int, void *);
extern void uiFrameContainerSetLocalFlag_Metropolis(char *, int, int);

Widget *uiInitFrameContainerWidget_Metropolis(void *memory)
{
    void **widget = memory;
    Group *g;

    uiInitBaseWidget_Metropolis(widget);
    widget[2] = D_00245E28;
    g = uiGetEngineGroupHandle_Metropolis(current(), 1);
    if (g) {
        FrameData *p = cppPlacementNewReturnBlock_Metropolis(96, g->ops->alloc(g, 96));
        int *slot = p->slots;
        int n = 15;

        do {
            *slot++ = 0;
        } while (--n != -1);

        p->field48 = 0;
        p->scaleX = 1.0f;
        widget[11] = p;
        p->field40 = 0;
        p->field54 = 0;
        /* Keep the two groups of field writes in retail order. */
        __asm__ ("" : "+m"(*p));
        p->field44 = 0;
        p->scaleY = 1.0f;
        p->field50 = 0;
        uiFrameContainerSetLocalFlag_Metropolis((char *)widget, 1, 0);
    }
    return memory;
}
