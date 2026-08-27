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
void vaPartType07UpdateLifetimeAlphaRise_Metropolis(unsigned char *part)
{
    if (vaFastDecTimeInt_Metropolis((int *)(part + PART_TIMER_I)) != 0) {
        vaDeletePart_Metropolis(part);
        return;
    }
    *(float *)(part + PART_HEIGHT) += *(float *)(part + 0x24);
    if (*(int *)(part + PART_TIMER_I) < 6) {
        *(unsigned int *)(part + PART_COLOR) =
            (*(unsigned int *)(part + PART_COLOR) & 0xFFFFFF)
            | (unsigned int)((*(int *)(part + PART_TIMER_I) * 0x7F) / 6) << 24;
    }
}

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

/* vaPartType34UpdateColorScaleLifetime  41 instructions
 * contract : (unsigned char *part) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Lerps both colour and height by a normalised age.
 *
 * ## THE LERP FACTOR IS `lifetime * rate`, SO THE RATE IS A RECIPROCAL
 *
 * `+0x30` holds `1 / initialLifetime`, giving a factor that falls from 1 to 0 as the
 * particle ages. Storing the reciprocal per particle avoids a divide in the update.
 *
 * ## The colour arguments are passed in the reverse of their memory order
 *
 * `vaColorLerpFunc(t, part[+0x2c], part[+0x28])` -- the later field is the *first* colour.
 * Since the factor runs 1 to 0, the particle starts at `+0x2c` and ends at `+0x28`.
 *
 * ## The height is scaled by 210000.0
 *
 * The same constant `vaPartType7dUpdateColorScaleFloorCull` uses for its floor test, so it is
 * the shared world-unit scale for particle heights, not a per-type magic number.
 */
void vaPartType34UpdateColorScaleLifetime_Metropolis(unsigned char *part)
{
    float t;

    if (vaFastDecTimeShort_Metropolis((short *)(part + PART_LIFETIME)) != 0) {
        vaDeletePart_Metropolis(part);
        return;
    }
    t = (float)(int)*(short *)(part + PART_LIFETIME) * *(float *)(part + 0x30);

    *(unsigned int *)(part + PART_COLOR) =
        vaColorLerpFunc_Metropolis(t, *(unsigned int *)(part + 0x2C),
                                   *(unsigned int *)(part + 0x28));
    *(float *)(part + PART_HEIGHT) =
        ((*(float *)(part + 0x20) - *(float *)(part + 0x24)) * t
         + *(float *)(part + 0x24)) * WORLD_SCALE;
}

/* vaPartType7dUpdateColorScaleFloorCull  41 instructions
 * contract : (unsigned char *part) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## TWO INDEPENDENT DEATH CONDITIONS IN ONE `||`
 *
 * `expired || height < floor * 210000.0`. The floor test is evaluated **even when the timer
 * expired** -- no short circuit in the emitted code, both operands computed -- so the
 * multiply runs on every call including the last.
 *
 * Unlike its siblings this particle rises (`+0xc += +0x20`) and dies by falling below a
 * global floor, so the lifetime is a ceiling rather than the primary limit.
 *
 * ## The colour endpoints are at different offsets than type 34's
 *
 * `+0x28` and `+0x24` here, `+0x2c` and `+0x28` there, with the rate at `+0x2c` rather than
 * `+0x30`. The two types have incompatible pvar layouts despite near-identical bodies.
 */
void vaPartType7dUpdateColorScaleFloorCull_Metropolis(unsigned char *part)
{
    int expired = vaFastDecTimeShort_Metropolis((short *)(part + PART_LIFETIME));

    if (expired != 0
        || *(float *)(part + PART_HEIGHT) < g_partFloorHeight * WORLD_SCALE) {
        vaDeletePart_Metropolis(part);
        return;
    }
    *(unsigned int *)(part + PART_COLOR) = vaColorLerpFunc_Metropolis(
        (float)(int)*(short *)(part + PART_LIFETIME) * *(float *)(part + 0x2C),
        *(unsigned int *)(part + 0x28), *(unsigned int *)(part + 0x24));
    *(float *)(part + PART_HEIGHT) += *(float *)(part + 0x20);
}

/* vaWidgetSetVisible  43 instructions
 * contract : (int widgetId, int visible) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THIS AND `vaWidgetSetLocalFlag40` ARE THE SAME FUNCTION WITH ONE CONSTANT CHANGED
 *
 * Forty-three instructions each, identical but for the flag passed to
 * `uiWidgetSetPackedFlag` -- `1` here, `0x40` there. Two definitions in the source, not one
 * parameterised helper.
 *
 * ## The widget is type-checked through a vtable call before use
 *
 * `widget->vtable[0x10](widget, g_widgetTypeTag)` -- a dynamic-cast style check against a
 * global tag. A widget of the wrong type is treated as not found, so the function returns
 * failure rather than setting a flag on the wrong object.
 *
 * ## The lazy engine init pattern appears a third time
 *
 * Same shape as `vaClearLayerInActiveGroup` and `vaSetLayerInActiveGroup`: default to the
 * static `vaEngine_Metropolis`, replace it with `uiInitEngineState()` when the flag is
 * clear. Three copies of six instructions.
 */
