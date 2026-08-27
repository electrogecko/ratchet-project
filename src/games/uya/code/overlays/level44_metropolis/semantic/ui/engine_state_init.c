/* UI engine state initialization and group-slot registration (Task 17,
 * semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char vaEngine_Metropolis[];           /* 0x2493d0; state pointer at +4 */
extern unsigned char g_uiEngineState_Metropolis[];    /* 0x2f65f0; 0x78-byte state block */
extern void memFill32_Metropolis(void *destination, int value, int byteCount);

#define ENGINE_STATE(engine) (*(unsigned char **)((unsigned char *)(engine) + 0x04))

/* uiInitEngineState_Metropolis  42 instructions
 * proposed : uiInitEngineState  == uiInitEngineState_Metropolis 0x4d4628
 * contract : (void) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : publishes static state 0x2f65f0 in the singleton, clears five groups, two
 *            allocators, twelve providers, and both four-slot callback queues, zeros their
 *            counts and current-group index, then returns singleton 0x2493d0
 */
void *uiInitEngineState_Metropolis(void)
{
    void *engine = vaEngine_Metropolis;

    ENGINE_STATE(engine) = g_uiEngineState_Metropolis;
    memFill32_Metropolis(g_uiEngineState_Metropolis + 0x18, 0, 8);
    memFill32_Metropolis(g_uiEngineState_Metropolis + 0x00, 0, 0x14);
    memFill32_Metropolis(g_uiEngineState_Metropolis + 0x20, 0, 0x30);
    memFill32_Metropolis(g_uiEngineState_Metropolis + 0x50, 0, 0x10);
    memFill32_Metropolis(g_uiEngineState_Metropolis + 0x64, 0, 0x10);
    *(int *)(g_uiEngineState_Metropolis + 0x60) = 0;
    *(int *)(g_uiEngineState_Metropolis + 0x74) = 0;
    *(int *)(g_uiEngineState_Metropolis + 0x14) = 0;
    return engine;
}

/* uiRegisterEngineGroupHandle_Metropolis  13 instructions
 * proposed : uiRegisterEngineGroupHandle  == uiRegisterEngineGroupHandle_Metropolis 0x4d46f8
 * contract : (void *engine, int groupIndex, void *group) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the unsigned <8 bound admits indices 5..7, which overwrite current-group index
 *            and the two allocator slots; a null group is accepted and reports success
 * evidence : checks state[groupIndex] for null, writes the new pointer only into an empty slot,
 *            and returns normalized success
 */
int uiRegisterEngineGroupHandle_Metropolis(void *engine, int groupIndex, void *group)
{
    void **slot;

    if ((unsigned int)groupIndex >= 8) {
        return 0;
    }
    slot = (void **)(ENGINE_STATE(engine) + groupIndex * 4);
    if (*slot != 0) {
        return 0;
    }
    *slot = group;
    return 1;
}
