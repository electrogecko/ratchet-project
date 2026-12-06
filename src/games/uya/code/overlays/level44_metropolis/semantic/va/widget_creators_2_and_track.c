/* Composite widget creators (3c, 3d2d, text area) and music track control
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int uiEnsureWidget3c_Metropolis(int widgetId);
extern int uiEnsureFrameWidget48_Metropolis(int widgetId);
extern int uiEnsureWidget38_Metropolis(int widgetId);
extern void *levelGetTextureProviderBase_Metropolis(void);
extern int vaWidgetSetPosition_Metropolis(int widgetId, float x, float y);
extern int vaWidgetSetScale_Metropolis(int widgetId, float sx, float sy);
extern int vaWidgetSetColor_Metropolis(int widgetId, unsigned int color);
extern int vaWidgetSetText_Metropolis(int widgetId, void *text);
extern int vaWidgetSetTextScale_Metropolis(int widgetId, float scale);
extern int vaWidgetSetFrameId_Metropolis(int widgetId, float a, float b);
extern int vaWidgetSetFrameTexture_Metropolis(int widgetId, void *provider, int frameId);
extern int vaWidgetSetFrameTextureHandle_Metropolis(int widgetId, float handleValue);

extern void trackHalt_Metropolis(void);          /* 0x194760 */
extern void trackFlush_Metropolis(void);         /* 0x194820 */
extern int trackDrainStep_Metropolis(void);      /* 0x193680 */
extern void trackReleaseOne_Metropolis(int a);   /* 0x139e08 */
extern void trackFinishHalt_Metropolis(int a);   /* 0x194a38 */
extern void trackBeginStream_Metropolis(int addr, int a, int b, int c, void *resume);

extern int g_trackDrainBudget;   /* 0x248800 */
extern int g_trackHaltFlag;      /* 0x243588 */
extern int g_trackTableBase;     /* 0x1f8584 */
extern int g_trackTable[];       /* 0x1f8588, 8-byte entries */

/* vaCreateWidget3c  58 instructions
 * contract : (int widgetId, unsigned int color,
 *             float x, float y, float sx, float sy, float a, float b) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## SIX FLOATS IN `$f12`..`$f17`, DISPATCHED IN PAIRS
 *
 * The prologue saves all six into `$f20`..`$f25` and then feeds them to three two-float
 * setters: `SetPosition($f12,$f13)`, `SetScale($f14,$f15)`, `SetFrameId($f16,$f17)`.
 *
 * This is the function that establishes how far the FP argument registers extend. Ghidra
 * declares `(float x, float scale, int widgetId, uint color)` and drops four of the six,
 * which is what made several callers elsewhere look as though they under-supplied arguments.
 *
 * ## All five calls run before the results are combined
 *
 * The usual no-short-circuit shape for this layer.
 */
int vaCreateWidget3c_Metropolis(int widgetId, unsigned int color, float x, float y,
                                float sx, float sy, float a, float b)
{
    int ensured = uiEnsureWidget3c_Metropolis(widgetId);
    int posOk = vaWidgetSetPosition_Metropolis(widgetId, x, y);
    int colorOk = vaWidgetSetColor_Metropolis(widgetId, color);
    int scaleOk = vaWidgetSetScale_Metropolis(widgetId, sx, sy);
    int frameOk = vaWidgetSetFrameId_Metropolis(widgetId, a, b);

    return (((ensured && posOk != 0) && colorOk != 0) && scaleOk != 0) && frameOk;
}

/* vaCreateWidget3d2d  62 instructions
 * contract : (int widgetId, int frameId, unsigned int color,
 *             float x, float y, float sx, float sy, float handleValue) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE TEXTURE PROVIDER IS FETCHED, NOT PASSED
 *
 * `levelGetTextureProviderBase()` is called between the ensure and the frame-texture set, so
 * the widget is always bound to the *current level's* provider. A caller cannot supply one.
 *
 * ## The ensure result is folded in the same late way as `vaCreateWidgetText`
 *
 * `vaWidgetSetFrameTexture` runs first and `if (!ensured) applied = false` suppresses only
 * the result. Five calls, all unconditional, combined with bitwise `&`.
 */
