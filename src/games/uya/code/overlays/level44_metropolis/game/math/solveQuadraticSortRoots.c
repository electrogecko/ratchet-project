// shelf-compile-profile: g8_opt_stack_fpu2_divdouble_ps2eeas_g8

int solveQuadraticSortRoots_Metropolis(float a, float b, float c, float *hi, float *lo)
{
    float disc = b * b - 4 * a * c;
    float root;

    if (disc == 0) {
        *hi = -b / (a + a);
        return 1;
    }

    /* Retail fills both outputs even when the root count is zero. */
    __asm__("sqrt.s %0,%1" : "=f"(root) : "f"(__builtin_fabsf(disc)));
    *hi = (-b + root) / (a + a);
    *lo = (-b - root) / (a + a);
    if (*hi < *lo) {
        float tmp = *lo;
        *lo = *hi;
        *hi = tmp;
    }
    return disc > 0 ? 2 : 0;
}
