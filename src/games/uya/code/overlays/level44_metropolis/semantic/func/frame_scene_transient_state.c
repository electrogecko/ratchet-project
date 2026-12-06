/* Small frame/scene transient-state maintenance helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int g_sceneCachedSelection0_Metropolis;                /* 0x240420 */
extern int g_sceneCachedSelection1_Metropolis;                /* 0x1fc4d8 */
extern int g_sceneCachedSelection2_Metropolis;                /* 0x240450 */
extern int g_sceneCachedSelection3_Metropolis;                /* 0x240460 */
extern int g_sceneCachedSelection4_Metropolis;                /* 0x1fc4f0 */

extern int g_frameTransientRender0_Metropolis;                /* 0x248088 */
extern int g_frameTransientRender1_Metropolis;                /* 0x248090 */
extern int g_frameTransientRender2_Metropolis;                /* 0x248094 */
extern int g_frameTransientRender3_Metropolis;                /* 0x24808c */
extern int g_frameTransientRender4_Metropolis;                /* 0x2480b8 */
extern int g_frameTransientRender5_Metropolis;                /* gp D_001dc850 */

extern unsigned char g_timedEffectSlots_Metropolis[];         /* 0x3a18a0 */

/* sceneResetCachedTransitionSelections_Metropolis  12 instructions
 * contract : invalidate all five cached scene-transition selections with -1
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * ## INVALIDATES BOTH RECORD-LOCAL AND STANDALONE SCENE CACHE WORDS
 */
void sceneResetCachedTransitionSelections_Metropolis(void)
{
    g_sceneCachedSelection0_Metropolis = -1;
    g_sceneCachedSelection1_Metropolis = -1;
    g_sceneCachedSelection2_Metropolis = -1;
    g_sceneCachedSelection3_Metropolis = -1;
    g_sceneCachedSelection4_Metropolis = -1;
}

/* frameClearTransientRenderState_Metropolis  12 instructions
 * contract : clear six transient render/frame words
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * ## RESETS THE COMPLETE PER-FRAME TRANSIENT RENDER LATCH SET
 */
void frameClearTransientRenderState_Metropolis(void)
{
    g_frameTransientRender0_Metropolis = 0;
    g_frameTransientRender1_Metropolis = 0;
    g_frameTransientRender2_Metropolis = 0;
    g_frameTransientRender3_Metropolis = 0;
    g_frameTransientRender4_Metropolis = 0;
    g_frameTransientRender5_Metropolis = 0;
}

/* frameTickTimedEffectSlots_Metropolis  26 instructions
 * contract : maintain eight 0x1c-byte active/timer/idle-age records
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : timer values below zero continue decrementing because only zero is inactive
 *
 * ## RESETS ACTIVE AGE, CAPS INACTIVE AGE AT TEN, AND EXPIRES COUNTDOWN OWNERS
 */
void frameTickTimedEffectSlots_Metropolis(void)
{
    int index;

    for (index = 0; index < 8; ++index) {
        unsigned char *slot = g_timedEffectSlots_Metropolis + index * 0x1C;
        int *owner = (int *)(slot + 0x00);
        int *timer = (int *)(slot + 0x08);
        int *idleAge = (int *)(slot + 0x0C);

        if (*owner != 0) {
            *idleAge = 0;
        } else {
            ++*idleAge;
            if (*idleAge >= 11)
                *idleAge = 10;
        }

        if (*timer != 0) {
            --*timer;
            if (*timer == 0)
                *owner = 0;
        }
    }
}
