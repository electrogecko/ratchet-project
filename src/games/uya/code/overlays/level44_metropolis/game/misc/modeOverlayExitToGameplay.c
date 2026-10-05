/* shelf-compile-profile: opt_stack */

/* Mode Overlay Transition Management:
 * Handles exiting the mode overlay back to normal gameplay mode.
 *
 * modeOverlayExitToGameplay_Metropolis:
 *   If mode 3 is not currently pending (checked via vaModeIsPendingChange(3)),
 *   triggers audio/screen teardown sequence 0x4D, primes quick fade scalars,
 *   and executes mode exit cleanup (func_193680).
 *   Finally, resets pad 0 button history and clears the active overlay state flag (D_25B740 = 0).
 */

int vaModeIsPendingChange_Metropolis(int mode);
void func_193F40(int a);
void trackPrimeQuickFadeScalars_Metropolis(void);
void func_193680(void);
void padResetButtonHistory_Metropolis(int pad);

extern int D_25B740;

void modeOverlayExitToGameplay_Metropolis(void)
{
    if (!vaModeIsPendingChange_Metropolis(3)) {
        func_193F40(0x4D);
        trackPrimeQuickFadeScalars_Metropolis();
        func_193680();
    }
    padResetButtonHistory_Metropolis(0);
    D_25B740 = 0;
}
