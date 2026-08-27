/* Scanner-blind split-screen view selectors (Task 13, semantic reconstruction -- not linked). */

extern void cameraBuildViewMatrixForSlot_Metropolis(int slot);

/* splitScreenSelectViewSlot1_Metropolis  7 instructions
 * contract : () -> build view matrix for slot one
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void splitScreenSelectViewSlot1_Metropolis(void)
{
    cameraBuildViewMatrixForSlot_Metropolis(1);
}

/* splitScreenSelectViewSlot2_Metropolis  7 instructions
 * contract : () -> build view matrix for slot two
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void splitScreenSelectViewSlot2_Metropolis(void)
{
    cameraBuildViewMatrixForSlot_Metropolis(2);
}

/* splitScreenSelectViewSlot3_Metropolis  7 instructions
 * contract : () -> build view matrix for slot three
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void splitScreenSelectViewSlot3_Metropolis(void)
{
    cameraBuildViewMatrixForSlot_Metropolis(3);
}
