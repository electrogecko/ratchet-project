// shelf-compile-profile: g32_opt_stack_vu0_eeas_loop6_keep_g1
// shelf-hoist-only: D_001DC1D8 D_001DE184

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef unsigned char u8;

typedef struct {
    float meter;
    u8 pad[8];
    int handle, frame, duration;
    short timers[4];
    int counts[4];
    u8 unused[16];
    u8 *owner;
} Shield;

extern int D_00249980[4], D_00249990[8];
extern short D_002499D0[5];
extern Vector D_00395A80[];
extern Vector D_00249940, D_00249950, D_00249960, D_00249970;
extern float D_001DC1D8, D_001DE184;
extern u8 *vaMobyCreateFunc_Metropolis(int, int);
extern void matrixFromEuler3x3_Metropolis(float *, float *);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern void vecCross_Metropolis(float *, float *, float *);
extern void func_004C3C30(int);
extern float mode8GetSharedMeterValue_Metropolis(void);
extern void vaSoundMobyPlayFunc_Metropolis(int, int, u8 *);

u8 *vaGiveShieldFunc_Metropolis(u8 *owner)
{
    u8 *moby = vaMobyCreateFunc_Metropolis(6967, 128);

    if (moby) {
        Shield *p = *(Shield **)(moby + 104);
        float *x = (float *)(moby + 192);
        register float *z __asm__("$21") = (float *)(moby + 224);
        register float *y __asm__("$20") = (float *)(moby + 208);
        register float *axis __asm__("$5");
        short *timers;
        int *counts;

        p->owner = owner;
        moby[48] = 255;
        moby[32] = 1;
        *(unsigned short *)(moby + 52) |= 0x41;
        matrixFromEuler3x3_Metropolis(x, (float *)(moby + 240));

        /* Preserve the first matrix column through the reverse clear. */
        axis = x;
        __asm__ ("" : "+r"(axis));
        {
            register int n __asm__("$3") = 3;
            unsigned cursor = (unsigned)&D_00249980[3];

            for (; n >= 0; --n, cursor -= sizeof(int))
                *(int *)cursor = 0;
        }

        timers = p->timers;
        counts = p->counts;
        vecNormalizeToLength_Metropolis(D_00395A80[0], axis, D_001DC1D8);
        *(UyaQuadword *)D_00249940 = *(UyaQuadword *)(moby + 224);
        vecNormalizeToLength_Metropolis(D_00395A80[20], y, D_001DC1D8);
        *(UyaQuadword *)D_00249950 = *(UyaQuadword *)(moby + 192);
        vecNormalizeToLength_Metropolis(D_00395A80[40], z, D_001DC1D8);
        *(UyaQuadword *)D_00249960 = *(UyaQuadword *)(moby + 208);
        {
            UyaQuadword b = loadVector((float *)(moby + 224));
            UyaQuadword a = loadVector((float *)(moby + 192));

            __asm__("vadd.xyz %0,%0,%1" : "+j"(a) : "j"(b));
            storeVector(D_00395A80[60], a);
        }
        vecNormalizeToLength_Metropolis(D_00395A80[60], D_00395A80[60], D_001DC1D8);
        vecCross_Metropolis(D_00249970, D_00395A80[60], y);
        {
            register int n __asm__("$3") = 7;
            register unsigned cursor __asm__("$2") = (unsigned)&D_00249990[7];

            for (; n >= 0; --n, cursor -= sizeof(int))
                *(int *)cursor = 0;
        }
        {
            register int n __asm__("$3") = 4;
            register unsigned cursor __asm__("$2") = (unsigned)&D_002499D0[4];

            for (; n >= 0; --n, cursor -= sizeof(short))
                *(short *)cursor = 0;
        }

        D_001DE184 = 1.f;
        func_004C3C30(0);
        p->meter = mode8GetSharedMeterValue_Metropolis();
        __asm__ ("" : "+r"(timers), "+r"(counts));
        *(UyaQuadword *)(moby + 16) = *(UyaQuadword *)(p->owner + 160);
        p->handle = -1;
        p->frame = 0;
        p->duration = 30;
        {
            register int n __asm__("$7") = 3;
            unsigned cursor = (unsigned)&timers[3];

            for (; n >= 0; --n, cursor -= sizeof(short))
                *(short *)cursor = 0;
        }
        {
            register int n __asm__("$3") = 3;
            unsigned cursor = (unsigned)&counts[3];

            for (; n >= 0; --n, cursor -= sizeof(int))
                *(int *)cursor = 0;
        }

        vaSoundMobyPlayFunc_Metropolis(1, 0, moby);
    }
    return moby;
}
