/* shelf-compile-profile: opt_stack */
extern unsigned char D_2453C0[];
extern void guiAnimBehaviorBaseCtor_Metropolis(void *object);

void *guiHudTextBehaviorCtor_Metropolis(void *object)
{
    do { guiAnimBehaviorBaseCtor_Metropolis(object); } while (0);
    *((void **)(((char *)object) + 0x24)) = D_2453C0;
    return object;
}
