// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

typedef struct { u8 pad[6676], local; } Player;

typedef struct {
    Vector velocity;
    u8 pad[40], mode, pending, pad1, sent;
    Player *owner;
    short pad2, timer;
} Shot;

typedef struct {
    u8 pad[16];
    Vector pos;
    u8 state, pad2[71];
    Shot *shot;
} Moby;

extern int *D_002412A0;
extern void fluxRifleShotSendImpactPacket_Metropolis(Moby *, int);
extern void fluxRifleShotUpdateDrawOrDelete_Metropolis(Moby *);
extern int fluxRifleShotCheckImpact_Metropolis(Moby *, float *);
extern void vecLerp3_Metropolis(float *, float *, float *, float);
extern void fluxRifleShotAddTrailSegment_Metropolis(Moby *, float *);
extern int vaFastDecTimeShort_Metropolis(short *);

void fluxRifleShotUpdate_Metropolis(Moby *obj)
{
    Shot *p = obj->shot;
    int state = obj->state;
    Vector start, point;
    float max;
    int i;

    if (state == 2) {
        if (p->owner && p->owner->local && p->pending && !p->sent)
            fluxRifleShotSendImpactPacket_Metropolis(obj, 0);
        fluxRifleShotUpdateDrawOrDelete_Metropolis(obj);
        return;
    }

    *(UyaQuadword *)start = *(UyaQuadword *)obj->pos;
    storeLoadedSumXYZ(obj->pos, obj->pos, p->velocity);
    if (obj->pos[0] < 2.0f || obj->pos[0] > 1021.0f ||
        obj->pos[1] < 2.0f || obj->pos[1] > 1021.0f ||
        obj->pos[2] < 2.0f || obj->pos[2] > 1021.0f) {
        if (obj->pos[0] < 5.0f)
            obj->pos[0] = 5.0f;
        if (obj->pos[1] < 5.0f)
            obj->pos[1] = 5.0f;
        if (obj->pos[2] < 5.0f)
            obj->pos[2] = 5.0f;

        max = 1016.0f;
        if (obj->pos[0] > max)
            obj->pos[0] = max;
        if (obj->pos[1] > max)
            obj->pos[1] = max;
        if (obj->pos[2] > max)
            obj->pos[2] = max;
        obj->state = 2;
        return;
    }

    if (!obj->state)
        obj->state = 1;
    if (fluxRifleShotCheckImpact_Metropolis(obj, start))
        obj->state = 2;

    if (p->mode != 1 && *D_002412A0 == 1) {
    
    for (i = 0; i < 10; ++i) {
            vecLerp3_Metropolis(point, start, obj->pos, i / 10.0f);
            fluxRifleShotAddTrailSegment_Metropolis(obj, point);
        }
    }

    fluxRifleShotUpdateDrawOrDelete_Metropolis(obj);
    if (vaFastDecTimeShort_Metropolis(&p->timer))
        obj->state = 2;
}
