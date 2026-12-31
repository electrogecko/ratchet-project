// shelf-compile-profile: g8_opt_stack_nosched12_nodelay_ps2eeas

float angleAbsDelta_Metropolis(float a, float b)
{
    register float delta __asm__("$f0") = a - b;
    register unsigned int bits __asm__("$1") = 0x40490FDBu;
    register float pi __asm__("$f14");

    /* Preserve one idle issue slot after loading pi. */
    __asm__ ("mtc1 %1,%0\n\tnop" : "=f"(pi) : "r"(bits));

    __asm__ ("abs.s %0,%0" : "+f"(delta));
    if (!(delta < pi)) {
        register float turn __asm__("$f1") = pi + pi;
        delta = turn - delta;
    }
    return delta;
}
