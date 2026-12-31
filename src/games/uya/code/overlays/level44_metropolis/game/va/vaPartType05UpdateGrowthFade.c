// shelf-compile-profile: g8_opt_stack_noczd_eeas_loop6_g8

extern void vaDeletePart_Metropolis(void *part);
extern int vaFastDecTimeInt_Metropolis(int *timer);
extern void vecCopy4_Metropolis(float *dst, const float *src);

typedef struct {
    int lifetime;
    float growth;
} ParticleState;

void func_0048AC20(unsigned char *part)
{
    ParticleState *state = (ParticleState *)(part + 0x20);
    unsigned int *color = (unsigned int *)(part + 4);
    int life;

    if (vaFastDecTimeInt_Metropolis(&state->lifetime)) {
        vaDeletePart_Metropolis(part);
        return;
    }
    vecCopy4_Metropolis((float *)(part + 0x10), (float *)(part + 0x10));
    *(float *)(part + 0xC) += state->growth;
    life = state->lifetime;
    if (life < 6)
        *color = (*color & 0xFFFFFF) | ((unsigned int)(life * 127 / 6) << 24);
}
