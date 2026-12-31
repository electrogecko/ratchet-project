// shelf-compile-profile: g8_opt_stack_wrappi_ps2eeas_g8

float angleSubWrapPi_Metropolis(float angle, float delta)
{
    float value = angle - delta;
    float original = value;
    register float pi __asm__("$f14") = 3.14159265358979323846f;
    register float lower __asm__("$f15") = -3.14159265358979323846f;

    /* Both tests use the initial value. Adjust by at most one turn. */
    if (!(value < pi)) {
        value -= pi;
        value -= pi;
    }
    if (original < lower) {
        value += pi;
        value += pi;
    }
    return value;
}
