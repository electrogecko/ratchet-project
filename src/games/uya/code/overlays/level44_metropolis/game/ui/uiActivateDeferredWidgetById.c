// shelf-compile-profile: g8_opt_stack_deferredindex_ps2eeas_g8

typedef struct Widget Widget;
typedef struct Group Group;

typedef struct { // 0x0c
    /* 0x00 */ int pad[2];
    /* 0x08 */ void (*activate)(Widget *, int);
} WidgetMethods;

typedef struct { // 0x10
    /* 0x00 */ int pad[3];
    /* 0x0c */ void (*append)(Group *, Widget *);
} GroupMethods;

struct Widget { // 0x0c
    /* 0x00 */ int active;
    /* 0x04 */ int unused;
    /* 0x08 */ WidgetMethods *methods;
};

struct Group { // 0x04
    /* 0x00 */ GroupMethods *methods;
};

typedef struct { // 0x08
    /* 0x00 */ int id;
    /* 0x04 */ Widget *value;
} Entry;

typedef struct { // 0x2008
    /* 0x00 */ int pad[2];
    /* 0x08 */ Entry entries[1024];
} Map;

typedef struct { // 0x21cc
    /* 0x000 */ char pad[452];
    /* 0x1c4 */ Map deferred;
} Pool;

typedef struct { // 0x08
    /* 0x00 */ int unused;
    /* 0x04 */ int active;
} Engine;

extern Engine D_002493D0[];
extern char D_00249A5A;
extern Pool *uiEnsureGroupPoolInitialized_Metropolis(void);
extern void *uiRemoveWidgetIdMapEntry_Metropolis(Map *, int);
extern Engine *uiInitEngineState_Metropolis(void);
extern Group *uiGetEngineGroupHandle_Metropolis(Engine *, int);

/* Retail probes the slot before the bounds test. Callers supply a valid ID. */
static inline unsigned char empty(Map *map, int id)
{
    Widget *p = map->entries[id].value;
    int result = (p == (Widget *)&D_00249A5A);

    if (!p) {
        __asm__ ("" : : : "memory");
        result = 1;
    }
    __asm__ ("" : "+r"(result));
    return result;
}

static inline Widget *lookup(Map *map, int id)
{
    unsigned char skip = empty(map, id);
    __asm__ ("" : "+r"(map) : : "memory");
    if (!skip && id < 1024)
        return map->entries[id].value;
    return 0;
}

static inline int key(Map *map, int id)
{
    unsigned char skip = empty(map, id);
    __asm__ ("" : "+r"(map) : : "memory");
    if (skip || id >= 1024)
        return 0;
    return map->entries[id].id;
}

static inline Engine *engine(void)
{
    Engine *e = D_002493D0;
    register Engine *result __asm__("$2");

    if (e->active) {
        register Engine *active __asm__("$4") = e;
        __asm__ ("" : : "r"(active));
        result = active;
    } else {
        result = uiInitEngineState_Metropolis();
    }
    return result;
}

int uiActivateDeferredWidgetById_Metropolis(void *unused, int id)
{
    register Pool *pool __asm__("$5") = uiEnsureGroupPoolInitialized_Metropolis();
    Widget *widget = lookup(&pool->deferred, id);
    Group *group;

    if (widget && !widget->active) {
        __asm__ ("" : : "r"(id));
        uiRemoveWidgetIdMapEntry_Metropolis(&pool->deferred, key(&pool->deferred, id));
        widget->methods->activate(widget, 2);
        group = uiGetEngineGroupHandle_Metropolis(engine(), 1);
        group->methods->append(group, widget);
        return 1;
    }
    return 0;
}
