/* Scanner-blind mode/render thunks (Task 13, semantic reconstruction -- not linked). */

extern void mode4PageCarouselEnter_Metropolis(void);
extern void mode4PageCarouselLeave_Metropolis(void);
extern void mode4PageCarouselUpdate_Metropolis(void);
extern void mode4PageCarouselRender_Metropolis(void);
extern void renderQueueMainDrawEnvPacket_Metropolis(void);

/* mode4PageCarouselEnterThunk_Metropolis  7 instructions
 * contract : () -> page-carousel enter
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void mode4PageCarouselEnterThunk_Metropolis(void)
{
    mode4PageCarouselEnter_Metropolis();
}

/* mode4PageCarouselLeaveThunk_Metropolis  7 instructions
 * contract : () -> page-carousel leave
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void mode4PageCarouselLeaveThunk_Metropolis(void)
{
    mode4PageCarouselLeave_Metropolis();
}

/* mode4PageCarouselUpdateThunk_Metropolis  7 instructions
 * contract : () -> page-carousel update
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void mode4PageCarouselUpdateThunk_Metropolis(void)
{
    mode4PageCarouselUpdate_Metropolis();
}

/* mode4PageCarouselRenderThunk_Metropolis  7 instructions
 * contract : () -> page-carousel render
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void mode4PageCarouselRenderThunk_Metropolis(void)
{
    mode4PageCarouselRender_Metropolis();
}

/* renderQueueMainDrawEnvPacketWrapper_Metropolis  7 instructions
 * contract : () -> queue the main draw-environment packet
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void renderQueueMainDrawEnvPacketWrapper_Metropolis(void)
{
    renderQueueMainDrawEnvPacket_Metropolis();
}
