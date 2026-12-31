// shelf-compile-profile: g8_opt_stack_nosplit_ps2eeas

extern void guiBehaviorDestroy_Metropolis(void *obj, int flags);
extern const unsigned char D_245340[];

void func_004C50C0(unsigned char *obj, int flags)
{
    *(const void **)(obj + 4) = D_245340;
    guiBehaviorDestroy_Metropolis(obj, flags);
}
