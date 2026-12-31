// shelf-compile-profile: g8_opt_stack_nosched12_ps2eeas

/* Read the whole packed field and preserve its low path word. */
typedef unsigned long Word;

void mobySetColorRgb_Metropolis(void *moby, int red, int green, int blue)
{
    Word *color = (Word *)((unsigned char *)moby + 0x38);
    register Word value __asm__("$2") = *(volatile Word *)color;
    register Word r __asm__("$5") = (Word)red << 32;
    register Word g __asm__("$6") = (Word)green << 40;
    register Word b __asm__("$7") = (Word)blue << 48;

    value = (value << 32) >> 32;
    value |= r;
    value |= g;
    value |= b;
    /* Align the return and its delay slot as a pair. */
    __asm__ (".p2align 3" : "+r"(value));
    *color = value;
}