int vaCreateWidget3d2d_Metropolis(int widgetId, int frameId, unsigned int color, float x,
                                  float y, float sx, float sy, float handleValue)
{
    int ensured = uiEnsureFrameWidget48_Metropolis(widgetId);
    void *provider = levelGetTextureProviderBase_Metropolis();
    int applied = vaWidgetSetFrameTexture_Metropolis(widgetId, provider, frameId);
    int colorOk;
    int scaleOk;
    int posOk;
    int handleOk;

    if (!ensured) {
        applied = 0;
    }
    colorOk = vaWidgetSetColor_Metropolis(widgetId, color);
    scaleOk = vaWidgetSetScale_Metropolis(widgetId, sx, sy);
    posOk = vaWidgetSetPosition_Metropolis(widgetId, x, y);
    handleOk = vaWidgetSetFrameTextureHandle_Metropolis(widgetId, handleValue);

    return applied & (colorOk != 0) & (scaleOk != 0) & (posOk != 0) & handleOk;
}

/* vaCreateWidgetTextArea  62 instructions
 * contract : (int widgetId, void *text, unsigned int color,
 *             float x, float y, float sx, float sy, float textScale) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## IT SETS BOTH A SCALE AND A TEXT SCALE
 *
 * `vaWidgetSetScale` takes two floats and `vaWidgetSetTextScale` one -- so a text area has an
 * independent glyph scale on top of its widget scale. `vaCreateWidgetText` sets only the
 * former, which is the difference between the two creators beyond the ensure call.
 *
 * ## Six calls, `&&` this time rather than bitwise `&`
 *
 * The results are chained with `&&` in the emitted comparison sequence, but every call still
 * precedes the chain -- so the distinction is in how the booleans are folded, not in whether
 * the calls happen.
 */
int vaCreateWidgetTextArea_Metropolis(int widgetId, void *text, unsigned int color, float x,
                                      float y, float sx, float sy, float textScale)
{
    int ensured = uiEnsureWidget38_Metropolis(widgetId);
    int posOk = vaWidgetSetPosition_Metropolis(widgetId, x, y);
    int colorOk = vaWidgetSetColor_Metropolis(widgetId, color);
    int scaleOk = vaWidgetSetScale_Metropolis(widgetId, sx, sy);
    int textOk = vaWidgetSetText_Metropolis(widgetId, text);
    int textScaleOk = vaWidgetSetTextScale_Metropolis(widgetId, textScale);

    return ((((ensured && posOk != 0) && colorOk != 0) && scaleOk != 0) && textOk)
           && textScaleOk != 0;
}

/* vaStopTrackFunc  52 instructions
 * contract : (void) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : five of the six callees are outside the overlay's symbol table and are named
 *            here by address only
 *
 * Halts music playback and resets fourteen audio globals.
 *
 * ## THE DRAIN LOOP USES A GLOBAL AS ITS COUNTER AND TESTS THE PRE-DECREMENT VALUE
 *
 *     g_trackDrainBudget = 0xb4;               -- 180
 *     i = g_trackDrainBudget;
 *     do {
 *         g_trackDrainBudget = i;
 *         if (!trackDrainStep()) break;
 *         trackReleaseOne(0);
 *         i = g_trackDrainBudget - 1;
 *     } while (g_trackDrainBudget != 0);
 *
 * The `while` reads the value stored at the *top* of the current iteration, not the
 * decremented one, so the loop runs 181 times at most rather than 180. The budget is a global
 * so that the drain callee can see -- or shorten -- the remaining allowance.
 *
 * ## A halt flag brackets the whole function
 *
 * `g_trackHaltFlag = 1` first and `= 0` last, so anything running concurrently can tell a
 * stop is in progress. It is set before the two halt calls and cleared after every global has
 * been reset.
 *
 * ## One global is conditionally preserved across the reset
 *
 * `if (_DAT_0022581c != -1) _DAT_00225828 = _DAT_0022581c;` -- the current track is copied to
 * a "last track" slot only when it is valid, and `0x22581c` is then set to `0xffff`, not to
 * `-1`. Two different "invalid" encodings for one field.
 *
 * ## Fourteen globals cleared in three interleaved groups
 *
 * `0x225854`/`56`/`4c`, `0x22587c`/`7e`/`74`, `0x2258a4`/`a6`/`9c` -- three blocks of three at
 * a stride of 0x28, written in a fixed non-ascending order. Voices, presumably.
 */
