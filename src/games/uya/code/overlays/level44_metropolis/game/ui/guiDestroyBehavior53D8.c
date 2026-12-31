// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

extern void guiAnimBehaviorDtor_Metropolis(unsigned char *obj, int flags);
extern void guiArenaFreeBlock_Metropolis(void *arena, void *block);
extern void *D_2453D8;

void func_004C5FD0(unsigned char *obj, int flags)
{
    *(void **)(obj + 0x24) = &D_2453D8;
    if (*(void **)(obj + 0x20)) {
        if (!obj[0x2C])
            guiArenaFreeBlock_Metropolis(*(void **)(obj + 0x20), *(void **)(obj + 0x28));
    }
    guiAnimBehaviorDtor_Metropolis(obj, flags);
}
