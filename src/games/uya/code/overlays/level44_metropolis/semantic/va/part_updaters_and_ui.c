/* Particle-type update callbacks, UI string/popup helpers, frame containers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(void *part);
extern void mobyDecrementPackedTimerByte_Metropolis(void *packed, int amount);
extern int uiMsgFindEntryIndex_Metropolis(int id);
extern void guiTextWidgetCopyString_Metropolis(void *widget, void *a, void *b, void *c);
extern int vaAddFrameToContainer_Metropolis(int containerId, int childId);
extern void *uiInitEngineState_Metropolis(void);
extern void *uiGetEngineCurrentGroupHandle_Metropolis(void *engine);
extern void vaClearLayer_Metropolis(void *group, int layerId);

extern int g_partColorDecayRate;        /* 0x2436b8 */
extern char *g_uiMsgTable;              /* 0x248340 */
extern char s_Paradox_ERR[];            /* 0x242c38 */
extern void *g_popupRootWidget;         /* 0x242bd0 */
extern void *vaRegisteredDrawRoutine_FuncList_Metropolis[64];
extern void *vaRegisteredDrawRoutine_MobyList_Metropolis[64];
extern int renderRegisteredDrawRoutineCount_Metropolis;
extern unsigned char vaEngine_Metropolis[];
extern int g_uiEngineInited;            /* 0x2493d4 */

#define PART_COLOR    0x04   /* packed RGBA; alpha in the top byte */
#define PART_LIFETIME 0x0A   /* signed short */
#define PART_USERDATA 0x30
#define PART_VTABLE   0x34

#define POPUP_WIDGET_OFFSET 0x1FCA8
#define UI_MSG_ENTRY_SIZE   0x10
#define MAX_DRAW_ROUTINES   0x40

/* vaPartType21UpdateLifetime  14 instructions
 * contract : (unsigned char *part) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The simplest of the family: tick the lifetime, delete on any non-zero result.
 *
 * ## "ANY NON-ZERO" MERGES TWO DIFFERENT OUTCOMES
 *
 * `vaFastDecTimeShort` returns 1 for "was already zero" and 2 for "expired now". Testing
 * `!= 0` deletes on both, so a particle created with a zero lifetime dies on its first
 * update rather than living one frame. Every updater in this file makes the same choice.
 */
void vaPartType21UpdateLifetime_Metropolis(unsigned char *part)
{
    if (vaFastDecTimeShort_Metropolis((short *)(part + PART_LIFETIME)) != 0) {
        vaDeletePart_Metropolis(part);
    }
}

/* vaPartType4cUpdateColorLifetime  17 instructions
 * contract : (unsigned char *part) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The same, preceded by a colour decay. The decay runs **before** the lifetime tick and is
 * not guarded by it, so the last frame of a particle's life still fades it -- and then it is
 * deleted, so that fade is never drawn.
 */
void vaPartType4cUpdateColorLifetime_Metropolis(unsigned char *part)
{
    mobyDecrementPackedTimerByte_Metropolis(part + PART_COLOR, g_partColorDecayRate);
    if (vaFastDecTimeShort_Metropolis((short *)(part + PART_LIFETIME)) != 0) {
        vaDeletePart_Metropolis(part);
    }
}

/* vaPartType29UpdateOptionalLifetime  18 instructions
 * contract : (unsigned char *part) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## -1 MEANS "IMMORTAL", AND IT IS CHECKED BEFORE THE TICK
 *
 * A lifetime of `-1` skips the decrement entirely, so the sentinel is preserved rather than
 * counting down through it. The three other updaters in this file do not check, which means
 * a `-1` lifetime handed to them counts down from -1 and `pmaxw` inside
 * `vaFastDecTimeShort` heals it to 0 on the first call -- deleting the particle immediately.
 *
 * So the sentinel only works with this updater. That is worth knowing before reassigning a
 * particle's type.
 */
void vaPartType29UpdateOptionalLifetime_Metropolis(unsigned char *part)
{
    if (*(short *)(part + PART_LIFETIME) == -1) {
        return;
    }
    if (vaFastDecTimeShort_Metropolis((short *)(part + PART_LIFETIME)) != 0) {
        vaDeletePart_Metropolis(part);
    }
}

