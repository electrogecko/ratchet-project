// shelf-compile-profile: g8_opt_stack_ps2eeas

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(unsigned char *part);

void vaPartType0dUpdateTwoPhaseAlphaScale_Metropolis(unsigned char *part)
{
    unsigned char *state = part + 32;
    unsigned color;

    part[8] += state[8];
    *(float *)(part + 24) += *(float *)(state + 16);
    *(float *)(part + 12) *= *(float *)(state + 12);

    if (!*(int *)(state + 4)) {
        if (vaFastDecTimeShort_Metropolis((short *)(part + 10))) {
            *(int *)(state + 4) = 1;
            *(short *)(part + 10) = 30;
            color = 0x7f000000 | *(unsigned *)(state + 20);
        } else {
            color = ((unsigned)((int)((10 - *(short *)(part + 10)) * 9.6f) + 32) << 24) | *(unsigned *)(state + 20);
        }
    } else {
        if (vaFastDecTimeShort_Metropolis((short *)(part + 10))) {
            vaDeletePart_Metropolis(part);
            return;
        }
        color = ((unsigned)(int)(*(short *)(part + 10) * 4.23333311f) << 24) | *(unsigned *)(state + 20);
    }

    *(unsigned *)(part + 4) = color;
}
