/* Scanner-blind mode global accessors (Task 13, semantic reconstruction -- not linked). */

extern int g_modeOverlayCanRenderFullFrame_Metropolis; /* 0x25b788 */
extern int g_modeOverlayCollisionOverride_Metropolis;  /* 0x25b794 */
extern short g_modeOverlayResult_Metropolis;           /* 0x25b784 */

/* modeOverlayCanRenderFullFrame_Metropolis  3 instructions
 * contract : () -> global full-frame permission
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int modeOverlayCanRenderFullFrame_Metropolis(void)
{
    return g_modeOverlayCanRenderFullFrame_Metropolis;
}

/* modeOverlaySetCollisionOverride_Metropolis  3 instructions
 * contract : (override) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void modeOverlaySetCollisionOverride_Metropolis(int override)
{
    g_modeOverlayCollisionOverride_Metropolis = override;
}

/* modeOverlayClearResult_Metropolis  3 instructions
 * contract : () -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void modeOverlayClearResult_Metropolis(void)
{
    g_modeOverlayResult_Metropolis = 0;
}
