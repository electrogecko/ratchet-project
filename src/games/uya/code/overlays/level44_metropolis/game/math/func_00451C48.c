// shelf-compile-profile: g8_opt_stack_nosched12_scalarret_ps2eeas

/* Interpret the float bits as a signed word, scale by 2^-23 and subtract 127. */

float func_00451C48(float value)
{
    register float word __asm__("$f0");
    register unsigned int bits __asm__("$2");
    register float bias __asm__("$f1");
    register float scale __asm__("$f2");

    __asm__ ("cvt.s.w %0,%1" : "=f"(word) : "f"(value));
    bits = 0xC27E0000u; /* -63.5 */
    __asm__ ("mtc1 %1,%0" : "=f"(bias) : "r"(bits));
    bits = 0x34000000u; /* 2^-23 */
    __asm__ ("mtc1 %1,%0" : "=f"(scale) : "r"(bits));
    __asm__ ("adda.s %2,%2\n\t"
             "madd.s %0,%0,%1" : "+f"(word) : "f"(scale), "f"(bias));
    return word;
}
