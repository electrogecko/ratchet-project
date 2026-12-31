// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

typedef struct AnimCell {
    float x, y, z, w;
} AnimCell;

typedef struct ImageBehavior {
    unsigned int flags;
    float *scale;
    unsigned char pad[0x18];
    void *arena;
    unsigned int reserved;
    AnimCell *first;
    AnimCell *second;
    unsigned char pad30[8];
    unsigned char byte38, byte39, split;
} ImageBehavior;

extern void guiAnimBehaviorCtor_Metropolis(void *o, int word1c, void *arena);
extern void *guiArenaAllocBlock_Metropolis(void *arena);
extern void *cppPlacementNewReturnBlock_Metropolis(int size, void *block);

static inline void clearAnimCell(AnimCell *cell)
{
    cell->y = 0.0f;
    cell->z = 0.0f;
    cell->w = 0.0f;
    cell->x = 0.0f;
}

void guiAnimImageBehaviorInit_Metropolis(void *behaviour, int word1c, void *arena)
{
    ImageBehavior *b = (ImageBehavior *)behaviour;
    AnimCell *cell;
    void *nextArena;
    float *scale;

    guiAnimBehaviorCtor_Metropolis(behaviour, word1c, arena);

    if (b->arena != 0) {
        cell = (AnimCell *)cppPlacementNewReturnBlock_Metropolis(
                   16, guiArenaAllocBlock_Metropolis(b->arena));
        nextArena = b->arena;
        b->first = cell;
        clearAnimCell(cell);

        cell = (AnimCell *)cppPlacementNewReturnBlock_Metropolis(
                   16, guiArenaAllocBlock_Metropolis(nextArena));
        scale = b->scale;
        b->second = cell;
        clearAnimCell(cell);

        scale[0] = 1.0f;
        b->scale[1] = 1.0f;
        b->scale[2] = 1.0f;   /* w left alone */
    }
    b->byte38 = 0;
    b->byte39 = 0;
    b->split = 0;
}
