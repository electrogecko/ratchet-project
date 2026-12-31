// shelf-compile-profile: g8_opt_stack_nosched12_ps2eeas

/* The low bytes hold two path indices and a blend fraction. Inputs are not masked. */
typedef unsigned long Word;

void mobySetPackedPathColorWord_Metropolis(void *moby, unsigned int color, Word from, Word to, Word blend)
{
    register Word value __asm__("$2");
    register Word rgb __asm__("$5") = (Word)color << 32;
    register Word next __asm__("$7") = (Word)to << 8;
    register Word fraction __asm__("$8") = (Word)blend << 16;

    value = rgb | (Word)from;
    value |= next;
    value |= fraction;
    *(Word *)((unsigned char *)moby + 0x38) = value;
}
