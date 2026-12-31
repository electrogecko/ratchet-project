// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(void *part);

typedef struct {
    unsigned char reserved[0x14];
    void (*update)(void *part, void *data);
} ParticleCallbacks;

void func_00498D28(unsigned char *part)
{
    unsigned char *data = part + 0x20;
    ParticleCallbacks *callbacks;

    if (!data)
        return;
    if (vaFastDecTimeShort_Metropolis((short *)(part + 0xA))) {
        vaDeletePart_Metropolis(part);
        return;
    }
    callbacks = *(ParticleCallbacks **)(data + 4);
    if (callbacks)
        callbacks->update(part, data);
}
