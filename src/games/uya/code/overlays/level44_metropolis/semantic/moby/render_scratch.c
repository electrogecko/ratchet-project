/* Moby render pose-buffer save/restore (Task 13, semantic reconstruction -- not linked).
 *
 * ## These are not VU functions, and they are not declinable
 *
 * The generated names say "VuScratch", and the working assumption before reading
 * them was that they would fall in the do-not-reconstruct set alongside DMA and
 * VU0/COP2 code. That was wrong, and the reason is worth recording.
 *
 * The address they operate on is 0x70003a00. On the PS2 that is **EE scratchpad
 * RAM** -- 16 KB at 0x70000000-0x70003fff, ordinary addressable fast memory. VU
 * memory is somewhere else entirely (0x11000000-0x1100ffff, reachable only through
 * DMA or COP2). Nothing here touches a VU.
 *
 * So all three are plain memory operations expressible in C, and the only thing
 * "Vu" in the name signals is what the buffer is eventually used for. A pass that
 * declined on the name would have skipped three reconstructable functions.
 *
 * The generalisable form: **decline on what a function does, not on what it is
 * called.** The do-not-reconstruct table in the task brief lists hazard classes,
 * and a name is not evidence of membership.
 */

extern void memFill32_Metropolis(void *dst, unsigned int value, int bytes);
extern void memCopyBlock16_Metropolis(void *dst, const void *src, int bytes);

/* EE scratchpad. The region used here is 0x3c0 = 960 bytes at the top of SPR,
 * ending at 0x70003dc0 -- inside the 16 KB, with room to spare above. */
#define SPR_POSE_BUFFER ((void *)0x70003A00)
#define SPR_POSE_BYTES  0x3C0

/* Main-RAM backing store for the save/restore pair. Exactly one, so the pair is
 * not re-entrant -- same shape as the mobyAttitude position cache. */
extern unsigned char g_mobyPoseBufferBackup[SPR_POSE_BYTES];   /* 0x26da40 */

/* mobyRenderClearVuScratchPoseBuffer  10 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : "Clear" fills with 0x40000000, NOT zero. As a float that is 2.0f; as
 *            a bit pattern it is a single set bit at 30. Which reading is intended
 *            is not established here, and the fill value is left as a raw constant
 *            rather than written as a float literal so the reconstruction does not
 *            assert an interpretation.
 *
 *            Worth flagging because "clear" reads as "zero" to everyone, and a
 *            reconstruction that zeroed this would compile, look obviously
 *            correct, and be wrong.
 */
void mobyRenderClearVuScratchPoseBuffer_Metropolis(void)
{
    memFill32_Metropolis(SPR_POSE_BUFFER, 0x40000000u, SPR_POSE_BYTES);
}

/* mobyRenderSaveVuScratchPoseBuffer  11 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 */
void mobyRenderSaveVuScratchPoseBuffer_Metropolis(void)
{
    memCopyBlock16_Metropolis(g_mobyPoseBufferBackup, SPR_POSE_BUFFER,
                              SPR_POSE_BYTES);
}

/* mobyRenderRestoreVuScratchPoseBuffer  11 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : the save and restore differ only by swapping the two pointer
 *            arguments, which is the whole of the evidence that memCopyBlock16
 *            takes (dst, src) in that order. Consistent, but derived from this
 *            pair alone.
 */
void mobyRenderRestoreVuScratchPoseBuffer_Metropolis(void)
{
    memCopyBlock16_Metropolis(SPR_POSE_BUFFER, g_mobyPoseBufferBackup,
                              SPR_POSE_BYTES);
}
