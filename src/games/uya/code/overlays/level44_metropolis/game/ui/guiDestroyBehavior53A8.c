// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

extern void guiAnimBehaviorDtor_Metropolis(unsigned char *obj, int flags);
extern void *D_2453A8;

void func_004C5C40(unsigned char *obj, int flags)
{
    *(void **)(obj + 0x24) = &D_2453A8;
    guiAnimBehaviorDtor_Metropolis(obj, flags);
}
