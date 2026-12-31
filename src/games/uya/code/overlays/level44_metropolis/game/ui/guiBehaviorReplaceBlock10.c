// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

extern void guiArenaFreeBlock_Metropolis(void *arena, void *block);

void func_004C5680(unsigned char *obj, void *block)
{
    void *old = *(void **)(obj + 0x10);

    if (block != old) {
        if (*(void **)(obj + 0x20) && !obj[0x18]) {
            guiArenaFreeBlock_Metropolis(*(void **)(obj + 0x20), old);
            obj[0x18] = 1;
        }
        *(void **)(obj + 0x10) = block;
    }
}
