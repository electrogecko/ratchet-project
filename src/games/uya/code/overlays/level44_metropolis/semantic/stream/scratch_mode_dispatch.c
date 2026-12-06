/* Stream-scratch mode dispatcher (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void streamScratchPumpMode4Noop_Metropolis(void *scratch);             /* 0x4cd1a8 */
extern void streamScratchPumpMode2_Metropolis(void *scratch);                 /* 0x4ccdc0 */
extern void streamScratchPumpMode3_Metropolis(void *scratch);                 /* 0x4ccf48 */

#define STREAM_SCRATCH_ACTIVE 0x00
#define STREAM_SCRATCH_MODE   0x04

/* streamScratchPumpByMode  100 bytes / 25 instructions
 * contract : (scratch) -> void
 * confidence: high -- active gate, comparison order, call targets, and exits are direct
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : no stable return value is established; callers do not use one semantically
 *
 * ## MODE FOUR IS TESTED FIRST AND STILL RECEIVES THE SCRATCH POINTER
 *
 * A zero active word exits before reading mode. Otherwise retail tests modes in order 4, 2, 3;
 * mode four calls the nominal no-op with `$a0` still holding scratch, then modes two and three
 * call their DMA pumps. Unknown modes silently return. Several paths leak comparison or callee
 * residue through `$v0`, so this semantic dispatcher deliberately promises no result.
 */
void streamScratchPumpByMode_Metropolis(unsigned char *scratch)
{
    int mode;

    if (*(int *)(scratch + STREAM_SCRATCH_ACTIVE) == 0)
        return;

    mode = *(int *)(scratch + STREAM_SCRATCH_MODE);
    if (mode == 4) {
        streamScratchPumpMode4Noop_Metropolis(scratch);
    } else if (mode == 2) {
        streamScratchPumpMode2_Metropolis(scratch);
    } else if (mode == 3) {
        streamScratchPumpMode3_Metropolis(scratch);
    }
}
