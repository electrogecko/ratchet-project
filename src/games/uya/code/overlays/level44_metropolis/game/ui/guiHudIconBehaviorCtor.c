/* shelf-compile-profile: opt_stack */
extern unsigned char D_2453D8[];
extern void guiAnimBehaviorBaseCtor_Metropolis(void *object);

void *guiHudIconBehaviorCtor_Metropolis(void *object)
{
    do { guiAnimBehaviorBaseCtor_Metropolis(object); } while (0);
    *((void **)(((char *)object) + 0x24)) = D_2453D8;
    return object;
}
