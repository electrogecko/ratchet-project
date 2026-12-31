// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    Vector pad, position;
} Moby;

typedef struct {
    Vector pad[31], position, rotation, pad1, correction;
    Vector pad2[8], origin, offset;
    Moby *moby;
    int pad3[3], time, correctionTime, pad4[4], flags;
    char pad5[5];
    unsigned char active;
    char pad6[22];
    int remaining;
} Vehicle;

typedef struct {
    float position[3], rotation[3];
    int time, uid;
    unsigned char flags;
} Packet;

extern Vehicle *vehicleChildFindByHandle_Metropolis(int);

static inline void expand(float *out, const float *src)
{
    out[0] = src[0];
    out[1] = src[1];
    out[2] = src[2];
    out[3] = 0.0f;
}

void vehicleChildApplyTransformEvent_Metropolis(Packet *packet)
{
    Vehicle *v = vehicleChildFindByHandle_Metropolis(packet->uid);

    if (!v)
        return;

    if (packet->flags & 4) {
        expand(v->correction, packet->rotation);
        v->correctionTime = packet->time;
        return;
    }

    if (packet->flags & 8)
        v->active = 1;
    else
        v->active = 0;

    expand(v->position, packet->position);
    expand(v->rotation, packet->rotation);
    v->time = packet->time;
    v->flags |= 1;

    if (packet->flags & 1)
        v->flags |= 16;
    else if (packet->flags & 2) {
        Moby *moby = v->moby;

        v->remaining = 30;
        *(UyaQuadword *)v->origin = *(UyaQuadword *)moby->position;
        /* Complete the origin copy before computing the VU0 offset. */
        __asm__ volatile("" : : : "memory");
        subtractOffset(v->offset, v->position, moby->position);
        __asm__ volatile("" : : : "memory");
        v->flags |= 2;
    } else {
        /* The ordinary path repeats the dirty flag store. */
        v->flags |= 1;
    }
}
