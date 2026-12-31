// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef struct {
    char pad[32];
    u8 state;
} Moby;

typedef struct {
    char pad[32];
    float up[4], pad1[4], forward[4];
    char pad2[80];
    float pos[4];
    char pad3[9332];
    Moby *moby;
} Player;

typedef struct Event {
    char pad[36];
    struct Event *next;
    Moby *effect;
    char pad1[10];
    short state;
    int delay, time;
    Player *player;
    struct { int pad[180]; Moby *moby; } *vehicle;
    struct { int pad[7]; Moby *moby; } *object;
    Player *source;
    char pad2[20];
    int local;
} Event;

extern Event *vehicleWeaponNetEventActiveList_Metropolis;
extern void vecScale_Metropolis(float *, float *, float);
extern void vehicleWeaponNetEventApply_Metropolis(float *, Event *, Moby *);
extern Event *vehicleWeaponNetEventFree_Metropolis(Event *);

void vehicleWeaponNetEventUpdateAll_Metropolis(void)
{
    Event *event = vehicleWeaponNetEventActiveList_Metropolis;
    float pos[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    Moby *target;
    float half;
    register int ready __asm__("$19");
    register float *out __asm__("$17");
    register int freeState __asm__("$18");

    if (!event)
        return;

    half = 0.5f;
    ready = 1;
    out = offset;
    __asm__ ("" : "+f"(half), "+r"(out) : "r"(ready));
    freeState = 3;
    __asm__ ("" : "+r"(freeState));

    do {
        switch (event->state) {
        case 0:
            if (--event->delay <= 0)
                event->state = 1;
            event = event->next;
            break;

        case 1:
            if (event->source) {
                if (!event->local) {
                    *(UyaQuadword *)pos = *(UyaQuadword *)event->source->pos;
                    vecScale_Metropolis(out, event->source->forward, half);
                    {
                        register UyaQuadword right __asm__("vf1") = loadVector(offset);
                        register UyaQuadword left __asm__("vf2") = loadVector(pos);
                        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(left) : "j"(right));
                        __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)pos) : "j"(left));
                    }
                    vecScale_Metropolis(out, event->source->up, half);
                    {
                        register UyaQuadword left __asm__("vf2") = loadVector(pos);
                        register UyaQuadword right __asm__("vf1") = loadVector(offset);
                        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(left) : "j"(right));
                        __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)pos) : "j"(left));
                    }
                    target = 0;
                    if (event->player)
                        target = event->player->moby;
                    if (event->vehicle)
                        target = event->vehicle->moby;
                    if (event->object)
                        target = event->object->moby;
                    vehicleWeaponNetEventApply_Metropolis(pos, event, target);
                }
                {
                    register int state __asm__("$2") = 2;
                    __asm__ ("" : "+r"(state));
                    event->state = state;
                }
            }
            event = event->next;
            break;

        case 2:
            if (++event->delay > 300 || !event->effect
                    || event->effect->state == 254 || event->effect->state == 253)
                event->state = freeState;
            event = event->next;
            break;

        case 3:
            event = vehicleWeaponNetEventFree_Metropolis(event);
            break;
        }
    } while (event);
}
