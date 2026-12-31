// shelf-compile-profile: g8_opt_stack_strict_ps2eeas_g8

typedef struct { int *blocks[5]; char flags[8]; int id; void *arena; int pad; int *a, *b; } Obj;
extern void *guiArenaAllocBlock_Metropolis(void *);
extern int *cppPlacementNewReturnBlock_Metropolis(int, void *);

static inline void initBlock(char *obj, int offset)
{
    int *v = cppPlacementNewReturnBlock_Metropolis(16, guiArenaAllocBlock_Metropolis(((Obj *)obj)->arena));
    v[0] = 0;
    v[1] = 0;
    v[2] = 0;
    v[3] = 0;
    ((int **)obj)[offset/4] = v;
}

extern void guiBehaviorSetVisibleFloat_Metropolis(char *, int);

void guiAnimBehaviorCtor_Metropolis(char *obj, int id, void *arena)
{
    ((Obj *)obj)->arena = arena;
    if (arena) {
        initBlock(obj, 0);
        initBlock(obj, 8);
        initBlock(obj, 4);
        initBlock(obj, 12);
        initBlock(obj, 16);
    }
    *(int *)(obj + 28) = id;
    obj[23] = 0;
    obj[20] = 0;
    obj[22] = 0;
    obj[21] = 0;
    obj[24] = 0;
    guiBehaviorSetVisibleFloat_Metropolis(obj, 1);
}
