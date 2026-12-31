// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned char u8;
typedef struct {
    u8 pad[1264];
    float rate[4], uv[4];
    float opacity;
    int active, phase;
    float velocity;
    int timer;
    int tail[3];
} Slot;
extern float dampFloatTowardTargetWithSnap_Metropolis(float, float, float, float, float *, float *);
extern int vaFastDecTimeInt_Metropolis(int *);

void lavaGunUpdateGroundFlameSlotFades_Metropolis(u8 *obj)
{
    u8 *state = *(u8 **)(obj + 104);
    int i, j;

    for (i = 0; i < 10; i++) {
        Slot *slot = (Slot *)(i * sizeof(Slot) + *(unsigned int *)(state + 96));
        register float *opacity __asm__("$4");

        if (slot->active != 1)
            continue;
        for (j = 0; j < 2; j++) {
            slot->uv[j] += slot->rate[j];
            if (slot->uv[j] <= -8.0f)
                slot->uv[j] += 8.0f;
        }

        /* Fade in, hold for 60 ticks, then fade out and release. */
        if (slot->phase == 0) {
            opacity = &slot->opacity;
            dampFloatTowardTargetWithSnap_Metropolis(0.5f, 0.002f, 0.0002f, 0.02f, opacity, &slot->velocity);
            if (slot->opacity == 0.5f) {
                slot->phase = 2;
                slot->timer = 60;
            }
        } else if (slot->phase == 1) {
            opacity = &slot->opacity;
            dampFloatTowardTargetWithSnap_Metropolis(0.0f, 0.002f, 0.0002f, 0.02f, opacity, &slot->velocity);
            if (slot->opacity == 0.0f)
                slot->active = 0;
        } else if (vaFastDecTimeInt_Metropolis(&slot->timer)) {
            slot->phase = 1;
        }
    }
}
