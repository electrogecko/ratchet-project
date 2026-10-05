/* shelf-compile-profile: opt_stack */
/* Subsystem: func | Shelf: assetWaitThenStartAsyncTransfer */

/* Blocking wrapper around the asynchronous asset transfer path
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int assetStartAsyncTransfer_Metropolis(
    void *destination, const void *source, int sectorCount);
extern void assetPumpTransfersUntilIdle_Metropolis(int waitForIdle);

/* assetWaitThenStartAsyncTransfer_Metropolis  24 instructions
 * contract : drain transfers, start one request, drain again, return its handle/status
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : both waits may block indefinitely if the transfer state machine stalls
 *
 * ## SERIALIZES ONE ASYNC REQUEST BETWEEN TWO FULL IDLE WAITS
 */

/* assetWaitThenStartAsyncTransfer_Metropolis  24 instructions
 * contract : drain transfers, start one request, drain again, return its handle/status
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : both waits may block indefinitely if the transfer state machine stalls
 *
 * ## SERIALIZES ONE ASYNC REQUEST BETWEEN TWO FULL IDLE WAITS
 */
int assetWaitThenStartAsyncTransfer_Metropolis(
    void *destination, const void *source, int sectorCount)
{
    int result;

    assetPumpTransfersUntilIdle_Metropolis(1);
    result = assetStartAsyncTransfer_Metropolis(destination, source, sectorCount);
    assetPumpTransfersUntilIdle_Metropolis(1);
    return result;
}