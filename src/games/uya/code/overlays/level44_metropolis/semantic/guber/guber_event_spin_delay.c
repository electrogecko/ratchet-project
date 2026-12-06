/* guberEventSpinDelayByPayloadSize  20 instructions
 * split-assembly alias == guberEventClampLateRemoteDuration_Metropolis
 * contract : (event) -> void; extracts header bits 4..9, caps the count at 16, and executes a four-NOP calibrated delay per iteration
 * confidence: high -- extraction, clamp, and loop body are explicit in retail assembly
 * matchable: NO -- the observable effect is instruction-cycle timing from inline assembly, which portable C cannot preserve
 */
void guberEventSpinDelayByPayloadSize_Metropolis(const unsigned int *event)
{
    unsigned int count = (*event >> 4) & 0x3Fu;
    volatile unsigned int remaining;

    if (count > 16u)
        count = 16u;
    if (count == 0u)
        return;

    /* Semantic stand-in only: retail performs this pass at least once, with
     * four explicit NOPs before the decrement in the branch delay slot. */
    remaining = count;
    do {
    } while (--remaining != 0u);
}
