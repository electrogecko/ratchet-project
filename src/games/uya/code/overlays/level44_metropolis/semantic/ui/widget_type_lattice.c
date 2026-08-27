/* Derived widget runtime type predicates (Task 17, semantic reconstruction -- not linked). */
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

/* uiRectangleWidgetIsType_Metropolis  11 instructions
 * proposed : uiRectangleWidgetIsType  == uiRectangleWidgetIsType_Metropolis 0x4dc018
 * contract : (void *widget, int typeTag) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : compares against the mutable word at 0x245e50 (retail value 5), then falls back
 *            to the generic widget predicate
 */
int uiRectangleWidgetIsType_Metropolis(void *widget, int typeTag)
{
    if (typeTag == g_uiRectangleWidgetTypeTag_Metropolis) {
        return 1;
    }
    return uiWidgetIsBaseTypeOrDefault_Metropolis(widget, typeTag);
}

/* uiFrameWidgetIsType_Metropolis  11 instructions
 * proposed : uiFrameWidgetIsType  == uiFrameWidgetIsType_Metropolis 0x4dcaa0
 * contract : (void *widget, int typeTag) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : compares against the mutable word at 0x245e80 (retail value 4), then falls back
 *            to the generic widget predicate
 */
int uiFrameWidgetIsType_Metropolis(void *widget, int typeTag)
{
    if (typeTag == g_uiFrameWidgetTypeTag_Metropolis) {
        return 1;
    }
    return uiWidgetIsBaseTypeOrDefault_Metropolis(widget, typeTag);
}

/* uiTextWidgetIsType_Metropolis  11 instructions
 * proposed : uiTextWidgetIsType  == uiTextWidgetIsType_Metropolis 0x4dde88
 * contract : (void *widget, int typeTag) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : recognizes immediate tag 2, otherwise delegates to the generic widget predicate
 */
int uiTextWidgetIsType_Metropolis(void *widget, int typeTag)
{
    if (typeTag == 2) {
        return 1;
    }
    return uiWidgetIsBaseTypeOrDefault_Metropolis(widget, typeTag);
}

/* uiAnimWidgetIsBaseType_Metropolis  11 instructions
 * proposed : uiTextAreaWidgetIsType  == uiAnimWidgetIsBaseType_Metropolis 0x4df3e8
 * contract : (void *widget, int typeTag) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the TSV name incorrectly assigns this predicate to animation widgets
 * evidence : recognizes immediate tag 3 and occupies the type-predicate slot of the text-area
 *            vtable at 0x245ee8; animation's separate vtable predicate is 0x4df4e8
 */
int uiTextAreaWidgetIsType_Metropolis(void *widget, int typeTag)
{
    if (typeTag == 3) {
        return 1;
    }
    return uiWidgetIsBaseTypeOrDefault_Metropolis(widget, typeTag);
}

/* uiAnimWidgetIsType_Metropolis  11 instructions
 * proposed : uiAnimWidgetIsType  == uiAnimWidgetIsType_Metropolis 0x4df4e8
 * contract : (void *widget, int typeTag) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : compares against the mutable word at 0x245f10 (retail value 6), then falls back
 *            to the generic widget predicate
 */
int uiAnimWidgetIsType_Metropolis(void *widget, int typeTag)
{
    if (typeTag == g_uiAnimWidgetTypeTag_Metropolis) {
        return 1;
    }
    return uiWidgetIsBaseTypeOrDefault_Metropolis(widget, typeTag);
}
