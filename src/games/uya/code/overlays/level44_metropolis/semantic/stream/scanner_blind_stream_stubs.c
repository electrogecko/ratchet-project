/* Scanner-blind stream leaves (Task 13, semantic reconstruction -- not linked). */

#define SB_I32(base, offset) (*(int *)((unsigned char *)(base) + (offset)))

/* streamCopyAssertMessageNoop_Metropolis  2 instructions
 * contract : (message) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void streamCopyAssertMessageNoop_Metropolis(const char *message) { (void)message; }

/* streamScratchPumpMode4Noop_Metropolis  2 instructions
 * contract : (scratch) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void streamScratchPumpMode4Noop_Metropolis(void *scratch) { (void)scratch; }

/* streamRingDestroyNoop_Metropolis  2 instructions
 * contract : (ring) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void streamRingDestroyNoop_Metropolis(void *ring) { (void)ring; }

/* streamReaderRequestAbort_Metropolis  3 instructions
 * contract : (reader) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void streamReaderRequestAbort_Metropolis(void *reader)
{
    SB_I32(reader, 0xA8) = 1;
}

/* streamReaderGetState_Metropolis  2 instructions
 * contract : (reader) -> reader state at +0xa8
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int streamReaderGetState_Metropolis(void *reader)
{
    return SB_I32(reader, 0xA8);
}

/* streamDecodeWorkQueueDestroyNoop_Metropolis  2 instructions
 * contract : () -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void streamDecodeWorkQueueDestroyNoop_Metropolis(void *queue) { (void)queue; }
