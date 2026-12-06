/* shelf-compile-profile: o1 */
#include "uya_overlay_types.h"

extern void *guiAnimBehaviorVtable_Metropolis[];

void *guiAnimBehaviorBaseCtor_Metropolis(void *self) {
    *(void **)((char *)self + 36) = guiAnimBehaviorVtable_Metropolis;
    return self;
}
