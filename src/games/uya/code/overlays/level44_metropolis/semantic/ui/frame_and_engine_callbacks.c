/* Per-frame UI counters plus provider and render-callback dispatch (Task 17,
 * semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char g_uiFrameCounterPaused_Metropolis; /* 0x242b2e */
extern int g_uiFrameCounter_Metropolis;                  /* 0x241528 */
extern int g_renderWideLayoutEnabled_Metropolis;         /* 0x1a5990 */
extern unsigned char D_2493D0[];                         /* canonical linker symbol; state pointer at +4 */

extern void *uiInitEngineState_Metropolis(void);

#define ENGINE_STATE(engine) (*(unsigned char **)((unsigned char *)(engine) + 0x04))

typedef void (*UiNoArgCallback)(void);
typedef void (*UiProviderFrameCallback)(void *provider);

static int uiAddFrameCounterWrap(int value, unsigned int amount)
{
    return (int)((unsigned int)value + amount);
}

/* uiAdvanceFrameCounter_Metropolis  18 instructions
 * proposed : uiAdvanceFrameCounter  == uiAdvanceFrameCounter_Metropolis 0x49abe0
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the signed divide assumes the wrapping counter remains in its normal nonnegative
 *            operating range
 * evidence : byte 0x242b2e freezes the counter; otherwise it increments, and each new multiple
 *            of 50 skips ten extra values when wide/progressive layout state is active
 */
void uiAdvanceFrameCounter_Metropolis(void)
{
    int previous;
    int next;

    if (g_uiFrameCounterPaused_Metropolis != 0) {
        return;
    }

    previous = g_uiFrameCounter_Metropolis;
    next = uiAddFrameCounterWrap(previous, 1);
    g_uiFrameCounter_Metropolis = next;
    if (next % 50 == 0 && g_renderWideLayoutEnabled_Metropolis != 0) {
        g_uiFrameCounter_Metropolis = uiAddFrameCounterWrap(previous, 11);
    }
}

/* uiRegisterProviderSlot_Metropolis  18 instructions
 * proposed : uiRegisterProviderSlot  == uiRegisterProviderSlot_Metropolis 0x4d43d0
 * contract : (void *engine, int slotIndex, void *provider) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : a null provider is accepted; existing providers are inspected without validation
 * evidence : unsigned indices below 12 address state+0x20; empty slots and providers whose
 *            first word is not 4 are replaceable, while first-word type 4 rejects replacement
 */
int uiRegisterProviderSlot_Metropolis(void *engine, int slotIndex, void *provider)
{
    void **slot;

    if ((unsigned int)slotIndex >= 12) {
        return 0;
    }
    slot = (void **)(ENGINE_STATE(engine) + 0x20 + slotIndex * 4);
    if (*slot != 0 && *(int *)*slot == 4) {
        return 0;
    }
    *slot = provider;
    return 1;
}

/* uiEngineBroadcastProviderCallbacks_Metropolis  26 instructions
 * proposed : uiEngineBroadcastProviderCallbacks  == uiEngineBroadcastProviderCallbacks_Metropolis 0x4d4418
 * contract : (void *engine) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : scans all twelve provider slots at state+0x20 and calls each nonnull provider's
 *            secondary-vtable method at +0x10
 */
void uiEngineBroadcastProviderCallbacks_Metropolis(void *engine)
{
    int index;

    for (index = 0; index < 12; index++) {
        void *provider = *(void **)(ENGINE_STATE(engine) + 0x20 + index * 4);
        if (provider != 0) {
            unsigned char *vtable = *(unsigned char **)((unsigned char *)provider + 0x04);
            UiProviderFrameCallback callback = *(UiProviderFrameCallback *)(vtable + 0x10);
            callback(provider);
        }
    }
}

