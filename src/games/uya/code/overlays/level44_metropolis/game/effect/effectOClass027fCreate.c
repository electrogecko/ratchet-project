// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef unsigned short u16;
extern u8 *vaMobyCreateFunc_Metropolis(int, int);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(u8 *);
extern void mobyCopyCurrentPlayerMobyLightState_Metropolis(u8 *);

u8 *effectOClass027fCreate_Metropolis(u8 *config, float *position, int owner, float *overrideVector)
{
    u8 *obj = vaMobyCreateFunc_Metropolis(639, 128);

    if (obj) {
        u8 *p;

        obj[48] = 255;
        obj[49] = 1;
        *(u16 *)(obj + 52) |= 1;
        obj[32] = 0;
        obj[188] = 0;
        p = *(u8 **)(obj + 104);
        *(UyaQuadword *)(obj + 16) = *(UyaQuadword *)position;
        if (overrideVector)
            *(UyaQuadword *)p = *(UyaQuadword *)overrideVector;
        else
            *(UyaQuadword *)p = *(UyaQuadword *)config;
        *(int *)(p + 32) = owner;
        *(u16 *)(obj + 50) = config[60];

        /* Each group carries a byte and a halfword in the trailing arrays. */
        p[36] = config[16];
        p[37] = config[17];
        p[38] = config[18];
        p[39] = config[19];
        p[40] = config[20];
        p[41] = config[21];
        p[104] = config[61];
        *(u16 *)(p + 108) = *(u16 *)(config + 64);

        p[42] = config[22];
        p[43] = config[23];
        p[44] = config[24];
        p[45] = config[25];
        p[46] = config[26];
        p[105] = config[62];
        *(u16 *)(p + 110) = *(u16 *)(config + 66);

        p[47] = config[27];
        p[48] = config[28];
        p[49] = config[29];
        p[50] = config[30];
        p[51] = config[31];
        p[106] = config[63];
        *(u16 *)(p + 112) = *(u16 *)(config + 68);

        *(float *)(p + 52) = *(float *)(config + 32);
        *(float *)(p + 56) = *(float *)(config + 36);
        *(float *)(p + 60) = *(float *)(config + 40);
        *(float *)(p + 64) = *(float *)(config + 44);
        *(float *)(p + 68) = *(float *)(config + 48);
        p[107] = config[72];
        *(u16 *)(p + 114) = *(u16 *)(config + 70);

        *(int *)(p + 72) = *(int *)(config + 52);
        *(int *)(p + 76) = *(int *)(config + 56);
        p[28] = config[73];
        *(int *)(p + 100) = -1;
        mobyRefreshTransformBoundsAndGrid_Metropolis(obj);
        mobyCopyCurrentPlayerMobyLightState_Metropolis(obj);
    }
    return obj;
}
