// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

extern void guiAnimBehaviorCtor_Metropolis(char *obj, int id, void *arena);
extern void *guiArenaAllocBlock_Metropolis(void *arena);
extern int *cppPlacementNewReturnBlock_Metropolis(int size, void *block);

void func_004C5F20(char *obj, int id, void *arena)
{
    guiAnimBehaviorCtor_Metropolis(obj, id, arena);
    if (arena) {
        int *v = cppPlacementNewReturnBlock_Metropolis(16,
            guiArenaAllocBlock_Metropolis(*(void **)(obj + 0x20)));
        *(int **)(obj + 0x28) = v;
        v[1] = 0;
        v[2] = 0;
        v[3] = 0;
        v[0] = 0;
    }
    (*(int **)(obj + 0x28))[0] = 0;
    (*(int **)(obj + 0x28))[1] = 0;
    (*(float **)obj)[0] = 100.0f;
    (*(float **)obj)[1] = 100.0f;
    (*(float **)(obj + 4))[0] = 64.0f;
    (*(float **)(obj + 4))[1] = 64.0f;
    obj[0x2C] = 0;
}
