/* shelf-compile-profile: opt_stack */
/* Subsystem: va | Shelf: vaPartType01UpdateFadeTextureFrame */

/* More particle-type updaters, widget flag helpers, font and track selection
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int vaFastDecTimeInt_Metropolis(int *timer);
extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(void *part);
extern unsigned int vaColorLerpFunc_Metropolis(float t, unsigned int a, unsigned int b);
extern void *uiInitEngineState_Metropolis(void);
extern void *uiGetEngineCurrentGroupHandle_Metropolis(void *engine);
extern void *uiFindWidgetByIdInGroup_Metropolis(void *group, int widgetId);
extern void uiWidgetSetPackedFlag_Metropolis(void *widget, int flag, int value);
extern int vaSetLayer_Metropolis(void *group, int layerId, int widgetId);
extern int randomIntRangeInclusive_Metropolis(int lo, int hi);
extern void trackSetPendingSelection_Metropolis(short track, int a);
extern void trackStartImmediate_Metropolis(int track, int a, int b);

extern unsigned char vaEngine_Metropolis[];
extern int g_uiEngineInited;        /* 0x2493d4 */
extern void *g_widgetTypeTag;       /* 0x245df0 */
extern unsigned char *g_partTexFrameTable;  /* 0x292fdc */
extern float g_partFloorHeight;     /* 0x243714 */
extern int g_trackRangeBase;        /* 0x2435b8 */
extern int g_trackRangeCount;       /* 0x2435bc */
extern short g_audioMode;           /* 0x22582e */

#define PART_TYPE      0x00
#define PART_TEXFRAME  0x02
#define PART_COLOR     0x04   /* packed RGBA, alpha in the top byte */
#define PART_HEIGHT    0x0C
#define PART_LIFETIME  0x0A   /* signed short */
#define PART_TIMER_I   0x20   /* int timer, used by type 07 instead of +0x0a */

#define WORLD_SCALE 210000.0f

/* vaPartType07UpdateLifetimeAlphaRise  37 instructions
 * contract : (unsigned char *part) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE NAME IS WRONG -- THE ALPHA FALLS, IT DOES NOT RISE
 *
 * `alpha = (timer * 0x7f) / 6` on a timer that is counting **down**, so the alpha decreases
 * as the particle ages. It is a fade-out over the last six frames, ramping from 127 to 0.
 * Recorded, not renamed.
 *
 * ## IT IS THE ONLY UPDATER THAT TIMES OFF `+0x20` RATHER THAN `+0x0a`
 *
 * And it uses `vaFastDecTimeInt`, not the short variant every other type uses. So this
 * particle type has a 32-bit frame timer in the slot the others use for a float, and the
 * short at `+0x0a` is free for something else.
 *
 * ## The rise is a height integration, not an alpha one
 *
 * `+0xc += +0x24` -- position plus velocity, every frame the particle survives. The `+0x24`
 * slot is a per-particle rate, so these drift at individually assigned speeds.
 *
 * ## The alpha division is by 6 with a `0x7f` numerator, not `0xff`
 *
 * Peak alpha is 127, half opacity. The particle never reaches full.
 */

/* vaPartType01UpdateFadeTextureFrame  37 instructions
 * contract : (unsigned char *part) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE ALPHA USES THE PRE-DECREMENT LIFETIME AND THE TEXTURE FRAME USES THE POST
 *
 * The colour is written *before* `vaFastDecTimeShort` runs and the texture frame *after*, so
 * within one call the two read different values of the same field. Hoisting the decrement to
 * the top -- the natural way to write it -- shifts the fade one frame relative to the
 * animation.
 *
 * ## 27 lifetime frames map to 9 texture frames
 *
 * `alpha = (lifetime * rate) / 0x1b` and `frame = table[(0x1b - lifetime) / 3]`. So the
 * particle lives 27 frames and steps through nine table entries, three frames each, while
 * the alpha ramps continuously over the same span.
 */
void vaPartType01UpdateFadeTextureFrame_Metropolis(unsigned char *part)
{
    *(unsigned int *)(part + PART_COLOR) =
        (*(unsigned int *)(part + PART_COLOR) & 0xFFFFFF)
        | (unsigned int)((*(short *)(part + PART_LIFETIME)
                          * *(int *)(part + PART_TIMER_I)) / 0x1B) << 24;

    if (vaFastDecTimeShort_Metropolis((short *)(part + PART_LIFETIME)) != 0) {
        vaDeletePart_Metropolis(part);
        return;
    }
    part[PART_TEXFRAME] =
        g_partTexFrameTable[(0x1B - *(short *)(part + PART_LIFETIME)) / 3];
}