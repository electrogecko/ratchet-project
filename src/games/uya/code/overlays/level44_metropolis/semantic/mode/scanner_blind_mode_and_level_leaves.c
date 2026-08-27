/* Scanner-blind mode/level leaves (Task 13, semantic reconstruction -- not linked). */
extern unsigned char g_levelScratchRenderBuffer_Metropolis[]; /* GP + 0x2e0 */

/* mode10Or11RenderTailNoop_Metropolis  2 instructions
 * contract : () -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void mode10Or11RenderTailNoop_Metropolis(void) { }

/* mode8GameplayUpdateHookNoop_Metropolis  2 instructions
 * contract : () -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void mode8GameplayUpdateHookNoop_Metropolis(void) { }

/* mode8Enter_Metropolis  2 instructions
 * contract : callback arguments ignored -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void mode8Enter_Metropolis(void) { }

/* mode8PartUpdateHookNoop_Metropolis  2 instructions
 * contract : () -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void mode8PartUpdateHookNoop_Metropolis(void) { }

/* modeNoPendingBlockingOverlay_Metropolis  2 instructions
 * contract : () -> false
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int modeNoPendingBlockingOverlay_Metropolis(void) { return 0; }

/* modeOverlayNoopAcceptHook_Metropolis  2 instructions
 * contract : callback arguments ignored -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void modeOverlayNoopAcceptHook_Metropolis(void) { }

/* levelInitNetworkDisabledHookNoop_Metropolis  2 instructions
 * contract : () -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void levelInitNetworkDisabledHookNoop_Metropolis(void) { }

/* levelStreamFadeVisualPreHookNoop_Metropolis  2 instructions
 * contract : () -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void levelStreamFadeVisualPreHookNoop_Metropolis(void) { }

/* levelGetScratchRenderBufferBase_Metropolis  3 instructions
 * contract : (index ignored) -> GP-relative scratch-render buffer base
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the semantic global names the retail GP+0x2e0 storage
 */
void *levelGetScratchRenderBufferBase_Metropolis(int index)
{
    (void)index;
    return g_levelScratchRenderBuffer_Metropolis;
}
