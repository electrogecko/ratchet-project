// shelf-compile-profile: g16_opt_stack_vu0_ps2eeas_g0

#include "metropolis_vector.h"

typedef unsigned char u8;
extern u8 D_001FE1A0[];
extern float D_00242AB0[4];
extern void mobyUpdateManipulatorTween_Metropolis(u8 *, u8 *, int, float, float);
extern int vaSoundMobyPlayFunc_Metropolis(int, int, u8 *);
extern void soundStopHandle_Metropolis(int);
extern void rotationDeltaFromEulerFrames_Metropolis(u8 *, float *, UyaQuadword *, u8 *);

void playerTurretUpdateTweenPair_Metropolis(u8 *obj)
{
    u8 *data = *(u8 **)(obj + 104);
    UyaQuadword vectors[3];
    int handle;
    u8 *sound;

    vectors[1] = *(UyaQuadword *)(obj + 240);
    vectors[0] = *(UyaQuadword *)(obj + 16);
    *(float *)(obj + 248) = *(float *)(data + 576);
    *(float *)(data + 440) = *(float *)(data + 312) = *(float *)(data + 480) = *(float *)(data + 608);
    mobyUpdateManipulatorTween_Metropolis(obj, data + 208, 2, 1.0f, 0.0f);
    mobyUpdateManipulatorTween_Metropolis(obj, data + 336, 3, 1.0f, 0.0f);

    if (__builtin_fabsf(*(float *)(data + 464)) > 0.0f ||
        __builtin_fabsf(*(float *)(data + 468)) > 0.0f) {
        register int current __asm__("$4") = *(int *)(data + 500);
        if (current == -1 || *(u8 **)((sound = D_001FE1A0 + (current << 7)) + 220) != obj || !sound[208])
            *(int *)(data + 500) = vaSoundMobyPlayFunc_Metropolis(4, 4, obj);
    } else {
        handle = *(int *)(data + 500);
        if (handle != -1 && *(u8 **)((sound = D_001FE1A0 + (handle << 7)) + 220) == obj && sound[208])
            soundStopHandle_Metropolis(handle);
        *(int *)(data + 500) = -1;
    }

    /* Preserve the translation delta beside the original Euler frame. */
    {
        UyaQuadword old;
        UyaQuadword change;

        __asm__ volatile ("lqc2 %0,%1" : "=j"(old) : "m"(vectors[0]));
        __asm__ volatile ("lqc2 %0,%1" : "=j"(change) : "m"(*(UyaQuadword *)(obj + 16)));
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(change) : "j"(old));
        storeVector((float *)&vectors[2], change);
    }
    rotationDeltaFromEulerFrames_Metropolis(data + 48, D_00242AB0, &vectors[1], obj + 240);
}
