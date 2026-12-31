// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef unsigned char u8;
extern u8 D_0024A040[][1120];
extern u8 D_00249FC0[];
extern float D_00259A30[];
extern int *D_002412A0;
extern float vaFastSinf_Metropolis(float);
extern float vaFastCosf_Metropolis(float);
extern void memCopyBlock16_Metropolis(void *, void *, int);

void cameraBuildViewMatrixForSlot_Metropolis(int player)
{
    u8 *slot;

    if (*D_002412A0 >= 2) {
        u8 *view = D_0024A040[player];
        if (view[1081] == 1) {
            float angle = *(float *)(view + 1064) * 0.5f;
            float sine = vaFastSinf_Metropolis(angle);
            D_00259A30[0] = sine / vaFastCosf_Metropolis(angle);
        } else {
            D_00259A30[0] = 0.62f;
        }
    }

    /* Transpose the basis, negating the second and third input axes. */
    slot = D_0024A040[player];

    *(float *)(slot + 944) = -*(float *)(slot + 912);
    *(float *)(slot + 960) = -*(float *)(slot + 916);
    *(float *)(slot + 976) = -*(float *)(slot + 920);
    *(float *)(slot + 948) = -*(float *)(slot + 928);
    *(float *)(slot + 964) = -*(float *)(slot + 932);
    *(float *)(slot + 980) = -*(float *)(slot + 936);
    *(float *)(slot + 952) = *(float *)(slot + 896);
    *(float *)(slot + 968) = *(float *)(slot + 900);
    *(float *)(slot + 984) = *(float *)(slot + 904);

    *(UyaQuadword *)(slot + 992) = *(UyaQuadword *)slot;
    *(UyaQuadword *)D_00249FC0 = *(UyaQuadword *)slot;
    *(UyaQuadword *)(D_00249FC0 + 16) = *(UyaQuadword *)(D_0024A040[player] + 16);
    memCopyBlock16_Metropolis(D_00249FC0 + 32, D_0024A040[player] + 896, 48);
}
