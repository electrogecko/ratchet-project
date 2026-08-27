/* shelf-compile-profile: o1 */
#include "uya_overlay_types.h"

void uiTextAreaWidgetSetMessageRange_Metropolis(void *widget, int msgStart, int msgEnd, int flags, int lineSpacing)
{
    register void *inner1 __asm__("$2");
    register void *inner2 __asm__("$3");
    inner1 = *(void **)((char *)widget + 44);
    *(short *)((char *)inner1 + 24) = msgEnd;
    inner2 = *(void **)((char *)widget + 44);
    *(int *)((char *)inner2 + 20) = msgStart;
    inner1 = *(void **)((char *)widget + 44);
    *(short *)((char *)inner1 + 26) = flags;
    inner2 = *(void **)((char *)widget + 44);
    *(int *)((char *)inner2 + 56) = lineSpacing;
}
