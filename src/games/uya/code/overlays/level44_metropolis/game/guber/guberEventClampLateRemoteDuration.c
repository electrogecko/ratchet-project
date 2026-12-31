// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

typedef struct {
    unsigned int unk0;
    int unk4;
    char pad8[0x48];
    int unk50;
} GuberEvent;

void guberEventClampLateRemoteDuration_Metropolis(GuberEvent *event)
{
    unsigned int flags = event->unk0;
    register unsigned int duration __asm__("$4");
    register unsigned int ticks __asm__("$2");

    if (!(flags & 0x3f0))
        return;
    duration = (flags >> 4) & 63;
    if (duration > 16)
        duration = 16;
    if (duration) {
        ticks = duration;
        /* The retail wait loop consumes time without changing the event. */
        do {
        } while (--ticks);
    }
}
