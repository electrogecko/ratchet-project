// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef unsigned char u8;

extern float g_playerCameraBlocks[];
extern void effect109fInitRuntimeState_Metropolis(u8 *);
extern void mobyGetColorRgb_Metropolis(u8 *, int *, int *, int *);
extern float vecDistanceSquared_Metropolis(float *, float *);
extern void mobyRefreshEffectFacingVector_Metropolis(u8 *);
extern void mobySetColorRgb_Metropolis(u8 *, int, int, int);
extern void mobyGetJointWorldPosition_Metropolis(u8 *, int, u8 *);
extern void matrixFromEuler3x3_Metropolis(u8 *, u8 *);
extern void effect109fApplyDamageAndMotion_Metropolis(u8 *, u8 *, int, int, int);
extern void effect109fProcessActorEvents_Metropolis(int, u8 *);
#define LINK (*(u8 **)(data + 624))

int effect109fUpdateLinkedVisualsAndEvents_Metropolis(u8 *obj, int events)
{
    u8 *data = *(u8 **)(obj + 104);
    int r, g, b;
    if (obj[32] == 0) {
        effect109fInitRuntimeState_Metropolis(obj);
        {
            register UyaQuadword position __asm__("$3") = *(UyaQuadword *)(obj + 16);
            *(UyaQuadword *)(data + 848) = position;
        }
    }
    mobyGetColorRgb_Metropolis(obj, &r, &g, &b);
    if (data && LINK) {
        if (obj[49] && vecDistanceSquared_Metropolis(g_playerCameraBlocks, (float *)(obj + 16)) < 256.0f) {
            mobyRefreshEffectFacingVector_Metropolis(obj);
            obj[111] = 15;
        }
        if (LINK[49] && vecDistanceSquared_Metropolis(g_playerCameraBlocks, (float *)(LINK + 16)) < 256.0f) {
            mobyRefreshEffectFacingVector_Metropolis(LINK);
            LINK[111] = 15;
        }
        /* Copy the parent color and anchor the linked object to joint zero. */
        mobySetColorRgb_Metropolis(LINK, r, g, b);
        mobyGetJointWorldPosition_Metropolis(obj, 0, LINK + 16);
        *(float *)(LINK + 240) = *(float *)(obj + 240);
        *(float *)(LINK + 244) = *(float *)(obj + 244);
        matrixFromEuler3x3_Metropolis(LINK + 192, LINK + 240);
    }
    effect109fApplyDamageAndMotion_Metropolis(obj, data + 352, events, 0, 0);
    effect109fProcessActorEvents_Metropolis(events, obj);
    return 0;
}
