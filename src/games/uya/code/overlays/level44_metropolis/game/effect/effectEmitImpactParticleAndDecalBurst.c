// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef unsigned int Color;
typedef struct { Color c[6]; } Palette;
extern Palette D_002433B8, D_002433D0;
extern float D_003B6F90[];
extern float randomFloatRange_Metropolis(float, float);
extern int randomIntMod_Metropolis(int);
extern int randomIntRangeInclusive_Metropolis(int, int);
extern void vaPartType0bSpawn_Metropolis(void *, void *, float, Color, Color, int, int, float, int, int);
extern void effectOClass0070Create_Metropolis(void *, void *, void *, float, int, int, int, int, int);
extern void vaSoundMobyPlayFunc_Metropolis(int, int, void *);
extern void effectOClass027fCreate_Metropolis(void *, void *, int, int);

void effectEmitImpactParticleAndDecalBurst_Metropolis(unsigned char *obj, void *pos, float scale, float size, int sound)
{
    int i;
    float zero[4] __attribute__((aligned(16)));
    clearQuadword(zero);

    for (i = 2; i >= 0; --i) {
        float speed = randomFloatRange_Metropolis(8, 10) * (1.0f / 60);
        Palette start = D_002433B8;
        Palette end = D_002433D0;

        vaPartType0bSpawn_Metropolis(pos, zero, scale * 400000,
            start.c[randomIntMod_Metropolis(6)], end.c[randomIntMod_Metropolis(6)],
            randomIntRangeInclusive_Metropolis(15, 20), randomIntRangeInclusive_Metropolis(25, 30),
            speed * scale, 0, 0);
    }

    if (obj) {
        effectOClass0070Create_Metropolis(obj, pos, zero, scale * 4, 20, 127, 64, 0, 48);
        effectOClass0070Create_Metropolis(obj, pos, zero, scale * 3, 29, 96, 32, 0, 32);
        if (obj[32] != 254)
            if (obj[32] != 253 && sound != -1)
                vaSoundMobyPlayFunc_Metropolis(sound, 0, obj);
    }

    if (size != 0) {
        if (size > 0)
            D_003B6F90[8] = D_003B6F90[10] = D_003B6F90[9] = size;
        else
            D_003B6F90[8] = D_003B6F90[10] = D_003B6F90[9] = 13;
        effectOClass027fCreate_Metropolis(D_003B6F90, pos, 0, 0);
    }
}
