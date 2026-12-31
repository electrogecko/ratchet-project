// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    char pad[32];
    void *target;
    int extra;
    float z;
    char gap[24];
    float x;
} Data;

typedef struct {
    char pad[104];
    Data *data;
    char gap[100];
    Vector axis;
} Moby;

typedef struct {
    char pad[3];
    unsigned char code;
    int extra;
    unsigned int uid;
    float params[3], direction[3];
} Event;

extern void vecScale_Metropolis(float *, float *, float);
extern unsigned int vaGuberGetUID_Metropolis(void *);
extern int func_003F7930(void);

static inline void copy3(float *out, const float *in)
{
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
}

void miniRocketTubePatchLaunchEventPayload_Metropolis(Moby *moby, Event *event)
{
    Vector direction, values;

    if (event->code == 8) {
        Data *p = moby->data;
        vecScale_Metropolis(direction, moby->axis, -1.f);
        copy3(event->direction, direction);

        if (p->target) {
            int id;
            Vector params;

            event->uid = vaGuberGetUID_Metropolis(p->target);
            id = func_003F7930();
            /* Pack three launch parameters into the unaligned event payload. */
            *(UyaQuadword *)params = 0;
            params[0] = p->x;
            params[1] = id;
            params[2] = p->z;
            *(UyaQuadword *)values = *(UyaQuadword *)params;
            copy3(event->params, values);
        } else
            event->uid = 0xffffffff;
    }
}
