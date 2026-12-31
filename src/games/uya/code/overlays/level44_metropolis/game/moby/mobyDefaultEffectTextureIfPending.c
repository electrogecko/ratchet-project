// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef struct {
    float pos[4];
    UyaQuadword normal;
} SurfaceEntry;
extern int D_002480E0;
extern SurfaceEntry D_0025B080[];
extern UyaQuadword D_0025BA40;
extern float collSampleRaisedPointLineHit_Metropolis(float *, float, int, int);
extern int vaCollHotspot_Metropolis(void);

void mobyDefaultEffectTextureIfPending_Metropolis(unsigned char *obj, float scale)
{
    float height, weight;

    if (!obj[49] || D_002480E0 >= 32)
        return;

    /* The probe stages the position even when the hotspot test fails. */
    *(UyaQuadword *)D_0025B080[D_002480E0].pos = *(UyaQuadword *)(obj + 16);
    height = collSampleRaisedPointLineHit_Metropolis((float *)(obj + 16), 0.5f, 0, 0);
    if (vaCollHotspot_Metropolis()) {
        D_0025B080[D_002480E0].pos[2] = height + 0.025f;
        D_0025B080[D_002480E0].normal = D_0025BA40;
        weight = (8 - __builtin_fabsf(*(float *)(obj + 24) - height)) * 0.125f;
        if (weight < 0.25f)
            weight = 0.25f;
        D_0025B080[D_002480E0].pos[3] = scale * weight;
        D_002480E0++;
    }
}
