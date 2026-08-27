/* Controller ring queries, cached-packet update, and control-mask mapping
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char g_defaultPadState_Metropolis[];        /* 0x225900 */
extern unsigned char D_1A5A34[];                            /* 0x1a5a34 */

extern int vaPadRingBitsOn_Metropolis(
    int buttonMask, int lookbackFrames, int *outAge, void *padState);
extern void padUpdateFromRawPacket_Metropolis(
    void *padState, const void *packet, unsigned int packetLength);

/* padGetHeldMask_Metropolis  22 instructions
 * contract : return the prior frame's held-button mask from the seven-slot ring
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the signed cursor is trusted to keep `(cursor+6)%7` nonnegative
 *
 * ## NULL SELECTS THE SHARED PAD AT 0X225900
 */
int padGetHeldMask_Metropolis(void *padState)
{
    unsigned char *pad = padState != 0
        ? (unsigned char *)padState : g_defaultPadState_Metropolis;
    int cursor = *(int *)(pad + 0x34C);

    return *(int *)(pad + 0x354 + ((cursor + 6) % 7) * 4);
}

/* padGetPressedMask_Metropolis  41 instructions
 * contract : derive newly pressed buttons from startup snapshots or adjacent
 *            held-mask ring entries according to the history mode
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : modes below zero take the same direct-snapshot arm as mode zero;
 *            signed cursor modulo assumes a normal ring cursor
 *
 * ## MODE ONE COMPARES +0X1A0 AGAINST CURRENT; MODE TWO-PLUS COMPARES RING SLOTS
 */
int padGetPressedMask_Metropolis(void *padState)
{
    unsigned char *pad = padState != 0
        ? (unsigned char *)padState : g_defaultPadState_Metropolis;
    int mode = *(int *)(pad + 0x350);

    if (mode < 2) {
        if (mode == 1) {
            int cursor = *(int *)(pad + 0x34C);
            unsigned int current = *(unsigned int *)(
                pad + 0x354 + ((cursor + 6) % 7) * 4);

            return (int)(~*(unsigned int *)(pad + 0x1A0) & current);
        }
        return *(int *)(pad + 0x1A4);
    } else {
        int cursor = *(int *)(pad + 0x34C);
        unsigned int previous = *(unsigned int *)(
            pad + 0x354 + ((cursor + 5) % 7) * 4);
        unsigned int current = *(unsigned int *)(
            pad + 0x354 + ((cursor + 6) % 7) * 4);

        return (int)(~previous & current);
    }
}

/* padGetReleasedMask_Metropolis  41 instructions
 * contract : derive newly released buttons from startup snapshots or adjacent
 *            held-mask ring entries according to the history mode
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : modes below zero take the same direct-snapshot arm as mode zero;
 *            signed cursor modulo assumes a normal ring cursor
 *
 * ## MODE ONE COMPARES CURRENT AGAINST +0X1A0; MODE TWO-PLUS REVERSES PRESS LOGIC
 */
int padGetReleasedMask_Metropolis(void *padState)
{
    unsigned char *pad = padState != 0
        ? (unsigned char *)padState : g_defaultPadState_Metropolis;
    int mode = *(int *)(pad + 0x350);

    if (mode < 2) {
        if (mode == 1) {
            int cursor = *(int *)(pad + 0x34C);
            unsigned int current = *(unsigned int *)(
                pad + 0x354 + ((cursor + 6) % 7) * 4);

            return (int)(~current & *(unsigned int *)(pad + 0x1A0));
        }
        return *(int *)(pad + 0x1A8);
    } else {
        int cursor = *(int *)(pad + 0x34C);
        unsigned int current = *(unsigned int *)(
            pad + 0x354 + ((cursor + 6) % 7) * 4);
        unsigned int previous = *(unsigned int *)(
            pad + 0x354 + ((cursor + 5) % 7) * 4);

        return (int)(~current & previous);
    }
}

/* padRingSawTwoMasksClose_Metropolis  38 instructions
 * contract : find both masks in one lookback window and require their ages to
 *            differ by strictly less than the supplied maximum
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : padState is a Ghidra-dropped fifth integer lane in $t0; retail's
 *            conditional trapping neg overflows/traps for an INT_MIN delta
 *
 * ## BOTH SEARCHES SHARE LOOKBACK/PAD STATE BUT WRITE INDEPENDENT AGE LOCALS
 */
int padRingSawTwoMasksClose_Metropolis(
    int firstMask, int secondMask, int lookbackFrames, int maxAgeDelta,
    void *padState)
{
    int firstAge;
    int secondAge;
    int difference;

    if (vaPadRingBitsOn_Metropolis(
            firstMask, lookbackFrames, &firstAge, padState) == 0)
        return 0;
    if (vaPadRingBitsOn_Metropolis(
            secondMask, lookbackFrames, &secondAge, padState) == 0)
        return 0;

    difference = firstAge - secondAge;
    if (difference < 1)
        difference = -difference;
    return difference < maxAgeDelta;
}

/* padUpdateFromCachedPacket_Metropolis  27 instructions
 * contract : advance cached pad snapshots and consume one valid cached raw packet
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : packet-length nibble is capped at 20; invalid/no packet leaves the
 *            newly cleared fields and copied snapshots in place
 *
 * ## RAW UPDATE REQUIRES +0X198 NONZERO AND STATUS BYTE +0X574 EQUAL ZERO
 */
void padUpdateFromCachedPacket_Metropolis(void *padState)
{
    unsigned char *pad = (unsigned char *)padState;

    *(int *)(pad + 0x1A0) = 0;
    *(int *)(pad + 0x1AC) = *(int *)(pad + 0x348);
    *(int *)(pad + 0x1BC) = *(int *)(pad + 0x1B0);
    *(int *)(pad + 0x1B0) = 0;
    if (*(int *)(pad + 0x198) != 0 && pad[0x574] == 0) {
        unsigned int packetLength = (pad[0x575] & 0xFu) * 2u + 2u;

        if (packetLength > 20u)
            packetLength = 20u;
        padUpdateFromRawPacket_Metropolis(
            padState, pad + 0x574, packetLength);
    }
}

/* padMapMaskForControlScheme_Metropolis  26 instructions
 * contract : remap three button masks when the selected control-option byte is set
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : controlOffset is added directly to 0x1a5a34 without bounds checking
 *
 * ## ENABLED MAP IS 4->1, 8->2, AND 0X40->0X44; ALL OTHER MASKS PASS THROUGH
 */
int padMapMaskForControlScheme_Metropolis(
    int buttonMask, int controlOffset)
{
    if (D_1A5A34[controlOffset] != 0) {
        if (buttonMask == 8)
            return 2;
        if (buttonMask == 4)
            return 1;
        if (buttonMask == 0x40)
            return 0x44;
    }
    return buttonMask;
}
