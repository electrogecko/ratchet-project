// shelf-compile-profile: g8_opt_stack_nosched12_ps2eeas

/* Reserve a 16-byte packet and write the section marker followed by three zero words. */

extern unsigned int *D_249150;

void gfxEmitFrameSectionMarker_Metropolis(unsigned int marker)
{
    register unsigned int *next __asm__("$2") = D_249150;
    register unsigned int tag __asm__("$3") = 0x90000000u;
    register unsigned int *p __asm__("$5");
    register unsigned int word __asm__("$4") = marker + tag;

    p = next;
    next += 4;
    D_249150 = next;
    p[0] = word;
    p[3] = 0;
    p[1] = 0;
    p[2] = 0;
}
