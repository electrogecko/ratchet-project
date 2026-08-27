/* Scanner-blind scalar/global wrappers (Task 13, semantic reconstruction -- not linked). */

extern unsigned int vaColorLerpFunc_Metropolis(
    float blend, unsigned int first, unsigned int second);
extern int g_modeOverlayState_Metropolis;       /* 0x240578 */
extern int g_pendingModeChange_Metropolis;      /* 0x242a90 */

/* guberEventGetPacketSize_Metropolis  5 instructions
 * contract : (event) -> encoded payload bytes plus twelve-byte header
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int guberEventGetPacketSize_Metropolis(const void *event)
{
    return ((*(const unsigned int *)event >> 4) & 0x3Fu) + 12;
}

/* modeOverlayIsState3_Metropolis  5 instructions
 * contract : () -> current overlay state equals three
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int modeOverlayIsState3_Metropolis(void)
{
    return g_modeOverlayState_Metropolis == 3;
}

/* vaModeIsPendingChange_Metropolis  5 instructions
 * contract : (mode) -> pending mode equals mode
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int vaModeIsPendingChange_Metropolis(int mode)
{
    return g_pendingModeChange_Metropolis == mode;
}

/* colorLerpFuncWrapper_Metropolis  7 instructions
 * contract : (blend, first, second) -> shared color lerp result
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * Ghidra typed this wrapper void, but retail leaves the callee's v0 return live.
 */
unsigned int colorLerpFuncWrapper_Metropolis(
    float blend, unsigned int first, unsigned int second)
{
    return vaColorLerpFunc_Metropolis(blend, first, second);
}
