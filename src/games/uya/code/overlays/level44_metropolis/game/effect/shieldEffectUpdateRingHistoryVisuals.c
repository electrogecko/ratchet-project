// shelf-compile-profile: g16_opt_stack_vu0_ringhistory_ps2eeas_g16
// shelf-hoist-only: D_001DC204 D_001DC1BC D_001DC1B8

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct { // 0xac
    /* 0x00 */ char pad[104];
    /* 0x68 */ unsigned char *data;
    /* 0x6c */ char gap[62];
    /* 0xaa */ short oclass;
} Moby;

extern Vector D_00395F80[5][10];
extern short D_002499D0[5], D_002499E0[5], D_002499F0[5];
extern float D_001DC204, D_00249A14[1];
extern unsigned D_001DC1BC, D_001DC1B8;
extern void func_0044F738(Vector *, int, int, int, float, float, float, unsigned, unsigned, int);

void shieldEffectUpdateRingHistoryVisuals_Metropolis(Moby *moby)
{
    Vector point, delta[10];
    int i, j, k;
    register short *timers __asm__("$18") = D_002499D0;
    register int stride __asm__("$13") = sizeof(D_00395F80[0]);

    /* Preserve the nine segment displacements while moving each ring head. */
    *(UyaQuadword *)point = *(UyaQuadword *)(moby->data + 48);
    for (i = 0; i < 5; i++) {
        if (D_002499D0[i]) {
            for (j = 1; j < 10; j++)
                storeLoadedDifferenceXYZ(delta[j], D_00395F80[i][j], D_00395F80[i][j - 1]);
            {
                register Vector *first __asm__("$6") = (Vector *)((char *)D_00395F80 + i * stride);
                *(UyaQuadword *)first = *(UyaQuadword *)point;
                __asm__ ("" : "+r"(first));
                first[0][3] = 0.04f;
            }
            for (j = 1; j < 10; j++) {
                storeLoadedSumXYZ(D_00395F80[i][j], D_00395F80[i][j - 1], delta[j]);
                D_00395F80[i][j][3] = 0.04f;
            }
            if (D_002499D0[i] > 0)
                D_002499E0[i] = D_001DC204 * ((float)D_002499D0[i] / D_002499F0[i]);
            else
                D_002499E0[i] = 0;
        }
    }

    {
        register short *current __asm__("$16") = timers;

        for (k = 0; k < 5; k++, ++current) {
            if (*current) {
                unsigned second = D_001DC1B8, first = D_001DC1BC;
                register unsigned alpha __asm__("$2") =
                    (unsigned)(int)(D_002499E0[k] * D_00249A14[0]) << 24;
                unsigned color = moby->oclass != 0x1192 ? second : first;

                func_0044F738(D_00395F80[k], 23, 14, 10, 0.0f, 4.0f, 0.0f,
                    alpha | 0x7f7f7f, alpha | color, 1);
            }
        }
    }
}
