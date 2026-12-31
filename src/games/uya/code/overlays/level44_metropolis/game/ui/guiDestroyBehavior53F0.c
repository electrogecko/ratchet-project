// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

extern void guiAnimBehaviorDtor_Metropolis(unsigned char *obj, int flags);
extern void guiArenaFreeBlock_Metropolis(void *arena, void *block);
extern void *D_2453F0;

void func_004C59F8(unsigned char *obj, int flags)
{
    *(void **)(obj + 0x24) = &D_2453F0;
    if (*(void **)(obj + 0x20)) {
        if (!obj[0x38])
            guiArenaFreeBlock_Metropolis(*(void **)(obj + 0x20), *(void **)(obj + 0x28));
        if (!obj[0x39])
            guiArenaFreeBlock_Metropolis(*(void **)(obj + 0x20), *(void **)(obj + 0x2C));
    }
    guiAnimBehaviorDtor_Metropolis(obj, flags);
}
