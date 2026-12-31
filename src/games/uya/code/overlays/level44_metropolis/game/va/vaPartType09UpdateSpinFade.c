// shelf-compile-profile: g8_opt_stack_noczd_fpu2_ps2eeas_g8
// shelf-hoist-only: D_001D7D74

extern void vaDeletePart_Metropolis(void *part);
extern float angleAddWrapPi_Metropolis(float angle, float delta);
extern int vaFastDecTimeInt_Metropolis(int *timer);
extern int D_001D7D74;

typedef struct {
    int remaining;
    int reserved;
    float spin;
    float angle;
    int alpha;
} SpinState;

static inline int roundParticleValue(float input)
{
    float rounded;
    int result;

    __asm__ ("cvt.w.s %0,%1" : "=&f"(rounded) : "f"(input));
    __asm__ ("mfc1 %0,%1" : "=r"(result) : "f"(rounded));
    return result;
}

void func_0048B5B0(unsigned char *part)
{
    SpinState *state = (SpinState *)(part + 0x20);
    int life, duration;
    unsigned int alpha;

    if (vaFastDecTimeInt_Metropolis(&state->remaining)) {
        vaDeletePart_Metropolis(part);
        return;
    }
    state->angle = angleAddWrapPi_Metropolis(state->angle, state->spin);
    part[8] = roundParticleValue(state->angle * 128.0f / 3.14159265f) - 128;
    life = state->remaining;
    duration = D_001D7D74;
    if (life > duration * 3 / 4)
        alpha = state->alpha * (duration - life) / (duration / 4);
    else if (life < duration / 4)
        alpha = state->alpha * life / (duration / 4);
    else
        alpha = state->alpha;
    *(unsigned int *)(part + 4) = (alpha << 24) + (part[3] == 0x48 ? 0x4F4F4F : 0x7F7F7F);
}
