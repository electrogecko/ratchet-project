// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D6D08

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef struct {
    float position[4];
    float size;
    unsigned color;
    int texture;
    float scale;
    u8 *obj;
    u8 project, bucket;
    short flags;
    float angle;
    int mode;
    float x, y, width, height;
} Sprite;
typedef struct {
    Sprite items[14];
    int count;
} Queue;

extern Queue D_00253AC0;
extern int D_002412A8, D_001D6D08;
extern float vecDistance_Metropolis(float *, float *);

void effectQueueScreenSprite_Metropolis(int bucket, u8 *obj, unsigned color, float *position, int texture, int mode,
    float size, float scale, float angle, float x, float y, float width, float height)
{
    int i;
    register float savedSize __asm__("$f26") = size;
    Sprite *item;

    if (D_002412A8 == 2 || D_00253AC0.count >= 14)
        return;

    for (i = 0; i < D_00253AC0.count; ++i) {
        item = &D_00253AC0.items[i];
        if (item->obj != obj)
            continue;
        if (!position) {
            if (!item->project && item->x == x && item->y == y)
                return;
            /* Preserve the independent flag loads on the two duplicate checks. */
            __asm__ ("" : "+m"(item->project));
        }
        if (position && item->project == 1 && vecDistance_Metropolis(item->position, position) == 0.0f)
            return;
    }

    item = &D_00253AC0.items[D_00253AC0.count];
    item->obj = obj;
    item->size = savedSize;
    item->texture = texture;
    item->scale = scale;
    item->width = width;
    item->height = height;
    item->color = color;
    item->bucket = bucket;
    if ((int)(color >> 24) > D_001D6D08)
        item->color = (color & 0xffffff) | (D_001D6D08 << 24);

    item->x = x;
    item->y = y;
    if (position) {
        *(UyaQuadword *)item->position = *(UyaQuadword *)position;
        item->project = 1;
    } else {
        item->project = 0;
    }

    if (mode == -1) {
        item->mode = 2;
        item->angle = 1.57079632679f;
        item->flags = 0;
    } else {
        item->mode = mode;
        item->angle = angle;
        item->flags = 4;
    }
    D_00253AC0.count++;
}
