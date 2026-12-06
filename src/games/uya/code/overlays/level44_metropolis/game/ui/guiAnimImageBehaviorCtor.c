/* shelf-compile-profile: opt_stack */
extern unsigned char D_2453F0[];
extern void guiAnimBehaviorBaseCtor_Metropolis(void *object);

void *guiAnimImageBehaviorCtor_Metropolis(void *object)
{
    do { guiAnimBehaviorBaseCtor_Metropolis(object); } while (0);
    *((void **)(((char *)object) + 0x24)) = D_2453F0;
    return object;
}