/* vaPartType46UpdateFadeAlpha  24 instructions
 * contract : (unsigned char *part) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE DECREMENT IS WRITTEN AND THEN OVERWRITTEN ON THE PATH THAT MATTERS
 *
 *     sVar1 = lifetime;
 *     lifetime = sVar1 - 1;          -- stored
 *     if (sVar1 == 1) {
 *         lifetime = 2;              -- overwritten
 *         color -= 0x1000000;
 *     }
 *
 * When the counter reaches 1 the store of 0 is dead. The counter is reset to **2**, not 1,
 * so the fade steps every two frames and the reset value never equals the trigger value --
 * which is what stops it firing twice in a row.
 *
 * ## It does not use `vaFastDecTimeShort`, unlike the rest of the family
 *
 * Open-coded decrement, no `pmaxw`, no three-valued return. So this one is ordinary compiled
 * C where its siblings call into hand-written assembly.
 *
 * ## Deletion is driven by the alpha byte, not the timer
 *
 * `(color & 0xff000000) == 0`. The timer only paces the fade; the particle dies when alpha
 * underflows to zero. Subtracting `0x1000000` from a colour whose alpha is already 0 would
 * borrow into the blue channel, but the delete check runs every frame, so it cannot happen.
 */
void vaPartType46UpdateFadeAlpha_Metropolis(unsigned char *part)
{
    short lifetime = *(short *)(part + PART_LIFETIME);

    *(short *)(part + PART_LIFETIME) = lifetime - 1;
    if (lifetime == 1) {
        *(short *)(part + PART_LIFETIME) = 2;
        *(int *)(part + PART_COLOR) -= 0x1000000;
    }
    if ((*(unsigned int *)(part + PART_COLOR) & 0xFF000000) == 0) {
        vaDeletePart_Metropolis(part);
    }
}

/* vaPartType78UpdateCallback  24 instructions
 * contract : (unsigned char *part) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE GUARD IS AN ADDRESS THAT CANNOT BE NULL
 *
 * `if ((int)part + 0x30 != 0)` -- the address of a field inside the particle, tested against
 * zero. It is only false if `part` is exactly `-0x30`. The whole body is inside it, so the
 * compare and branch are emitted and never taken.
 *
 * Presumably the source read `part->userData != 0` and the `&` was lost, or a struct field
 * became an inline array. Either way it must be reproduced.
 *
 * ## The callback is invoked when the timer has NOT expired
 *
 * `if (tick == 0) callback(...) else delete` -- inverted relative to the rest of the family,
 * which delete on non-zero and do nothing otherwise. Here the non-expired case does the work.
 *
 * The callback comes from slot `0x14` of a vtable the particle carries at `+0x34`, and it is
 * handed the particle and the address of its own user-data field.
 */
void vaPartType78UpdateCallback_Metropolis(unsigned char *part)
{
    if ((int)(part + PART_USERDATA) == 0) {
        return;
    }
    if (vaFastDecTimeShort_Metropolis((short *)(part + PART_LIFETIME)) == 0) {
        (*(void (**)(void *, void *))(*(unsigned char **)(part + PART_VTABLE) + 0x14))(
            part, part + PART_USERDATA);
    } else {
        vaDeletePart_Metropolis(part);
    }
}

/* vaUiMsgStringFunc  15 instructions
 * contract : (int msgId) -> char *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE FALLBACK IS A VISIBLE ERROR STRING, NOT NULL
 *
 * A lookup miss returns `"Paradox_ERR"` from `0x242c38`. So a bad message id renders as text
 * on screen rather than crashing or blanking -- which is why every caller can dereference the
 * result unchecked.
 *
 * The fallback pointer is materialised **before** the bounds test and overwritten on success,
 * so the common path pays for it.
 */
char *vaUiMsgStringFunc_Metropolis(int msgId)
{
    int index = uiMsgFindEntryIndex_Metropolis(msgId);
    char *text = s_Paradox_ERR;

    if (index >= 0) {
        text = *(char **)(g_uiMsgTable + index * UI_MSG_ENTRY_SIZE);
    }
    return text;
}

/* vaUIShowPopup  16 instructions
 * contract : (void *a, void *b, void *text) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the three parameters are forwarded in a different order than they arrive;
 *            the reordering is exact but their meanings are not established here
 *
 * A null root widget makes the call a no-op, silently. The widget it writes to is a fixed
 * `0x1fca8` bytes into the root -- a hard-coded offset into a UI tree, not a lookup.
 *
 * ## The arguments are permuted on the way through
 *
 * `(a, b, text)` becomes `(widget, text, a, b)`. The third parameter is promoted to second
 * position, so a caller reading this as a straight forward is wrong.
 */
