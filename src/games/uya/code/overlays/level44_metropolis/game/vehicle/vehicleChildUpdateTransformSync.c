// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    u8 pad[6676], active, pad1[13167];
    int flags;
} Player;

typedef struct {
    Vector pad, position, pad1[13], rotation;
} Moby;

typedef struct {
    void (*reset)(Moby *);
    void (*sample)(Moby *);
    void (*apply)(Moby *);
    int pad[4];
} Ops;

typedef struct {
    Vector pad[2];
    u8 history[144];
    Vector estimate, pad1[5];
    float *config;
    u8 pad2[12];
    Vector snapshot, pad3[12], last, lastAngles, pad4[2], position, angles, pad5[2];
    Vector speed, pad6, spawn, spawnAngles, origin, offset;
    Moby *moby;
    int pad7;
    Player *pilot, *passenger;
    int time, pad8[5];
    unsigned flags;
    short type;
    u8 pad9[2], active, pad10[15];
    float weight;
    int pad11, remaining;
} Vehicle;

extern Ops D_003372C8[];
extern int vaGetLocalPlayerIndexForPlayer_Metropolis(Player *);
extern void drInitVars_Metropolis(void *, float *, int);
extern void transformHistoryTick_Metropolis(void *);
extern float vecDistanceSquared_Metropolis(float *, float *);
extern float angleAbsDelta_Metropolis(float, float);
extern void vehicleChildSendTransformPacket_Metropolis(Vehicle *, int, int, int, int);
extern void transformHistoryRecordLocalSample_Metropolis(void *, float *, int);
extern void vehicleChildApplySyncedTransform_Metropolis(Vehicle *);

void vehicleChildUpdateTransformSync_Metropolis(Vehicle *v, int now)
{
    int send = 0;
    int local;

    if (v->flags & 8)
        return;

    local = vaGetLocalPlayerIndexForPlayer_Metropolis(v->pilot);
    /* Both combined flag tests use a 64-bit EE load. */
    if ((*(unsigned long *)&v->flags & 6) == 6 || local >= 0) {
        if (D_003372C8[v->type].sample)
            ((Ops *)(v->type * sizeof(Ops) + (unsigned)D_003372C8))->sample(v->moby);

        if ((*(unsigned long *)&v->flags & 0x802) == 0x802 && v->weight == 0.0f && !v->active) {
            v->flags &= ~0x806;
            drInitVars_Metropolis(v->history, v->position, now);
            send = 1;
            v->flags |= 8;
        } else {
            *(UyaQuadword *)v->snapshot = *(UyaQuadword *)v->position;
            transformHistoryTick_Metropolis(v->history);
        }

        if (now >= v->time + 67) {
            if (vecDistanceSquared_Metropolis(v->estimate, v->position) > v->config[5])
                send = 1;
            if (angleAbsDelta_Metropolis(v->lastAngles[0], v->angles[0]) > 0.1f ||
                angleAbsDelta_Metropolis(v->lastAngles[1], v->angles[1]) > 0.1f ||
                angleAbsDelta_Metropolis(v->lastAngles[2], v->angles[2]) > 0.1f)
                send = 1;
        }

        if (send) {
            vehicleChildSendTransformPacket_Metropolis(v, now, 0, ((int)v->flags >> 3) & 1, 0);
            *(UyaQuadword *)v->last = *(UyaQuadword *)v->position;
            *(UyaQuadword *)v->lastAngles = *(UyaQuadword *)v->angles;
            v->time = now;
            transformHistoryRecordLocalSample_Metropolis(v->history, v->last, now);
        }
    } else if (v->flags & 32) {
        vehicleChildApplySyncedTransform_Metropolis(v);
    }
}
