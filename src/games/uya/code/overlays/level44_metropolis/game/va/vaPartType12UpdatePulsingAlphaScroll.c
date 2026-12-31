// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(unsigned char *part);

void vaPartType12UpdatePulsingAlphaScroll_Metropolis(unsigned char *part)
{
    float *state = (float *)(part + 32);

    state[1] += state[3] * 0.013f;
    if (state[1] <= 0.0f || vaFastDecTimeShort_Metropolis((short *)(part + 10))) {
        vaDeletePart_Metropolis(part);
        return;
    }
    if (state[1] >= 0.22f) {
        state[3] = -state[3];
        state[1] += state[3] * 0.013f;
    }

    *(float *)(part + 12) += 8190.0f;
    *(unsigned *)(part + 4) = (*(unsigned *)(part + 4) & 0xFFFFFF) |
                             ((unsigned)(int)(state[1] * 255.0f) << 24);
    state[2] += 0.012f;
    if (state[2] > 1.0f)
        state[2] -= 1.0f;
    part[8] = (int)(state[2] * 255.0f);
    *(float *)(part + 24) -= 0.02f;
}
