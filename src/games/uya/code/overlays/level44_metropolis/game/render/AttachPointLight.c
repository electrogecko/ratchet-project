// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef struct {
    short tie, ties, shrub, shrubs, terrain, fragments;
    short *indices;
    int state, rest[7];
} Light;

typedef struct { short pad[13], lights, tail[2]; } Object;

extern Light D_00262B80[];
extern int *D_002412A0;
extern Object *D_00249064, *D_002490B8[];

typedef struct { float color[4]; UyaQuadword position; } Point;
extern Point D_00262A80[];
extern short *TieAttachPointLight_Metropolis(short *, short *, int, UyaQuadword *);
extern short *ShrubAttachPointLight_Metropolis(short *, short *, int, UyaQuadword *);
extern short *TfragAttachPointLight_Metropolis(short *, short *, int, UyaQuadword *);

void AttachPointLight_Metropolis(int index)
{
    Light *light = &D_00262B80[index];
    Point *point = &D_00262A80[index];
    short *start = light->indices;
    short *end = start + 512;
    UyaQuadword *pos = &point->position;
    UyaQuadword position = *pos;

    if (start >= end)
        return;

    /* The EE code also spills the position before attaching ties. */
    __asm__ ("" : : "m"(position));
    light->tie = 0;
    start = TieAttachPointLight_Metropolis(start, end, index, pos);
    light->ties = start - light->indices;

    if (*D_002412A0 > 1) {
        int i, j;
        for (i = 1; i < *D_002412A0; i++) {
            Object *objects = D_002490B8[i];
            short *src = light->indices + light->tie;
            for (j = 0; j < light->ties; j++) {
                int id = *src++;
                objects[id].lights = D_00249064[id].lights;
            }
        }
    }

    if (start >= end)
        return;

    light->shrub = start - light->indices;
    start = ShrubAttachPointLight_Metropolis(start, end, index, &point->position);
    light->shrubs = start - light->indices - light->shrub;

    if (start >= end)
        return;

    light->terrain = start - light->indices;
    start = TfragAttachPointLight_Metropolis(start, end, index, &point->position);
    light->fragments = start - light->indices - light->terrain;
}
