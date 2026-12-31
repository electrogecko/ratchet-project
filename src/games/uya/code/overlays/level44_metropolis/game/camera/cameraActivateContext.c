// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef unsigned char u8;

typedef struct {
    u8 pad[696];
    float first;
    u8 gap[12];
    float second;
    u8 more[88];
    int ticks;
    u8 tail[312];
} Slot;

extern Slot D_24A040[];
extern u8 D_2540D0[];
extern u8 *g_cameraTargetModeTable;
extern void memCopyBlock16_Metropolis(void *, void *, int);
extern void cameraDispatchModeResetCallback_Metropolis(u8 *);
extern void cameraRefreshPlayerViewMatrices_Metropolis(int);

static inline void startBlend(int player, float duration)
{
    Slot *p = (Slot *)(player * 1120 + (unsigned)D_24A040);
    p->second = duration;
    p->first = duration;
}

void cameraActivateContext_Metropolis(u8 *ctx, int force)
{
    int player = *(int *)(ctx + 148);
    int index = player;
    u8 *slot = (u8 *)&D_24A040[player];
    register u8 *old __asm__("$18") = *(u8 **)(slot + 80);
    int mode = *(short *)(old + 126);
    int type;
    u8 *def;
    u8 *src;
    u8 *dest;
    register u8 *active __asm__("$18");
    float *from;
    float *to;

    if (force || *(int *)(slot + 1112) > 0) mode = 4;
    def = *(u8 **)(g_cameraTargetModeTable + *(short *)(ctx + 132) * 32 + 28);
    type = def ? def[29] : 0;

    if (mode == 4) {
        *(short *)(slot + 672) = 0;
        *(short *)(ctx + 142) = 1;
    } else if (mode == 2 || type == 1 || type == 5) {
        if (type == 1) {
            float duration = *(float *)(ctx + 120);
            slot[675] = 0;
            if (duration > 0.0f) startBlend(index, duration);
            else startBlend(index, 0.018f);
        } else if (type == 5) {
            float duration = *(float *)(ctx + 120);
            slot[675] = 2;
            if (duration > 0.0f) ((Slot *)(index * 1120 + (unsigned)D_24A040))->ticks = (int)duration;
            else ((Slot *)(index * 1120 + (unsigned)D_24A040))->ticks = 40;
        }
        if (!*(short *)(slot + 672)) *(short *)(slot + 672) = 1;
        else *(short *)(slot + 672) = 2;
    } else if (*(short *)(old + 126) == 3 || *(short *)(old + 126) == 5 || type == 3 || type == 6) {
        *(UyaQuadword *)(ctx + 48) = *(UyaQuadword *)(old + 48);
        *(UyaQuadword *)ctx = *(UyaQuadword *)old;
        *(UyaQuadword *)(ctx + 16) = *(UyaQuadword *)(old + 16);
        *(UyaQuadword *)(ctx + 32) = *(UyaQuadword *)(old + 32);
        ctx[125] = 2;
        if (*(short *)(old + 126) == 5 || type == 6) {
            float duration = *(float *)(ctx + 120);
            slot[675] = 0;
            if (duration > 0.0f) startBlend(index, duration);
            else startBlend(index, 0.018f);
        }
    } else {
        *(short *)(ctx + 142) = 1;
    }

    /* Retire the old context and preserve its matrix block. */
    *(short *)(old + 126) = 0;
    old[125] = 0;
    *(short *)(old + 142) = 0;
    *(u8 **)(slot + 84) = old;
    dest = D_2540D0 + index * 1920;
    src = D_2540D0 - 640 + index * 1920;
    memCopyBlock16_Metropolis(dest, src, 640);
    *(u8 **)(*(u8 **)(slot + 84) + 112) = dest;
    *(u8 **)(slot + 80) = ctx;
    *(u8 **)(ctx + 112) = src;
    *(int *)(slot + 1108) = 0;

    /* Reuse the retired context register across both callbacks. */
    active = ctx;
    __asm__ ("" : "+r"(active));
    cameraDispatchModeResetCallback_Metropolis(active);
    cameraRefreshPlayerViewMatrices_Metropolis(player);

    *(UyaQuadword *)slot = *(UyaQuadword *)(active + 48);
    from = (float *)(active + 48);
    to = (float *)(active + 100);
    to[0] = from[0];
    to[1] = from[1];
    to[2] = from[2];
}
