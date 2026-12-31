// shelf-compile-profile: g16_opt_stack_ps2eeas_g16

#include "metropolis_quadword.h"

typedef unsigned char u8;
extern int D_0024145C;
extern float D_002440A0[4];
extern void mobyAttachManipulator_Metropolis(u8 *, int, u8 *);
extern void matrixInitIdentity3x3_Metropolis(u8 *);
extern void mobySetStateAndRememberPrevious_Metropolis(u8 *, int, int);

void hovershipUpdateManipulators_Metropolis(u8 *obj)
{
    u8 *p = *(u8 **)(obj + 104);
    int i, mode;

    clearQuadword(p + 656);
    clearQuadword(p + 672);
    clearQuadword(p + 688);
    clearQuadword(p + 1008);
    mode = D_0024145C;
    *(int *)(p + 848) = 0;
    *(int *)(p + 852) = 0;

    if (mode == 18)
        *(float *)(p + 48) = *(short *)(p + 52) = 400;
    else if (mode == 20)
        *(float *)(p + 48) = *(short *)(p + 52) = 400;
    else if (mode == 26)
        *(float *)(p + 48) = *(short *)(p + 52) = 300;
    else if (mode == 29)
        *(float *)(p + 48) = *(short *)(p + 52) = 100;
    else
        *(float *)(p + 48) = *(short *)(p + 52) = 150;

    p[62] = 3;
    p[88] = 30;
    p[90] = 32;
    *(float *)(obj + 44) = *(float *)(*(u8 **)(obj + 36) + 36) * 0.8f;
    *(float *)(p + 872) = *(float *)(obj + 24);
    clearQuadword(p + 704);
    *(float *)(p + 912) = 0.0436332338f;
    *(int *)(p + 940) = -1;
    *(int *)(p + 980) = 8;
    *(int *)(p + 984) = 25;
    *(int *)(p + 988) = 5;
    *(int *)(p + 992) = 60;
    *(int *)(p + 904) = 0;
    *(int *)(p + 908) = 0;
    *(int *)(p + 916) = 0;
    *(int *)(p + 924) = 0;
    *(int *)(p + 920) = 0;
    *(int *)(p + 928) = 0;
    *(int *)(p + 864) = 0;
    *(int *)(p + 868) = 0;
    *(int *)(p + 932) = 0;
    *(int *)(p + 936) = 0;
    p[896] = 0;
    p[897] = 0;
    *(int *)(p + 952) = 0;
    *(short *)(p + 894) = 0;
    *(int *)(p + 884) = 0;
    *(int *)(p + 888) = 0;
    *(short *)(p + 892) = 0;
    *(int *)(p + 996) = 0;
    *(int *)(p + 1000) = 0;

    for (i = 0; i < 2; i++) {
        if (!p[145 + i * 64])
            mobyAttachManipulator_Metropolis(obj, i + 4, p + 144 + i * 64);
        if (!p[273 + i * 64])
            mobyAttachManipulator_Metropolis(obj, i + 2, p + 272 + i * 64);
        if (!p[401 + i * 64])
            mobyAttachManipulator_Metropolis(obj, i + 9, p + 400 + i * 64);
    }

    matrixInitIdentity3x3_Metropolis(p + 720);
    *(UyaQuadword *)(p + 960) = *(UyaQuadword *)(D_002440A0);
    *(int *)(p + 956) = 1;
    mobySetStateAndRememberPrevious_Metropolis(obj, 0, 2);

    *(UyaQuadword *)(p + 1056) = *(UyaQuadword *)(obj + 16);
    *(UyaQuadword *)(p + 720) = *(UyaQuadword *)(obj + 192);
    *(UyaQuadword *)(p + 736) = *(UyaQuadword *)(obj + 208);
    *(UyaQuadword *)(p + 752) = *(UyaQuadword *)(obj + 224);
}
