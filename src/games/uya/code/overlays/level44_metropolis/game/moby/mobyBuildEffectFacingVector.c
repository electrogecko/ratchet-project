// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef struct {
    u8 pad[24];
    u8 kind, flags;
    unsigned short id;
    u8 reserved[20];
} Contact;
extern void vecNormalizeToLength_Metropolis(float *, const float *, float);
extern float vaFastCosf_Metropolis(float);
extern float vaFastSinf_Metropolis(float);
extern void vecScale_Metropolis(float *, const float *, float);
extern void effectSpawnLinkedStateObject_Metropolis(Contact *, u8 *, int, float *, float);
extern int vaCollMobysSphereFix_Metropolis(void *, float, int, u8 *, Contact *);

int mobyBuildEffectFacingVector_Metropolis(u8 *obj, void *center, float radius, int source, float amount,
    float scale, int kind, int flags, int mask)
{
    float dir[4] __attribute__((aligned(16)));
    Contact contact;

    if (*(unsigned short *)(obj + 52) & 0x100) {
        vecNormalizeToLength_Metropolis(dir, (float *)(obj + 224), 0.25f);
        storeLoadedSumXYZ(dir, dir, (float *)(obj + 192));
    } else {
        dir[0] = vaFastCosf_Metropolis(*(float *)(obj + 248));
        dir[1] = vaFastSinf_Metropolis(*(float *)(obj + 248));
        dir[2] = 1;
    }
    vecScale_Metropolis(dir, dir, scale);
    dir[3] = 5627.925f;
    effectSpawnLinkedStateObject_Metropolis(&contact, obj, source, dir, amount);
    contact.kind = kind;
    contact.flags = flags;
    contact.id = *(unsigned short *)(obj + 170);
    return vaCollMobysSphereFix_Metropolis(center, radius, mask, obj, &contact);
}
