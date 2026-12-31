#include "metropolis_vector.h"

typedef unsigned char u8;
typedef struct {
    int path;
    unsigned short x, y, z;
    short param, track;
    u8 min, max, color[3], tint[3], enabled, fog[3];
    short near, far, pad;
} Trigger;
extern Trigger *D_00248640;
extern int D_0024862C, D_002412A8;
typedef struct { u8 pad[64], tint[4], reserved[112]; int param; } Lighting;
extern Lighting D_001FE1A0;
extern u8 D_002480E4, D_002480E5, D_002480E6;
extern float D_002480E8, D_002480EC, D_002480F0, D_002480F4;
extern float vecLengthSquared_Metropolis(const float *);
extern void mobySetPackedPathColorWord_Metropolis(u8 *, int, int, int, int);
extern void trackStartImmediate_Metropolis(int, int, int);
extern void renderFinishViewportPass_Metropolis(int);

void mobyApplyNearestColorTrigger_Metropolis(u8 *obj)
{
    float pos[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    float best = 1000000;
    int index = -1;
    int i;

    for (i = 0; i < D_0024862C; i++) {
        float dist;

        pos[0] = D_00248640[i].x * 0.25f;
        pos[1] = D_00248640[i].y * 0.25f;
        pos[2] = D_00248640[i].z * 0.25f;
        {
            register UyaQuadword v __asm__("vf2") = loadVector((float *)(obj + 16));
            __asm__("vsub.xyz %0,%0,%1" : "+j"(v) : "j"(loadVector(pos)));
            storeVector(delta, v);
        }
        dist = vecLengthSquared_Metropolis(delta);
        if (dist < best) {
            best = dist;
            index = i;
        }
    }

    /* Keep the first nearest trigger within 20 world units. */
    if (index == -1 || best > 400)
        return;

    mobySetPackedPathColorWord_Metropolis(obj,
        ((D_00248640[index].color[2] << 16) +
         (D_00248640[index].color[1] << 8)) | D_00248640[index].color[0], 0, 0, 0);
    *(int *)(obj + 56) = D_00248640[index].path;

    if (D_002412A8 != 2 && D_00248640[index].enabled) {
        D_001FE1A0.param = D_00248640[index].param;
        D_001FE1A0.tint[0] = D_00248640[index].tint[0];
        D_001FE1A0.tint[1] = D_00248640[index].tint[1];
        D_001FE1A0.tint[2] = D_00248640[index].tint[2];
        D_001FE1A0.tint[3] |= 7;
    }
    if (D_002412A8 != 2)
        trackStartImmediate_Metropolis(D_00248640[index].track, 1, 1024);

    if (D_00248640[index].near < D_00248640[index].far) {
        D_002480E4 = D_00248640[index].fog[0];
        D_002480E5 = D_00248640[index].fog[1];
        D_002480E6 = D_00248640[index].fog[2];
        D_002480E8 = D_00248640[index].near * 1024.0f;
        D_002480EC = D_00248640[index].far * 1024.0f;
        D_002480F0 = D_00248640[index].min;
        D_002480F4 = D_00248640[index].max;
        renderFinishViewportPass_Metropolis(0);
    }
}
