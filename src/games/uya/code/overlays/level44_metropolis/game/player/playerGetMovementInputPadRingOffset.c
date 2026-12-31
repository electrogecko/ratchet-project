// shelf-compile-profile: g8_opt_stack_ps2eeas

extern int playerResolveMovementInputQuadrant_Metropolis(void *player);

int playerGetMovementInputPadRingOffset_Metropolis(void *player)
{
    int offset = 12;
    int quadrant = playerResolveMovementInputQuadrant_Metropolis(player);
    register int vertical __asm__("$2") = 2;

    /* Keep the compare operands separate and the zero assignment in the delay slot. */
    __asm__ ("" : "+r"(quadrant), "+r"(vertical));
    if (quadrant == vertical) {
        __asm__ ("" : "+r"(offset));
        offset = 0;
    }
    return offset;
}
