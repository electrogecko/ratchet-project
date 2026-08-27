/* UI group pool initialization, reset, and ownership cleanup (Task 17,
 * semantic reconstruction -- not linked). */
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

/* uiClearGroupProviderRefs_Metropolis  11 instructions
 * proposed : uiClearGroupProviderRefs  == uiClearGroupProviderRefs_Metropolis 0x4d3668
 * contract : (void *group) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : clears sixteen words at group data +0x10..+0x4c without releasing them
 */
void uiClearGroupProviderRefs_Metropolis(void *group)
{
    int index;
    unsigned char *data = GROUP_DATA(group);

    for (index = 0; index < 16; index++) {
        *(void **)(data + 0x10 + index * 4) = 0;
    }
}

/* uiClearGroupLayerRefs_Metropolis  11 instructions
 * proposed : uiClearGroupLayerRefs  == uiClearGroupLayerRefs_Metropolis 0x4d38b8
 * contract : (void *group) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : all 35 pointers are discarded without decrementing their reference counts
 * evidence : clears words at group data +0x50..+0xd8
 */
void uiClearGroupLayerRefs_Metropolis(void *group)
{
    int index;
    unsigned char *data = GROUP_DATA(group);

    for (index = 0; index < 35; index++) {
        *(void **)(data + 0x50 + index * 4) = 0;
    }
}

/* uiClearGroupMenuSlots_Metropolis  40 instructions
 * proposed : uiClearGroupMenuSlots  == uiClearGroupMenuSlots_Metropolis 0x4d3698
 * contract : (void *group) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : for sixteen slots, clears a nonnull menu handle's state, then zeros the three
 *            word arrays at +0xdc/+0x11c/+0x15c and byte arrays at +0x19c/+0x1ac
 */
void uiClearGroupMenuSlots_Metropolis(void *group)
{
    int index;

    for (index = 0; index < 16; index++) {
        unsigned char *data = GROUP_DATA(group);
        void *handle = *(void **)(data + 0xdc + index * 4);
        if (handle != 0) {
            uiClearMenuHandleState_Metropolis(handle);
        }
        data = GROUP_DATA(group);
        *(void **)(data + 0xdc + index * 4) = 0;
        *(void **)(data + 0x11c + index * 4) = 0;
        *(void **)(data + 0x15c + index * 4) = 0;
        *(unsigned char *)(data + 0x1ac + index) = 0;
        data = GROUP_DATA(group);
        *(unsigned char *)(data + 0x19c + index) = 0;
    }
}

/* uiResetGroupState_Metropolis  42 instructions
 * proposed : uiResetGroupState  == uiResetGroupState_Metropolis 0x4d38e8
 * contract : (void *group) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : provider and layer arrays are cleared without releasing references; callers must
 *            perform ownership release first when required
 * evidence : clears two maps and all slot arrays, restores rect {0,0,1,1}, and sets the active
 *            menu slot at +0x1bc to -1
 */
void uiResetGroupState_Metropolis(void *group)
{
    unsigned char *data = GROUP_DATA(group);

    uiClearWidgetIdMap_Metropolis(data + 0x1c4);
    uiClearWidgetIdMap_Metropolis(data + 0x21cc);
    uiClearGroupMenuSlots_Metropolis(group);
    uiClearGroupLayerRefs_Metropolis(group);
    uiClearGroupProviderRefs_Metropolis(group);

    data = GROUP_DATA(group);
    *(float *)(data + 0x00) = 0.0f;
    *(float *)(data + 0x04) = 0.0f;
    *(float *)(data + 0x08) = 1.0f;
    *(float *)(data + 0x0c) = 1.0f;
    *(int *)(data + 0x1bc) = -1;
}

/* uiReleaseAllGroupLayerRefs_Metropolis  40 instructions
 * proposed : uiReleaseAllGroupLayerRefs  == uiReleaseAllGroupLayerRefs_Metropolis 0x4d33a0
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : visits pool groups 4 down to 0 and, within each, releases and clears all 35 layer
 *            references from +0xd8 down to +0x50
 */
