// shelf-compile-profile: g8_opt_stack_ps2eeas

extern float mobyAnimGetScaledFrameTime_Metropolis(unsigned char *m);

int mobyAnimCrossedScaledFrameTime_Metropolis(unsigned char *m, float t)
{
    unsigned char *p = m;
    int crossed;
    float current, delta, lower;
    int tFixed, currentFixed, lowerFixed;

    /* Preserve the object pointer through the frame-time query. */
    __asm__ ("" : "+r"(p));
    if (p[0x42] == p[0x43]) {
        current = mobyAnimGetScaledFrameTime_Metropolis(p);
        delta = *(float *)(p + 0x48);
        lower = current - delta * 0.5f;

        tFixed       = (int)(t * 4096.0f + 0.5f);
        currentFixed = (int)(current * 4096.0f + 0.5f);
        lowerFixed   = (int)(lower * 4096.0f + 0.5f);

        if (delta < 0.0f) {
            if (tFixed < currentFixed)
                return 0;
            crossed = tFixed < lowerFixed;
        } else {
            if (tFixed > currentFixed)
                return 0;
            crossed = tFixed > lowerFixed;
        }
        if (crossed)
            return 1;
    }
    return 0;
}
