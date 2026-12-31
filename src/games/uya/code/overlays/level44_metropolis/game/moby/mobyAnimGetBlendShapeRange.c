// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned char u8;

void mobyAnimGetBlendShapeRange_Metropolis(u8 *obj, int *range, int *bits)
{
    u8 *model = *(u8 **)(obj + 36);
    int index = model[44];

    if (index) {
        u8 *entry = model + (index << 4);
        int count = *(short *)(entry + 2);
        int leading = count * 2;

        *range = count;
        __asm__ ("plzcw %0,%1" : "=r"(leading) : "r"(leading));
        *bits = 30 - leading;
    } else {
        *range = 0;
        *bits = 0;
    }
}
