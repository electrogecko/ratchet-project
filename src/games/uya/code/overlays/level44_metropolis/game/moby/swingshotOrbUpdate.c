// shelf-compile-profile: g8_opt_stack_eeas_loop6_g1
// shelf-hoist-only: D_001DCD4C D_001D72AC

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef union {
    UyaQuadword q;
    float v[4];
} Vector;

extern int g_modeCurrentGameplayMode_Metropolis;
extern u8 *D_001DCD4C;
extern int D_001D72AC;
extern void mobySetColorRgb_Metropolis(u8 *, int, int, int);
extern void cameraQueueHeightOffsetPulse_Metropolis(int);
extern void mobyEffectMotionGetAxisVector_Metropolis(u8 *, Vector *, int);
extern void matrixOrientToNegatedVector_Metropolis(u8 *, Vector *, int);
extern float angleAddWrapPi_Metropolis(float, float);
extern int mobyCallOClass09bbHelper18_Metropolis(u8 *, u8 *, u8 *, int, int);
extern int playerProbeNearestActiveCollisionVolume_Metropolis(Vector *, int, float);
extern void vaRegisterDrawFunction_Metropolis(void (*)(u8 *), u8 *);
extern void swingshotOrbDrawCallback_Metropolis(u8 *);
extern void swingshotOrbVariant02f6DrawCallback_Metropolis(u8 *);

void swingshotOrbUpdate_Metropolis(u8 *obj)
{
    int *state = *(int **)(obj + 104);
    Vector pos;
    int i;
    u8 *ref;

    if (g_modeCurrentGameplayMode_Metropolis == 2)
        return;

    switch (obj[32]) {
    case 0:
        *(unsigned short *)(obj + 52) |= 0x1000;
        if (state[12] != -1 ||
            (state[15] != -1 &&
             ((ref = D_001DCD4C + state[15] * 256) && ref[32] != 254 && ref[32] != 253))) {
            obj[48] = 255;
            *(unsigned short *)(obj + 52) |= 0x41;
            obj[32] = 2;
            break;
        }

        mobySetColorRgb_Metropolis(obj, 192, 192, 192);
        for (i = 0; i < 4; i++)
            cameraQueueHeightOffsetPulse_Metropolis(i);

        if (D_001D72AC) {
            *(unsigned short *)(obj + 52) |= 0x100;
            mobyEffectMotionGetAxisVector_Metropolis(obj, &pos, 1);
            matrixOrientToNegatedVector_Metropolis(obj + 192, &pos, 0);
        }
        obj[32] = 1;
        break;
    case 1:
        if (*(short *)(obj + 170) == 803 ||
            *(short *)(obj + 170) == 6596 ||
            *(short *)(obj + 170) == 758)
            *(float *)(obj + 248) = angleAddWrapPi_Metropolis(*(float *)(obj + 248), 0.052359883f);
        break;
    case 2:
        if (state[15] != -1 &&
            !((ref = D_001DCD4C + state[15] * 256) && ref[32] != 254 && ref[32] != 253)) {
            *(unsigned short *)(obj + 52) |= 0x1000;
            *(unsigned short *)(obj + 52) &= ~0x41;
            mobyCallOClass09bbHelper18_Metropolis(obj, obj + 16, obj + 240, 0, 0);
            state[12] = -1;
            obj[32] = 0;
        }
        break;
    }

    pos.q = *(UyaQuadword *)(obj + 16);
    pos.v[3] = 2.0f;
    if (playerProbeNearestActiveCollisionVolume_Metropolis(&pos, 0, 64.0f) > 0) {
        if (*(short *)(obj + 170) != 758)
            vaRegisterDrawFunction_Metropolis(swingshotOrbDrawCallback_Metropolis, obj);
        else
            vaRegisterDrawFunction_Metropolis(swingshotOrbVariant02f6DrawCallback_Metropolis, obj);
    }
}