int vaWidgetSetVisible_Metropolis(int widgetId, int visible)
{
    void *engine = vaEngine_Metropolis;
    void *widget;

    if (g_uiEngineInited == 0) {
        engine = uiInitEngineState_Metropolis();
    }
    widget = uiGetEngineCurrentGroupHandle_Metropolis(engine);
    widget = uiFindWidgetByIdInGroup_Metropolis(widget, widgetId);

    if (widget == 0
        || (*(int (**)(void *, void *))(*(unsigned char **)((unsigned char *)widget + 8)
                                        + 0x10))(widget, g_widgetTypeTag) == 0) {
        widget = 0;
    }
    if (widget != 0) {
        uiWidgetSetPackedFlag_Metropolis(widget, 1, visible);
    }
    return widget != 0;
}

/* vaWidgetSetLocalFlag40  43 instructions
 * contract : (int widgetId, int enabled) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * See the note above -- identical to `vaWidgetSetVisible` but for the flag constant.
 */
int vaWidgetSetLocalFlag40_Metropolis(int widgetId, int enabled)
{
    void *engine = vaEngine_Metropolis;
    void *widget;

    if (g_uiEngineInited == 0) {
        engine = uiInitEngineState_Metropolis();
    }
    widget = uiGetEngineCurrentGroupHandle_Metropolis(engine);
    widget = uiFindWidgetByIdInGroup_Metropolis(widget, widgetId);

    if (widget == 0
        || (*(int (**)(void *, void *))(*(unsigned char **)((unsigned char *)widget + 8)
                                        + 0x10))(widget, g_widgetTypeTag) == 0) {
        widget = 0;
    }
    if (widget != 0) {
        uiWidgetSetPackedFlag_Metropolis(widget, 0x40, enabled);
    }
    return widget != 0;
}

/* vaSetLayerInActiveGroup  31 instructions
 * contract : (int layerId, int widgetId) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE RESULT COMES FROM THE CALLEE, NOT FROM THE NULL TEST
 *
 * Unlike `vaClearLayerInActiveGroup`, which returns `group != 0`, this one returns whatever
 * `vaSetLayer` returned -- initialised to 0 and only overwritten when the group exists. Two
 * neighbouring functions with the same shape and different return semantics.
 */
int vaSetLayerInActiveGroup_Metropolis(int layerId, int widgetId)
{
    void *engine = vaEngine_Metropolis;
    void *group;
    int result = 0;

    if (g_uiEngineInited == 0) {
        engine = uiInitEngineState_Metropolis();
    }
    group = uiGetEngineCurrentGroupHandle_Metropolis(engine);
    if (group != 0) {
        result = vaSetLayer_Metropolis(group, layerId, widgetId);
    }
    return result;
}

/* vaFontSet  30 instructions
 * contract : (int fontIndex) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the three word tables are only eight bytes apart, so the index cannot exceed 1
 *            without reading the next table; that bound is not enforced here
 *
 * Installs a font by copying three words out of parallel tables and computing two 64-byte
 * strided pointers.
 *
 * ## THE THREE SOURCE TABLES ARE EIGHT BYTES APART
 *
 * `0x2415d8`, `0x2415e0`, `0x2415e8` indexed by `fontIndex * 4`. With a stride of 8 between
 * table bases, only indices 0 and 1 stay inside their own table -- index 2 reads the first
 * entry of the next one. Either there are exactly two fonts, or the tables are meant to be
 * read as one interleaved array of three-word records and the emitted form is a coincidence.
 *
 * The two glyph tables at `0x3a1100` and `0x3a1180` are 64-byte strided and 128 bytes apart,
 * so those are consistent for two fonts as well.
 */
void vaFontSet_Metropolis(int fontIndex)
{
    *(int *)0x2415C8 = *(int *)(0x2415D8 + fontIndex * 4);
    *(int *)0x2415CC = *(int *)(0x2415E0 + fontIndex * 4);
    *(int *)0x2415D0 = *(int *)(0x2415E8 + fontIndex * 4);
    *(int *)0x2429A0 = fontIndex * 0x40 + 0x3A1100;
    *(int *)0x2429A4 = fontIndex * 0x40 + 0x3A1180;
    *(int *)0x2415F0 = fontIndex;
}

/* vaPlayTrackFunc  24 instructions
 * contract : (int firstTrack, int lastTrack) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Picks a random track from an inclusive range and starts it.
 *
 * ## THE RANGE IS RECORDED BEFORE THE ROLL, AND AS A COUNT NOT A BOUND
 *
 * `g_trackRangeCount = (last - first) + 1` and `g_trackRangeBase = first`. So something later
 * can re-roll within the same range without being told it again -- the globals are the
 * function's real output alongside the track it starts.
 *
 * ## Track ids are doubled on the way out
 *
 * `iVar1 << 1` in both arms. The roll produces a logical track index and the audio system
 * takes a doubled one, so the two id spaces differ by a factor of two throughout.
 *
 * ## Audio mode 4 defers instead of starting
 *
 * `trackSetPendingSelection(track, -1)` versus `trackStartImmediate(track, 1, 0x400)`. The
 * deferred call takes a **short** while the immediate one takes an int, so the doubled id is
 * truncated on the deferred path.
 */
void vaPlayTrackFunc_Metropolis(int firstTrack, int lastTrack)
{
    int track;

    g_trackRangeCount = (lastTrack - firstTrack) + 1;
    g_trackRangeBase = firstTrack;
    track = randomIntRangeInclusive_Metropolis(firstTrack, lastTrack);

    if (g_audioMode == 4) {
        trackSetPendingSelection_Metropolis((short)(track << 1), -1);
    } else {
        trackStartImmediate_Metropolis(track << 1, 1, 0x400);
    }
}
