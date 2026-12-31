// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

extern void guiAnimBehaviorCtor_Metropolis(unsigned char *obj, int id, void *arena);
extern unsigned char D_3B8FA0[];

void func_004C6198(unsigned char *obj, int id, void *arena)
{
    guiAnimBehaviorCtor_Metropolis(obj, id, arena);
    *(void **)(obj + 0x28) = D_3B8FA0;
    *(long *)(obj + 0x30) = 1;
    *(int *)(obj + 0x38) = 0;
    (*(float **)(obj + 4))[0] = 1.0f;
    (*(float **)(obj + 4))[1] = 1.0f;
    *(int *)(obj + 0x3C) = 1;
}
