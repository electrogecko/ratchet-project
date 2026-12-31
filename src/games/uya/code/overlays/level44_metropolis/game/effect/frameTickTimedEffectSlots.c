// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

typedef struct {
    int active;
    int reserved;
    int timer;
    int age;
    unsigned char rest[12];
} EffectSlot;

extern EffectSlot D_003A18A0[8];

void frameTickTimedEffectSlots_Metropolis(void)
{
    EffectSlot *slot = D_003A18A0;
    EffectSlot *end = slot + 8;

    do {
        if (!slot->active) {
            if (++slot->age > 10)
                slot->age = 10;
        } else {
            slot->age = 0;
        }

        {
            int timer = slot->timer;
            if (timer) {
                slot->timer = --timer;
                if (!timer)
                    slot->active = 0;
            }
        }
        slot++;
    } while ((int)slot < (int)end);
}
