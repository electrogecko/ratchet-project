// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001D7B14

#include "metropolis_vector.h"

extern int vaCollLineFix_Metropolis(float *a, float *b, int mask, void *ignore, int flag);
extern int vaCollHotspot_Metropolis(void);
extern float mobyProjectGroundAlignedVector_Metropolis(const float *point, int mode);
/* EE argument registers a0/a1/a2 carry position/extra/color, f12/f13 carry size/rate. */
extern void *vaPartType2dSpawnMoveFadeAlpha_Metropolis(float *position, float size, int extra, float rate, int color);
extern void *vaPartType42SpawnMoveFadeAlpha_Metropolis(float *position, int color, float size, float rate);
extern void vaDeletePart_Metropolis(unsigned char *part);
extern float D_0025BA20[4];
extern float D_0025BA00[];
/* Absolute and GP-relative names for the same runtime word. */
extern int D_002433A4;
extern int D_001D7B14;

void vaPartType23UpdateGroundProbeFade_Metropolis(unsigned char *part)
{
    unsigned char *state = part + 32;
    float step[4] __attribute__((aligned(16)));
    int mode = *(int *)(state + 16);

    if (!mode) {
        storeLoadedSumXYZ((float *)(part + 16), (float *)(part + 16), (float *)state);
    } else if (mode == 1) {
        storeLoadedSumXYZ(step, (float *)(part + 16), (float *)state);
        if (vaCollLineFix_Metropolis((float *)(part + 16), step, 2, 0, 0)) {
            if (!vaCollHotspot_Metropolis())
                vaPartType2dSpawnMoveFadeAlpha_Metropolis(D_0025BA20, 0.2f, D_002433A4, 5250.0f, -1);
            goto expire;
        }
        *(UyaQuadword *)(part + 16) = *(UyaQuadword *)step;
    } else if (mode == 3) {
        float ground;
        float *position = (float *)(part + 16);

        storeLoadedSumXYZ(position, position, (float *)state);
        ground = mobyProjectGroundAlignedVector_Metropolis(position, 0);
        if (*(float *)(part + 24) < ground) {
            int extra = D_001D7B14;
            *(float *)(part + 24) = ground;
            vaPartType2dSpawnMoveFadeAlpha_Metropolis(position, 0.2f, extra, 5250.0f, -1);
            goto expire;
        }
    } else {
        storeLoadedSumXYZ(step, (float *)(part + 16), (float *)state);
        if (vaCollLineFix_Metropolis((float *)(part + 16), step, 2, 0, 0)) {
            if (vaCollHotspot_Metropolis()) {
                D_0025BA00[10] += 0.05f;
                vaPartType42SpawnMoveFadeAlpha_Metropolis(D_0025BA00 + 8, -1, 0.25f, 3150.0f);
            }
expire:
            vaDeletePart_Metropolis(part);
            return;
        }
        *(UyaQuadword *)(part + 16) = *(UyaQuadword *)step;
    }

    *(float *)(state + 8) -= *(float *)(state + 28);
    part[8] += 2;
    if (--*(int *)(state + 20) <= 0 || *(float *)(part + 24) < *(float *)(state + 24)) {
        *(unsigned *)(part + 4) -= 0x10000000;
        if (*(int *)(part + 4) < 0)
            vaDeletePart_Metropolis(part);
    }
}
