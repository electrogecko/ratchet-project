// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

static inline float magnitude(float value)
{
    __asm__ ("abs.s %0,%0" : "+f"(value));
    return value;
}

extern void vecTransformByMatrix3_Metropolis(float *out, const float *src, const float *matrix);
extern float D_00249FC0[4];
extern unsigned char D_001FE1A0[];
extern unsigned char *D_002481EC;
extern int vaFastDecTimeInt_Metropolis(int *timer);
extern int soundPlayAttachedToMoby_Metropolis(int id, int arg, char *moby, int volume);
extern void soundStopHandle_Metropolis(unsigned int handle);
extern int randomIntMod_Metropolis(int max);

void ambientBuildDirectionTransformSmall_Metropolis(unsigned char *moby)
{
    int *state = *(int **)(moby + 8);
    float local[2][4] __attribute__((aligned(16)));
    UyaQuadword delta;
    int mode = 25;
    unsigned char *slot;
    unsigned char *playing;

    /* One 16-byte listener load addressed by the first component. */
    __asm__ ("lqc2 %0,%1" : "=j"(delta) : "m"(D_00249FC0[0]));
    __asm__ ("vsub.xyz %0,%0,%1" : "+j"(delta) : "j"(loadVector((float *)(moby + 64))));
    storeVector(local[0], delta);
    local[0][3] = 0;
    vecTransformByMatrix3_Metropolis(local[1], local[0], (const float *)(moby + 80));

    if (magnitude(local[1][0]) <= 1.0f && magnitude(local[1][1]) <= 1.0f &&
        magnitude(local[1][2]) <= 1.0f) {
        if (D_002481EC[state[0] * 32 + 24])
            mode = 29;

        /* Inside the region retail probes even handle -1. Its owner field
         * then lands at offset 128 from the sound system base. */
        playing = (unsigned char *)((unsigned)D_001FE1A0 + (unsigned)state[4] * 128);
        if (*(unsigned char **)(playing + 256) != moby || !playing[208]) {
            if (vaFastDecTimeInt_Metropolis(state + 3)) {
                state[4] = soundPlayAttachedToMoby_Metropolis(state[0], mode, (char *)moby, 1024);
                if (state[2] > 0) {
                    int delay = state[1] + randomIntMod_Metropolis(state[2] - state[1]);
                    state[3] = (int)(delay * 60.0f);
                }
                return;
            }
        } else {
            *(int *)(playing + 280) = mode;
            return;
        }
    } else if (state[4] != -1) {
        slot = (unsigned char *)((unsigned)D_001FE1A0 + (unsigned)state[4] * 128);
        if (*(unsigned char **)(slot + 256) == moby && slot[208])
            soundStopHandle_Metropolis(state[4]);
    }
    state[4] = -1;
}
