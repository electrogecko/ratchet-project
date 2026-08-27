/* shelf-compile-profile: o1 */
#include "uya_overlay_types.h"

void cppOperatorDeleteNoop_Metropolis(void *ptr)
{
}

void *cppPlacementNewReturnBlock_Metropolis(unsigned int size, void *ptr)
{
    return ptr;
}

void *uiClearWidgetIdMapHeadPointer_Metropolis(void **ptr)
{
    *ptr = 0;
    return ptr;
}
