/* Tank child initialization and draw callback
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned int D_2440A0[4];                         /* 0x2440a0 */
extern float D_246D5C;                                  /* 0x246d5c */
extern void gfxDrawWorldSpaceLineEffect_Metropolis(
    float scale, const float *start, const float *direction,
    const unsigned int *colors, int flags);

/* tankChildInit_Metropolis  25 instructions
 * contract : reset the tank child, manipulator vectors, timers, and draw handle
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : pvar +0x160 and all child fields are trusted; retail uses three EE
 *            qword transfers for the two clears and one global vector copy
 *
 * ## CHILD +0X308/+0X30C BOTH START AT 40.0 WHILE +0X310 STARTS ZERO
 */
void tankChildInit_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    unsigned char *child = *(unsigned char **)(pvars + 0x160);
    int component;

    for (component = 0; component < 4; ++component)
        *(unsigned int *)(child + 0x270 + component * 4) = 0;
    *(float *)(child + 0x30C) = 40.0f;
    *(float *)(child + 0x308) = 40.0f;
    *(int *)(child + 0x310) = 0;

    for (component = 0; component < 4; ++component) {
        *(unsigned int *)(pvars + 0x100 + component * 4) =
            D_2440A0[component];
        *(unsigned int *)(pvars + 0x110 + component * 4) = 0;
    }
    *(int *)(pvars + 0x140) = 0;
    *(int *)(pvars + 0x144) = 0;
    *(int *)(pvars + 0x148) = 0;
    *(float *)(pvars + 0x14C) = D_246D5C;
    *(int *)(pvars + 0x150) = 0;
    *(int *)(pvars + 0x154) = 0;
    *(int *)(pvars + 0x158) = 0;
    *(int *)(pvars + 0x15C) = 0;
    *(int *)(pvars + 0x168) = 0;
    *(int *)(pvars + 0x164) = 0;
}

/* tankDrawCallback_Metropolis  15 instructions
 * contract : draw the live pvar line effect from +0x120 along +0x130
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the +0x164 word is only an enable gate and is not passed onward
 *
 * ## THE DRAW USES SCALE ONE, NULL COLORS, AND EFFECT-FLAG ONE
 */
void tankDrawCallback_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;

    if (*(int *)(pvars + 0x164) != 0) {
        gfxDrawWorldSpaceLineEffect_Metropolis(
            1.0f, (const float *)(pvars + 0x120),
            (const float *)(pvars + 0x130), 0, 1);
    }
}
