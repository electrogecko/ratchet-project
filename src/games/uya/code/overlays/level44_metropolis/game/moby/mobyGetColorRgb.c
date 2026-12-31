// shelf-compile-profile: g8_opt_stack_nosched12_nodelay_ps2eeas

/* Extract RGB from the high half of the packed field. */
typedef unsigned long Word;

void mobyGetColorRgb_Metropolis(void *moby, int *red, int *green, int *blue)
{
    register Word color __asm__("$4") = *(Word *)((unsigned char *)moby + 0x38);
    register int r __asm__("$1");
    register int g __asm__("$2");
    register int b __asm__("$3");

    __asm__ ("dsrl32 %0,%1,0" : "=r"(r) : "r"(color));
    g = color >> 40;
    b = color >> 48;

    r &= 255;
    g &= 255;
    b &= 255;
    *red = r;
    *green = g;
    *blue = b;
}
