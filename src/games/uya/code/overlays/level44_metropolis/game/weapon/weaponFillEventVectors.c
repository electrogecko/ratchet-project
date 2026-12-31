// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef struct {
    float x, y, z;
} Point;

typedef struct {
    unsigned char header[3];
    unsigned char kind;
    int reserved;
    int id;
    Point position;
    Point direction;
} Event;

static inline void copyPoint(Point *dst, const Point *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void func_003C37F8(unsigned char *moby, Event *event)
{
    unsigned char *state;
    unsigned char *target;
    float offset[4] __attribute__((aligned(16)));

    if (event->kind != 8)
        return;
    state = *(unsigned char **)(moby + 0x68);
    if (*(short *)(state + 0x64))
        copyPoint(&event->position, (Point *)(state + 0x10));
    else
        copyPoint(&event->position, (Point *)state);
    copyPoint(&event->direction, (Point *)(state + 0x20));
    event->id = *(int *)(state + 0x5C);
    target = *(unsigned char **)(state + 0x70);
    if (target) {
        subtractOffset(offset, (float *)(state + 0x40), (float *)(target + 0x10));
        copyPoint(&event->position, (Point *)offset);
    }
}
