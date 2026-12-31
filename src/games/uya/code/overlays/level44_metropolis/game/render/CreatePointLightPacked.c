// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8

#include "metropolis_quadword.h"

typedef struct {
    short tie, ties, shrub, shrubs, terrain, fragments;
    short *indices;
    int state, rest[7];
} Light;

extern Light D_00262B80[];
extern int *D_002412A0;

typedef struct { float color[4]; UyaQuadword position; } Point;
extern Point D_00262A80[];
extern short D_00262D00[][512];
extern void memClearBlock16_Metropolis(void *, int);

int CreatePointLightPacked_Metropolis(UyaQuadword *pos, int color, float radius, float intensity)
{
    int i;
    Light *light;
    Point *point;

    if (*D_002412A0 > 1)
        return -1;
    for (i = 0; i < 8 && D_00262B80[i].state; i++)
        ;
    if (i == 8)
        return -1;

    {
        float red = (color & 255) / 128.f;
        float green = ((color >> 8) & 255) / 128.f;
        register float blue __asm__("$f2") = ((color >> 16) & 255) / 128.f;

        point = &D_00262A80[i];
        point->position = *pos;
        ((float *)&point->position)[3] = radius;
        point->color[0] = red;
        point->color[1] = green;
        point->color[2] = blue;
        point->color[3] = intensity;
    }

    light = &D_00262B80[i];
    memClearBlock16_Metropolis(light, sizeof(*light));
    light->state = 1;
    light->indices = D_00262D00[i];
    return i;
}
