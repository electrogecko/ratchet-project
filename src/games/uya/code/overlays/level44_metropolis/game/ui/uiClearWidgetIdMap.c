/* shelf-compile-profile: opt_stack */
/* Subsystem: ui | Shelf: uiClearWidgetIdMap */

#include "uya_overlay_types.h"
extern unsigned char g_uiGroupPool_Metropolis[]; /* 0x2e1ca0; five blocks of 0x41dc */
extern int g_uiGroupPoolInitialized_Metropolis;  /* 0x249310 */
extern void func_0x00118ed0(void (*callback)(void));
extern void memFill32_Metropolis(void *destination, int value, int byteCount);
extern void *uiInitWidgetIdMap_Metropolis(void *map);
extern void uiClearMenuHandleState_Metropolis(void *handle);
extern int uiReleaseRefCountedObject_Metropolis(void *object);
#define GROUP_DATA(group) (*(unsigned char **)(group))
#define GROUP_SIZE 0x41dc
#define GROUP_COUNT 5

/* uiClearWidgetIdMap_Metropolis  13 instructions
 * proposed : uiClearWidgetIdMap  == uiClearWidgetIdMap_Metropolis 0x4d4058
 * contract : (void *map) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : map head at +0 is deliberately preserved
 * evidence : clears 0x2000 bytes from +8 and writes zero only to the count at +4
 */
void uiClearWidgetIdMap_Metropolis(void *map)
{
    memFill32_Metropolis((unsigned char *)map + 0x08, 0, 0x2000);
    *(int *)((unsigned char *)map + 0x04) = 0;
}

