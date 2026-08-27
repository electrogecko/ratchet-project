/* Scanner-blind VA/event forwarding wrappers (Task 13, semantic reconstruction -- not linked). */

extern int uiEnsureFrameWidget30_Metropolis(int widgetId);
extern void guberEventSendPending_Metropolis(void);
extern void vehicleChildQueuePendingSeatAndDeathEvents_Metropolis(void);

/* vaCreateWidgetFrameContainer_Metropolis  7 instructions
 * contract : (widgetId) -> ensure a 0x30-byte frame widget
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int vaCreateWidgetFrameContainer_Metropolis(int widgetId)
{
    return uiEnsureFrameWidget30_Metropolis(widgetId);
}

/* vaFlushPendingGuberEvents_Metropolis  7 instructions
 * contract : () -> send pending guber events
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void vaFlushPendingGuberEvents_Metropolis(void)
{
    guberEventSendPending_Metropolis();
}

/* vaQueueVehicleChildPendingEvents_Metropolis  7 instructions
 * contract : () -> queue pending vehicle seat/death events
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void vaQueueVehicleChildPendingEvents_Metropolis(void)
{
    vehicleChildQueuePendingSeatAndDeathEvents_Metropolis();
}