void uiReleaseAllGroupLayerRefs_Metropolis(void)
{
    int groupIndex;

    for (groupIndex = GROUP_COUNT - 1; groupIndex >= 0; groupIndex--) {
        unsigned char *data = g_uiGroupPool_Metropolis + groupIndex * GROUP_SIZE;
        int layerIndex;
        for (layerIndex = 34; layerIndex >= 0; layerIndex--) {
            void **slot = (void **)(data + 0x50 + layerIndex * 4);
            if (*slot != 0) {
                (void)uiReleaseRefCountedObject_Metropolis(*slot);
            }
            *slot = 0;
        }
    }
}

/* uiEnsureGroupPoolInitialized_Metropolis  53 instructions
 * proposed : uiEnsureGroupPoolInitialized  == uiEnsureGroupPoolInitialized_Metropolis 0x4d3440
 * contract : (int groupIndex) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the returned index is unchecked even though only five blocks are constructed
 * evidence : first use initializes 35 layer words and two 0x2008-byte maps in each of five
 *            0x41dc-byte blocks, registers the all-layer release callback, then returns
 *            poolBase + groupIndex*0x41dc
 */
void *uiEnsureGroupPoolInitialized_Metropolis(int groupIndex)
{
    int index;

    if (g_uiGroupPoolInitialized_Metropolis == 0) {
        for (index = 0; index < GROUP_COUNT; index++) {
            unsigned char *data = g_uiGroupPool_Metropolis + index * GROUP_SIZE;
            int layerIndex;
            for (layerIndex = 0; layerIndex < 35; layerIndex++) {
                *(void **)(data + 0x50 + layerIndex * 4) = 0;
            }
            uiInitWidgetIdMap_Metropolis(data + 0x1c4);
            uiInitWidgetIdMap_Metropolis(data + 0x21cc);
        }
        g_uiGroupPoolInitialized_Metropolis = 1;
        func_0x00118ed0(uiReleaseAllGroupLayerRefs_Metropolis);
    }
    return g_uiGroupPool_Metropolis + groupIndex * GROUP_SIZE;
}

/* uiInitGroupHandle_Metropolis  75 instructions
 * proposed : uiInitGroupHandle  == uiInitGroupHandle_Metropolis 0x4d3518
 * contract : (void *group, int groupIndex) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : group is assumed writable; pool reset discards provider/layer pointers without
 *            releasing them, which is safe only for a newly assigned pool block
 * evidence : accepts indices 0..4, assigns the matching pool block, clears every group field,
 *            records the group index at +0x1c0, and finishes through the full reset routine
 *
 * Retail first copies sixteen uninitialized stack bytes to data +0x00, a dead store overwritten
 * by `uiResetGroupState_Metropolis` before return. The semantic reconstruction omits that
 * unobservable undefined read and publishes the final retail state.
 */
int uiInitGroupHandle_Metropolis(void *group, int groupIndex)
{
    unsigned char *data;
    int index;

    if ((unsigned int)groupIndex >= GROUP_COUNT) {
        return 0;
    }

    GROUP_DATA(group) = uiEnsureGroupPoolInitialized_Metropolis(groupIndex);
    data = GROUP_DATA(group);

    for (index = 0; index < 16; index++) {
        *(void **)(data + 0x10 + index * 4) = 0;
    }
    for (index = 0; index < 16; index++) {
        *(void **)(data + 0x50 + index * 4) = 0;
    }
    for (index = 0; index < 16; index++) {
        *(void **)(data + 0xdc + index * 4) = 0;
        *(void **)(data + 0x11c + index * 4) = 0;
        *(void **)(data + 0x15c + index * 4) = 0;
        *(unsigned char *)(data + 0x19c + index) = 0;
        *(unsigned char *)(data + 0x1ac + index) = 0;
    }
    *(int *)(data + 0x1bc) = 0;
    *(int *)(data + 0x1c0) = 0;
    *(int *)(data + 0x41d4) = 0;
    *(int *)(data + 0x1c0) = groupIndex;
    *(int *)(data + 0x41d8) = 0;
    uiResetGroupState_Metropolis(group);
    return 1;
}
