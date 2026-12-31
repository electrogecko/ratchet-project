// shelf-compile-profile: g8_opt_stack_fpu2_ps2eeas_g8

float angleWrapPiRange_Metropolis(float angle)
{
    const float pi = 3.14159265f;
    const float turn = 6.28318531f;

    float turns;

    angle = (angle + pi) / turn;
    /* Convert the turn count in the FPU without a GPR round trip. */
    __asm__ ("cvt.w.s %0,%1" : "=f"(turns) : "f"(angle));
    __asm__ ("cvt.s.w %0,%0" : "+f"(turns));
    angle = (angle - turns) * turn;
    return angle - pi;
}
