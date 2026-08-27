/* Small track/stream helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char g_trackGlobalRecord_Metropolis[];       /* 0x2257e0 */
extern void assetAsyncTransferServiceCallback_Metropolis(void);
extern void func_194C78(void *callback);

/* trackRegisterStreamCallback_Metropolis  8 instructions
 * contract : register the overlay async-transfer service callback
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * ## INSTALLS THE TRACK STREAMING CALLBACK WITH THE ENGINE REGISTRAR
 */
void trackRegisterStreamCallback_Metropolis(void)
{
    func_194C78((void *)assetAsyncTransferServiceCallback_Metropolis);
}

/* trackResolveLoadMode_Metropolis  8 instructions
 * contract : map track ids below 6000 to mode 2, all others to mode 6
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : output pointer is trusted
 *
 * ## SELECTS THE TRACK LOAD MODE AT THE 0x1770 ID BOUNDARY
 */
void trackResolveLoadMode_Metropolis(int trackId, int *outMode)
{
    *outMode = (trackId < 0x1770) ? 2 : 6;
}

/* trackResetFadeScalars_Metropolis  13 instructions
 * contract : reset two mandatory fade pairs and optionally the transition pair
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * ## WRITES -32768/0 TO THE SELECTED FIXED-POINT FADE PAIRS
 */
void trackResetFadeScalars_Metropolis(int includeTransitionSlot)
{
    if (includeTransitionSlot != 0) {
        *(short *)(g_trackGlobalRecord_Metropolis + 0x78) = -32768;
        *(short *)(g_trackGlobalRecord_Metropolis + 0x7A) = 0;
    }
    *(short *)(g_trackGlobalRecord_Metropolis + 0xC8) = -32768;
    *(short *)(g_trackGlobalRecord_Metropolis + 0xCA) = 0;
    *(short *)(g_trackGlobalRecord_Metropolis + 0x50) = -32768;
    *(short *)(g_trackGlobalRecord_Metropolis + 0x52) = 0;
}

/* trackPrimeQuickFadeScalars_Metropolis  7 instructions
 * contract : prime all three primary fade scalars to four
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * ## SETS THE THREE FIXED-POINT FADE VALUES WITHOUT TOUCHING THEIR PAIRS
 */
void trackPrimeQuickFadeScalars_Metropolis(void)
{
    *(short *)(g_trackGlobalRecord_Metropolis + 0x78) = 4;
    *(short *)(g_trackGlobalRecord_Metropolis + 0x50) = 4;
    *(short *)(g_trackGlobalRecord_Metropolis + 0xC8) = 4;
}