/* uiEngineDrainPostRenderQueue_Metropolis  35 instructions
 * proposed : uiEngineDrainPostRenderQueue  == uiEngineDrainPostRenderQueue_Metropolis 0x4d44b8
 * contract : (void *engine) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : count at +0x74 is re-read after every callback and is not clamped to the four-slot
 *            array; callbacks can extend, shorten, or corrupt the active traversal
 * evidence : invokes state+0x64 slots in ascending order, clears each invoked slot after return,
 *            and resets the current state's count to zero even when the entry count was nonpositive
 */
void uiEngineDrainPostRenderQueue_Metropolis(void *engine)
{
    int index = 0;

    while (index < *(int *)(ENGINE_STATE(engine) + 0x74)) {
        unsigned char *state = ENGINE_STATE(engine);
        UiNoArgCallback callback = *(UiNoArgCallback *)(state + 0x64 + index * 4);
        if (callback != 0) {
            callback();
            state = ENGINE_STATE(engine);
            *(UiNoArgCallback *)(state + 0x64 + index * 4) = 0;
        }
        index++;
    }
    *(int *)(ENGINE_STATE(engine) + 0x74) = 0;
}

/* uiEngineDrainPreRenderQueue_Metropolis  35 instructions
 * proposed : uiEngineDrainPreRenderQueue  == uiEngineDrainPreRenderQueue_Metropolis 0x4d4548
 * contract : (void *engine) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : count at +0x60 is dynamically re-read and is not clamped to the four-slot array
 * evidence : mirrors the post-render drain over state+0x50 slots and resets +0x60 afterward
 */
void uiEngineDrainPreRenderQueue_Metropolis(void *engine)
{
    int index = 0;

    while (index < *(int *)(ENGINE_STATE(engine) + 0x60)) {
        unsigned char *state = ENGINE_STATE(engine);
        UiNoArgCallback callback = *(UiNoArgCallback *)(state + 0x50 + index * 4);
        if (callback != 0) {
            callback();
            state = ENGINE_STATE(engine);
            *(UiNoArgCallback *)(state + 0x50 + index * 4) = 0;
        }
        index++;
    }
    *(int *)(ENGINE_STATE(engine) + 0x60) = 0;
}

/* uiEngineBroadcastProviderFrameCallbacks_Metropolis  14 instructions
 * proposed : uiEngineBroadcastProviderFrameCallbacks  == uiEngineBroadcastProviderFrameCallbacks_Metropolis 0x49b090
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : lazily initializes the UI engine singleton and forwards it to the twelve-provider
 *            broadcast routine
 */
void uiEngineBroadcastProviderFrameCallbacks_Metropolis(void)
{
    void *engine = D_2493D0;

    if (ENGINE_STATE(engine) == 0) {
        engine = uiInitEngineState_Metropolis();
    }
    uiEngineBroadcastProviderCallbacks_Metropolis(engine);
}

/* uiEngineDrainPostRenderCallbacks_Metropolis  14 instructions
 * proposed : uiEngineDrainPostRenderCallbacks  == uiEngineDrainPostRenderCallbacks_Metropolis 0x49b128
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : lazily initializes the UI engine singleton and drains its post-render queue
 */
void uiEngineDrainPostRenderCallbacks_Metropolis(void)
{
    void *engine = D_2493D0;

    if (ENGINE_STATE(engine) == 0) {
        engine = uiInitEngineState_Metropolis();
    }
    uiEngineDrainPostRenderQueue_Metropolis(engine);
}

/* uiEngineDrainPreRenderCallbacks_Metropolis  14 instructions
 * proposed : uiEngineDrainPreRenderCallbacks  == uiEngineDrainPreRenderCallbacks_Metropolis 0x49b160
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : lazily initializes the UI engine singleton and drains its pre-render queue
 */
void uiEngineDrainPreRenderCallbacks_Metropolis(void)
{
    void *engine = D_2493D0;

    if (ENGINE_STATE(engine) == 0) {
        engine = uiInitEngineState_Metropolis();
    }
    uiEngineDrainPreRenderQueue_Metropolis(engine);
}
