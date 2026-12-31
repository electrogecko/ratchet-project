// shelf-compile-profile: g8_opt_stack_nosplit_ps2eeas

extern void guiBehaviorDestroy_Metropolis(void *obj, int flags);
extern void guiArenaFreeBlock_Metropolis(void *arena, void *block);
extern const unsigned char D_2452C8[];

void func_004C53F8(unsigned char *obj, int flags)
{
    *(const void **)(obj + 4) = D_2452C8;
    guiArenaFreeBlock_Metropolis(*(void **)(obj + 0x2C), *(void **)(obj + 0x28));
    guiBehaviorDestroy_Metropolis(obj, flags);
}
