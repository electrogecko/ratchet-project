// shelf-compile-profile: g8_opt_stack_nosched12_scalarret_ps2eeas

/* Accumulate X, Y and Z in the EE floating-point accumulator. */
float vecDot3_Metropolis(const float *a, const float *b)
{
    register float ax __asm__("$f1") = a[0];
    register float bx __asm__("$f2") = b[0];
    register float ay __asm__("$f3") = a[1];
    register float by __asm__("$f1");
    register float az __asm__("$f2");
    register float bz __asm__("$f3");
    float sum;

    __asm__ volatile ("mula.s %0,%1" : : "f"(ax), "f"(bx));
    by = b[1];
    az = a[2];
    __asm__ volatile ("madda.s %0,%1" : : "f"(ay), "f"(by));
    bz = b[2];
    __asm__ volatile ("madd.s %0,%1,%2" : "=f"(sum) : "f"(az), "f"(bz));
    return sum;
}
