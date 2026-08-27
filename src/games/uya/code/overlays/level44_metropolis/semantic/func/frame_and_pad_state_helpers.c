/* Frame catch-up and controller-history helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int g_frameCatchupState_Metropolis;                 /* 0x241bc0 */
extern unsigned char g_padStates_Metropolis[];             /* 0x225900 */
extern void padPollControllerAndUpdate_Metropolis(void *padState);

/* frameGetCatchupState_Metropolis  2 instructions
 * contract : return the current frame catch-up state
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * ## READS THE FRAME PACER'S SHARED CATCH-UP STATE
 */
int frameGetCatchupState_Metropolis(void)
{
    return g_frameCatchupState_Metropolis;
}

/* padResetButtonHistory_Metropolis  7 instructions
 * contract : reset a pad's history count/index, defaulting null to pad zero
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : a non-null pad pointer is trusted
 *
 * ## CLEARS THE HISTORY SAMPLE COUNT AND CURRENT RING INDEX
 */
void padResetButtonHistory_Metropolis(void *padStateOrNull)
{
    unsigned char *pad = padStateOrNull != 0
        ? (unsigned char *)padStateOrNull : g_padStates_Metropolis;

    *(int *)(pad + 0x190) = 0;
    *(short *)(pad + 0x18E) = 0;
}

/* padGetStickAngleFromHistory_Metropolis  18 instructions
 * contract : return a historical stick-angle sample, clamping age to available history
 * confidence: high -- objdump proves the return is lwc1 from the +0x258 float ring
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : negative ages are not rejected; a non-null pad pointer is trusted
 *
 * ## INDEXES THE 30-SAMPLE FLOAT RING RELATIVE TO ITS CURRENT SLOT
 */
float padGetStickAngleFromHistory_Metropolis(int age, const void *padStateOrNull)
{
    const unsigned char *pad = padStateOrNull != 0
        ? (const unsigned char *)padStateOrNull : g_padStates_Metropolis;
    int available = *(const int *)(pad + 0x190);
    int current = *(const short *)(pad + 0x18E);

    if (available < age)
        age = available;
    return *(const float *)(pad + 0x258 + ((current - age + 30) % 30) * 4);
}

/* padUpdateAllControllers_Metropolis  18 instructions
 * contract : poll and update all eight fixed controller records
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : callback is expected to preserve the global record layout
 *
 * ## WALKS EIGHT 0x5C0-BYTE PAD RECORDS
 */
void padUpdateAllControllers_Metropolis(void)
{
    unsigned char *pad;

    for (pad = g_padStates_Metropolis;
         pad < g_padStates_Metropolis + 8 * 0x5C0;
         pad += 0x5C0) {
        padPollControllerAndUpdate_Metropolis(pad);
    }
}
