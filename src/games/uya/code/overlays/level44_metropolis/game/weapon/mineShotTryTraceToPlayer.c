// shelf-compile-profile: g32_opt_stack_ps2eeas_g32

#include "metropolis_quadword.h"

typedef unsigned char u8;
extern u8 *vaPlayerStructArray_Metropolis[8];
extern float D_0025BA20[12];
extern void playerBuildMovementSpaceVector_Metropolis(u8 *, UyaQuadword *, int, float, float, float);
extern int vaCollLineFix_Metropolis(UyaQuadword *, float *, int, u8 *, int);
extern void vecScale_Metropolis(float *, float *, float);
extern int playerResolveRelativeLineTrace_Metropolis(u8 *, float *, u8 *, u8 *, u8 *, int, int, int, u8 *, int, float);
extern void mineShotDrawDeferredTraceEffect_Metropolis(u8 *);
extern void queueDeferredCallback_Metropolis(void (*)(u8 *), u8 *);

int mineShotTryTraceToPlayer_Metropolis(u8 *state, u8 *obj, float *target)
{
    u8 *player = 0;
    int result;
    float start[4] __attribute__((aligned(16)));

    if (*(unsigned short *)(state + 124) < 8)
        player = vaPlayerStructArray_Metropolis[*(short *)(state + 124)];
    if (!player)
        return 0;
    if (obj[32]) {
        *(short *)(state + 54) = 1;
        return 0;
    }

    result = 0;
    if (player[6676]) {
        playerBuildMovementSpaceVector_Metropolis(player, (UyaQuadword *)start, 1, 0.0f, 0.0f, 0.37f);
        if (vaCollLineFix_Metropolis((UyaQuadword *)start, target, 50, obj, 0)) {
            /* The collision point precedes the normal by two quadwords. */
            register float *normal __asm__("$16") = D_0025BA20 + 8;
            vecScale_Metropolis((float *)(state + 32), normal, 0.0009765625f);
            *(UyaQuadword *)(state + 16) = *((UyaQuadword *)normal - 2);
            result = 1;
        } else {
            result = playerResolveRelativeLineTrace_Metropolis(player, target, state, state + 16, state + 32,
                *(int *)(obj + 184), 1, 0, state + 120, 0, 0.003277778f);
        }
    }

    if (result)
        queueDeferredCallback_Metropolis(mineShotDrawDeferredTraceEffect_Metropolis, obj);
    return result;
}
