// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

#include "metropolis_quadword.h"

typedef struct {
    UyaQuadword vector;
    void *owner;
    unsigned mask;
    unsigned char mode;
    unsigned char flags;
    unsigned short objectId;
    float strength;
    unsigned secondaryMask;
    float field24;
    int value;
} EffectInput;

typedef struct {
    UyaQuadword reserved;
    UyaQuadword vector;
    void *owner;
    unsigned mask;
    unsigned char mode;
    unsigned char flags;
    unsigned short objectId;
    float strength;
    unsigned secondaryMask;
    float field34;
    unsigned char *target;
    int value;
} EffectSlot;

extern struct {
    int pad[5];
    unsigned next;
} D_25BA00;
extern EffectSlot D_25FC80[];

void func_00476590(void *object, void *params)
{
    unsigned char *target = object;
    const EffectInput *in = params;
    unsigned next = D_25BA00.next;
    unsigned oldMask = 0;
    EffectSlot *slot;

    /* A reused ring slot can still be referenced by its old target. */
    if (target[0xA8] != 0xFF) {
        EffectSlot *previous = &D_25FC80[target[0xA8]];

        if (previous->target == target) {
            if (previous->strength > in->strength) {
                previous->mask |= in->mask;
                return;
            }
            oldMask = previous->mask;
        }
    }

    /* Keep both masks when replacing an equal or weaker effect. */
    slot = &D_25FC80[next];
    clearQuadword(slot);
    D_25FC80[next].vector = in->vector;
    slot->mask = in->mask | oldMask;
    slot->owner = in->owner;
    slot->mode = in->mode;
    slot->flags = in->flags;
    slot->objectId = in->objectId;
    slot->strength = in->strength;
    slot->field34 = in->field24;
    slot->secondaryMask = in->secondaryMask;
    slot->target = target;
    slot->value = in->value;
    target[0xA8] = next;
    D_25BA00.next = (next + 1) & 63;
}
