// shelf-compile-profile: g8_opt_stack_ps2eeas

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(void *part);
extern float vaFastSinf_Metropolis(float angle);

typedef struct {
    int reserved;
    short remaining;
    short duration;
    int reserved2;
    int intensity;
} PulseState;

static inline int roundParticleValue(float input)
{
    float rounded;
    int result;

    __asm__ ("cvt.w.s %0,%1" : "=&f"(rounded) : "f"(input));
    __asm__ ("mfc1 %0,%1" : "=r"(result) : "f"(rounded));
    return result;
}

void func_004955C8(unsigned char *part)
{
    PulseState *state;
    unsigned int *color;
    float wave;
    float pulse;

    if (!part)
        return;
    state = (PulseState *)(part + 0x20);
    if (vaFastDecTimeShort_Metropolis(&state->remaining)) {
        vaDeletePart_Metropolis(part);
        return;
    }
    wave = vaFastSinf_Metropolis((float)state->remaining / state->duration * 6.2831855f);
    pulse = state->intensity * wave;
    __asm__ ("abs.s %0,%1" : "=f"(pulse) : "f"(pulse));
    color = (unsigned int *)(part + 4);
    *color = (*color & 0xFFFFFF) + ((unsigned int)roundParticleValue(pulse) << 24);
}
