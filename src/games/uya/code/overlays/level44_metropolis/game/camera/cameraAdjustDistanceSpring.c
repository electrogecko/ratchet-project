// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef struct { u8 bytes[1120]; } View;
extern View D_0024A190[];
extern float vecLength_Metropolis(float *);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern void vecScale_Metropolis(float *, float *, float);

int cameraAdjustDistanceSpring_Metropolis(u8 *camera, float *position, int allowGrowth, int active)
{
    u8 *view = D_0024A190[*(int *)(camera + 148)].bytes;
    u8 *p = *(u8 **)(camera + 112);
    u8 *spring = p + 384;
    u8 *settings = p + 528;
    u8 *follow = p + 96;
    float prev = vecLength_Metropolis((float *)spring);
    float dist;

    storeLoadedDifferenceXYZ((float *)spring, position, (float *)(p + 176));
    if (*(short *)(settings + 56)) {
        vecNormalizeToLength_Metropolis((float *)spring, (float *)spring, *(float *)(spring + 44) - *(float *)(settings + 48));
        return active;
    }

    dist = vecLength_Metropolis((float *)spring);
    if (__builtin_fabsf(*(float *)(*(u8 **)(view + 308) + 256)) > .05f && active) {
        *(short *)(settings + 52) = 2180;
        dist -= .075f;
    }

    if (!allowGrowth && *(int *)(view + 260) != 2 && prev < dist) {
        vecScale_Metropolis((float *)spring, (float *)spring, prev / dist);
        *(float *)(settings + 48) = *(float *)(spring + 44) - prev;
        return active;
    }

    if (dist < .2f) {
    
    if (dist <= .0001f)
            vecNormalizeToLength_Metropolis((float *)spring, (float *)(*(u8 **)(follow + 224) + 192), -.2f);
        else
            vecScale_Metropolis((float *)spring, (float *)spring, .2f / dist);
        dist = .2f;
    }
    *(float *)(settings + 48) = *(float *)(spring + 44) - dist;
    return 1;
}
