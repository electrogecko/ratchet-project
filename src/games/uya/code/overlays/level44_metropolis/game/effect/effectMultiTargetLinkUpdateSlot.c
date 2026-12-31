// shelf-compile-profile: g8_opt_stack_vu0_nogcse_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef struct {
    float start[4], end[4];
    int color[4];
    u8 pad[128];
    float hit[4];
    int timer, duration;
    u8 *secondary;
    int unused;
    u8 *primary;
    u8 rest[12];
} Slot;
typedef struct { Slot slots[3]; void *settings; int count; } Link;
extern float D_0025BA20[];
extern void effectMultiTargetLinkResolveSlotPosition_Metropolis(float *, u8 *);
extern int vaCollsphereFix_Metropolis(float *, int, float, u8 *);
extern float vecDistance_Metropolis(float *, float *);
extern float randomFloatRange_Metropolis(float, float);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern void randomScatterVectorWide_Metropolis(float *, float, float);
extern int randomIntRangeInclusive_Metropolis(int, int);
extern void vaPartType74SpawnVectorOffsetScale_Metropolis(float *, float *, int, float, float, float, float, int, int, int, int);
extern void effectMultiTargetLinkUpdateSlotOscillation_Metropolis(Slot *, void *);
extern void vaFastDecTimeInt_Metropolis(int *);

void effectMultiTargetLinkUpdateSlot_Metropolis(u8 *obj, int index)
{
    Link *p = *(Link **)(obj + 104);
    Slot *s = &p->slots[index];

    effectMultiTargetLinkResolveSlotPosition_Metropolis(s->start, s->primary);
    if (s->timer <= 0 && vaCollsphereFix_Metropolis(s->start, 0, 4.f, s->primary)) {
        float old[4] __attribute__((aligned(16)));

        *(UyaQuadword *)old = *(UyaQuadword *)s->hit;
        *(UyaQuadword *)s->hit = *(UyaQuadword *)D_0025BA20;
        s->timer = s->duration;
        s->secondary = 0;

        if (vecDistance_Metropolis(old, s->hit) > 1.6f) {
            float normal[4] __attribute__((aligned(16)));
            float velocity[4] __attribute__((aligned(16)));
            int i;

            vecNormalizeToLength_Metropolis(
                normal, D_0025BA20 + 8, randomFloatRange_Metropolis(1.5f, 1.7f) * (1.f/60));
            for (i = 4; i >= 0; i--) {
                randomScatterVectorWide_Metropolis(velocity, .03f, .045f);
                storeLoadedSumXYZ(velocity, velocity, normal);
                vaPartType74SpawnVectorOffsetScale_Metropolis(
                    s->hit, velocity, randomIntRangeInclusive_Metropolis(20, 30),
                    .07f, .25f, .6f, .5f, s->color[0], s->color[2], 0, 0);
            }
        }
    }

    {
        Slot *slot = &p->slots[index];
        if (!slot->secondary)
            *(UyaQuadword *)slot->end = *(UyaQuadword *)slot->hit;
        else
            effectMultiTargetLinkResolveSlotPosition_Metropolis(slot->end, slot->secondary);
    }

    {
        Slot *slot = &p->slots[index];
        if (vecDistance_Metropolis(slot->start, slot->end) > 2.8f)
            slot->timer = 0;
        else
            slot->timer = slot->duration;
    }

    {
        Slot *slot = &p->slots[index];
        effectMultiTargetLinkUpdateSlotOscillation_Metropolis(slot, p->settings);
        if (slot->timer > 0)
            vaFastDecTimeInt_Metropolis(&slot->timer);
    }
}
