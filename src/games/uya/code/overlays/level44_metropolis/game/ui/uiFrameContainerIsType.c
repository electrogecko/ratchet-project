/* shelf-compile-profile: opt_stack */
/* Subsystem: ui | Shelf: uiFrameContainerIsType */

#include "uya_overlay_types.h"
extern int g_uiRectangleWidgetTypeTag_Metropolis; /* 0x245e50; initialized to 5 */
extern int g_uiFrameWidgetTypeTag_Metropolis;     /* 0x245e80; initialized to 4 */
extern int g_uiAnimWidgetTypeTag_Metropolis;      /* 0x245f10; initialized to 6 */
extern int uiWidgetIsBaseTypeOrDefault_Metropolis(void *widget, int typeTag);

/* uiFrameContainerIsType_Metropolis  12 instructions
 * proposed : uiFrameContainerIsType  == uiFrameContainerIsType_Metropolis 0x4dbf78
 * contract : (void *widget, int typeTag) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : recognizes immediate tag 7, otherwise delegates to the generic widget predicate
 */
int uiFrameContainerIsType_Metropolis(void *widget, int typeTag)
{
    if (typeTag == 7) {
        return 1;
    }
    return uiWidgetIsBaseTypeOrDefault_Metropolis(widget, typeTag);
}

