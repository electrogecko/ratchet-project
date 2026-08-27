/* shelf-compile-profile: o1 */
#include "uya_overlay_types.h"

int uiEngineIsLocked_Metropolis(void *widget)
{
    int val = *(int *)widget;
    return (unsigned int)val > 0;
}
