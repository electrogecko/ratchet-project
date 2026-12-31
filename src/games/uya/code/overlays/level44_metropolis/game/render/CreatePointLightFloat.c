// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8

#include "metropolis_quadword.h"

extern int *D_002412A0;
extern float D_262A80[][8];

typedef struct {
    int unknown[3];
    unsigned char *buffer;
    int active;
    int reserved[7];
} LightSlot;
extern LightSlot D_262B80[];
extern unsigned char D_00262D00[][1024];
extern void memClearBlock16_Metropolis(UyaQuadword *dest, int size);

int CreatePointLightFloat_Metropolis(const float *position, float radius, float intensity,
    float r, float g, float b)
{
    int i;
    float *light;
    LightSlot *slot;

    if (*D_002412A0 >= 2)
        return -1;
    for (i = 0; i < 8; i++) {
        if (!D_262B80[i].active)
            break;
    }
    if (i == 8)
        return -1;

    light = D_262A80[i];
    slot = &D_262B80[i];
    *(UyaQuadword *)(light + 4) = *(const UyaQuadword *)position;
    light[7] = radius;
    light[0] = r;
    light[1] = g;
    light[2] = b;
    light[3] = intensity;
    memClearBlock16_Metropolis((UyaQuadword *)slot, sizeof(*slot));
    slot->active = 1;
    slot->buffer = D_00262D00[i];
    return i;
}