void vaUIShowPopup_Metropolis(void *a, void *b, void *text)
{
    if (g_popupRootWidget == 0) {
        return;
    }
    guiTextWidgetCopyString_Metropolis(
        (unsigned char *)g_popupRootWidget + POPUP_WIDGET_OFFSET, text, a, b);
}

/* vaRegisterDrawFunction  20 instructions
 * contract : (void *func, void *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Appends to two parallel 64-entry arrays sharing one count.
 *
 * ## THE COUNT IS INCREMENTED BETWEEN COMPUTING THE SLOTS AND WRITING THEM
 *
 * Both destination pointers are formed from the old count, then the count is bumped, then
 * the two stores run. Correct, but it means the increment sits in the middle of the sequence
 * rather than at either end, and it cannot be moved without changing the emitted order.
 *
 * ## A full table is a silent no-op
 *
 * `if (count < 0x40)` with no else. The 65th registration is dropped without a diagnostic.
 */
void vaRegisterDrawFunction_Metropolis(void *func, void *moby)
{
    void **mobySlot;
    void **funcSlot;

    if (renderRegisteredDrawRoutineCount_Metropolis >= MAX_DRAW_ROUTINES) {
        return;
    }
    mobySlot = &vaRegisteredDrawRoutine_MobyList_Metropolis[
        renderRegisteredDrawRoutineCount_Metropolis];
    funcSlot = &vaRegisteredDrawRoutine_FuncList_Metropolis[
        renderRegisteredDrawRoutineCount_Metropolis];
    renderRegisteredDrawRoutineCount_Metropolis++;
    *funcSlot = func;
    *mobySlot = moby;
}

/* vaAddTwoFramesToContainer  20 instructions
 * contract : (int containerId, int childId0, int childId1) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## BOTH CALLS ALWAYS RUN -- THIS IS NOT `a && b`
 *
 * The two results are stored and combined *after* both calls return. Writing it as
 * `return add(c, a) && add(c, b);` would short-circuit and skip the second add whenever the
 * first failed, which changes behaviour, not just bytes.
 *
 * The three-child variant below does the same with three.
 */
int vaAddTwoFramesToContainer_Metropolis(int containerId, int childId0, int childId1)
{
    int ok0 = vaAddFrameToContainer_Metropolis(containerId, childId0);
    int ok1 = vaAddFrameToContainer_Metropolis(containerId, childId1);

    return ok0 != 0 && ok1 != 0;
}

/* vaAddThreeFramesToContainer  25 instructions
 * contract : (int containerId, int childId0, int childId1, int childId2) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * See the note above -- all three adds run unconditionally.
 */
int vaAddThreeFramesToContainer_Metropolis(int containerId, int childId0, int childId1,
                                           int childId2)
{
    int ok0 = vaAddFrameToContainer_Metropolis(containerId, childId0);
    int ok1 = vaAddFrameToContainer_Metropolis(containerId, childId1);
    int ok2 = vaAddFrameToContainer_Metropolis(containerId, childId2);

    return (ok0 != 0 && ok1 != 0) && ok2 != 0;
}

/* vaClearLayerInActiveGroup  27 instructions
 * contract : (int layerId) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE ENGINE POINTER IS CHOSEN BY A FLAG, NOT BY A NULL TEST
 *
 * `g_uiEngineInited == 0` selects the return of `uiInitEngineState()`; otherwise the static
 * `vaEngine_Metropolis` is used directly. So the lazy init returns the same object the
 * static symbol names, and the flag is what distinguishes them -- reading the static without
 * checking the flag gets uninitialised memory.
 *
 * The default is materialised before the test and overwritten on the init path.
 */
int vaClearLayerInActiveGroup_Metropolis(int layerId)
{
    void *engine = vaEngine_Metropolis;
    void *group;

    if (g_uiEngineInited == 0) {
        engine = uiInitEngineState_Metropolis();
    }
    group = uiGetEngineCurrentGroupHandle_Metropolis(engine);
    if (group != 0) {
        vaClearLayer_Metropolis(group, layerId);
    }
    return group != 0;
}
