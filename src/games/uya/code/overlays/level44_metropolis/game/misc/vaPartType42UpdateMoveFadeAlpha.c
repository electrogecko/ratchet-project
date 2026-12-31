/* shelf-compile-profile: g8_opt_stack_ps2eeas_g8 */
extern void vaDeletePart_Metropolis(char *);

void vaPartType42UpdateMoveFadeAlpha_Metropolis(char *part)
{
    __asm__ (
        "lqc2 $vf1, 0x10(%0)\n\t"
        "lqc2 $vf2, 0x20(%0)\n\t"
        "vadd.xyz $vf1, $vf1, $vf2\n\t"
        "sqc2 $vf1, 0x10(%0)"
        : : "r"(part) : "memory"
    );
    *(float *)(part + 0xC) += *(float *)(part + 0x30);
    part[8]++;
    if (--(*(short *)(part + 0xA)) == 0)
    {
        *(int *)(part + 4) -= 0x01000000;
        *(short *)(part + 0xA) = 2;
    }
    if ((*(unsigned int *)(part + 4) & 0xFF000000U) == 0)
    {
        vaDeletePart_Metropolis(part);
    }
}
