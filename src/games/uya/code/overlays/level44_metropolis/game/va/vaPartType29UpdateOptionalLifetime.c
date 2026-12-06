/* shelf-compile-profile: opt_stack */
/* Subsystem: va | Shelf: vaPartType29UpdateOptionalLifetime */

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