void vaStopTrackFunc_Metropolis(void)
{
    int i;

    g_trackHaltFlag = 1;
    g_trackDrainBudget = 0xB4;
    trackHalt_Metropolis();
    trackFlush_Metropolis();

    i = g_trackDrainBudget;
    do {
        g_trackDrainBudget = i;
        if (trackDrainStep_Metropolis() == 0) {
            break;
        }
        trackReleaseOne_Metropolis(0);
        i = g_trackDrainBudget - 1;
    } while (g_trackDrainBudget != 0);

    trackFinishHalt_Metropolis(1);

    *(short *)0x22582E = 0;
    *(short *)0x22582C = 0;
    *(int *)0x225824 = 0;
    if (*(short *)0x22581C != -1) {
        *(short *)0x225828 = *(short *)0x22581C;
    }
    *(unsigned short *)0x22581E = 0xFFFF;
    *(short *)0x225856 = 0;
    *(short *)0x225854 = 0;
    *(int *)0x22584C = 0;
    *(short *)0x22587E = 0;
    *(short *)0x22587C = 0;
    *(int *)0x225874 = 0;
    *(short *)0x2258A6 = 0;
    *(short *)0x2258A4 = 0;
    *(int *)0x22589C = 0;
    *(int *)0x22580C = 0;
    *(unsigned short *)0x22581C = 0xFFFF;
    g_trackHaltFlag = 0;
}

/* vaTransitionTrackFunc  57 instructions
 * contract : (short a, int trackIndex, short c, short d) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Starts a cross-faded track, declining if one is already in flight.
 *
 * ## THE GUARD AND THE CLAIM USE THE SAME GLOBAL WITH DIFFERENT VALUES
 *
 * Entry requires `0x22589c == 0`; success sets it to `-1`. So the field is a tri-state --
 * zero for idle, `-1` for transitioning, and `vaStopTrackFunc` clears it back to zero as part
 * of its fourteen-global reset.
 *
 * ## The track table is indexed by 8 but only the first word is read
 *
 * `*(int *)(index * 8 + 0x1f8588)` -- a null entry declines. The stream address is that value
 * **plus** a separate base at `0x1f8584`, i.e. the word immediately before the table, so the
 * table stores offsets and the base sits in front of it.
 *
 * ## The fade parameters are literals: 10 and 48000
 *
 * Written into `0x2258b0`/`0x2258b4` before anything else. 48000 is a sample rate, so the
 * pair is presumably a duration in some unit and the rate to run it at.
 *
 * ## The resume callback is a label inside another function
 *
 * `&LAB_00487a08` -- not a symbol boundary, the same shape as the code address
 * `vaEnterNetworkedGameplaySystems` stores into `0x240770`.
 */
int vaTransitionTrackFunc_Metropolis(short a, int trackIndex, short c, short d)
{
    int offset;

    if (*(int *)0x22589C != 0) {
        return 0;
    }
    offset = g_trackTable[trackIndex * 2];
    if (offset == 0) {
        return 0;
    }

    *(int *)0x2258B0 = 10;
    *(int *)0x2258B4 = 48000;
    *(int *)0x22589C = -1;
    *(int *)0x2258AC = 1;
    *(short *)0x2258A6 = 1;
    *(short *)0x2258A0 = a;
    *(short *)0x2258A2 = d;
    *(short *)0x2258A4 = c;

    trackBeginStream_Metropolis(offset + g_trackTableBase, 0, 0, 0, (void *)0x487A08);
    return 1;
}
