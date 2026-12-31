// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"
#include "metropolis_particle.h"

typedef unsigned char u8;
typedef struct Moby Moby;
typedef struct {
    u8 pad[120];
    Moby *held;
} Pickup;
typedef struct {
    u8 pad[12], sequences, pad1[3];
    void *collision;
    u8 pad2[48];
    unsigned short flags;
} Model;
struct Moby {
    u8 pad[16];
    float position[4];
    int pad1;
    Model *model;
    u8 pad2[8], drawDistance, pad3;
    unsigned short distance, flags;
    u8 pad4[46];
    int field64;
    Pickup *data;
    u8 pad5[44];
    void *collision;
    u8 pad6[68];
    float up[4];
    float rotation[4];
};
extern int weaponPickupResolveHeldOClassForPickup_Metropolis(Moby *);
extern void vecNormalizeToLength_Metropolis(float *, const float *, float);
extern int weaponPickupIsOClass1af2_Metropolis(Moby *);
extern Moby *weaponPickupCreateLinkedOClass1af3Visual_Metropolis(Moby *, int);
extern int weaponPickupHasFixedWeaponId_Metropolis(Moby *);
extern int weaponPickupIsOClass1b0b_Metropolis(Moby *);
extern int weaponPickupIsRandomWeaponPickupOClass_Metropolis(Moby *);
extern Moby *vaMobyCreateFunc_Metropolis(int, int);
extern int func_004174E8(Moby *);
extern void mobyAnimBlendToSequence_Metropolis(Moby *, int, int, int);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(Moby *);

void weaponPickupEnsureLinkedHeldVisual_Metropolis(Moby *moby)
{
    Pickup *pickup = moby->data;
    Moby *held;
    int type;
    float offset[4] __attribute__((aligned(16)));
    Model *model;
    float angle;

    if (pickup->held)
        return;
    type = weaponPickupResolveHeldOClassForPickup_Metropolis(moby);
    *(UyaQuadword *)offset = *(UyaQuadword *)moby->up;
    vecNormalizeToLength_Metropolis(offset, offset, 0.75f);
    if (weaponPickupIsOClass1af2_Metropolis(moby)) {
        Moby *visual = weaponPickupCreateLinkedOClass1af3Visual_Metropolis(moby, 0);
        addOffset(visual->position, visual->position, offset);
        pickup->held = visual;
    } else if (weaponPickupHasFixedWeaponId_Metropolis(moby) ||
               weaponPickupIsOClass1b0b_Metropolis(moby) ||
               weaponPickupIsRandomWeaponPickupOClass_Metropolis(moby)) {
        held = vaMobyCreateFunc_Metropolis(type, 0);
        held->field64 = 0;
        held->flags &= ~2;
        held->drawDistance = moby->drawDistance;
        held->distance = moby->distance;
        *(UyaQuadword *)held->position = *(UyaQuadword *)moby->position;
        advanceLoadedParticle(held->position, held->position, offset);
        held->rotation[0] = 0;
        held->rotation[2] = 0;
        if (func_004174E8(moby) || weaponPickupIsRandomWeaponPickupOClass_Metropolis(moby))
            held->rotation[1] = -1.57f;
        /* Use the first nonzero rotation component as the yaw adjustment. */
        angle = moby->rotation[0];
        if (angle != 0 || (angle = moby->rotation[1]) != 0)
            held->rotation[1] += angle;
        model = held->model;
        held->flags &= ~0x41;
        held->flags |= model->flags & 0x1000;
        held->collision = model->collision;
        if (model->sequences > 1)
            mobyAnimBlendToSequence_Metropolis(held, 1, 0, 0);
        mobyRefreshTransformBoundsAndGrid_Metropolis(held);
        pickup->held = held;
    }
}
