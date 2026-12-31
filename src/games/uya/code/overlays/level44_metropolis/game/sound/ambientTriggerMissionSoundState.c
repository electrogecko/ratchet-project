// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001D5A10

#include "metropolis_vector.h"

static inline float magnitude(float value)
{
    __asm__ ("abs.s %0,%1" : "=f"(value) : "f"(value));
    return value;
}

extern void vecTransformByMatrix3_Metropolis(float *out, const float *src, const float *matrix);
extern int D_0024145C;
extern int *D_001D5A10;
extern void soundSetBackendMixConfig_Metropolis(int source, int mode, int volume, int left, int right);
extern void *vaGetMissionDef_Metropolis(int slot);

void ambientTriggerMissionSoundState_Metropolis(unsigned char *moby)
{
    unsigned char *state = *(unsigned char **)(moby + 8);
    float local[3][4] __attribute__((aligned(16)));

    if (D_0024145C == 48 || D_0024145C == 21) {
        soundSetBackendMixConfig_Metropolis(0, state[0], *(int *)(state + 4), state[1], state[2]);
        return;
    }
    if (*D_001D5A10 >= 2)
        return;

    *(UyaQuadword *)local[2] = *(const UyaQuadword *)((unsigned char *)vaGetMissionDef_Metropolis(0) + 160);
    storeLoadedDifferenceXYZ(local[0], local[2], (float *)(moby + 64));
    local[0][3] = 0;
    vecTransformByMatrix3_Metropolis(local[1], local[0], (const float *)(moby + 80));

    if (magnitude(local[1][0]) <= 1.0f && magnitude(local[1][1]) <= 1.0f &&
        magnitude(local[1][2]) <= 1.0f) {
        int volume = *(int *)(state + 4);
        int value = (int)(volume * ((local[1][0] + 1.0f) * 0.5f));

        if (value > volume)
            value = volume;
        soundSetBackendMixConfig_Metropolis((int)moby, state[0], value, state[1], state[2]);
        state[3] = 1;
    } else if (state[3]) {
        if (local[1][0] > 0.0f)
            soundSetBackendMixConfig_Metropolis(0, state[0], *(int *)(state + 4), state[1], state[2]);
        else
            soundSetBackendMixConfig_Metropolis((int)moby, 0, 0, 0, 0);
        state[3] = 0;
    }
}
