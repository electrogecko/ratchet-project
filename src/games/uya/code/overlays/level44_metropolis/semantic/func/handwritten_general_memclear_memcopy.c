/* Hand-written general clear/copy primitives
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"
#include <stdint.h>

typedef struct GeneralMemoryQword {
    unsigned char bytes[16];
} GeneralMemoryQword;

static uintptr_t generalMemoryAddress(unsigned int address)
{
    return (uintptr_t)address;
}

/* memClear_Metropolis  48 instructions
 * contract : clear an even-sized range by peeling 2/4/8 bytes to qword alignment,
 *            clearing two qwords per main pass, then peeling 8/4/2-byte tail pieces
 * confidence: high
 *            and a branch-likely final halfword store
 * matchable: NO -- hand-written trapping add/addi, explicit sd/sq schedule,
 *            and a branch-likely final halfword store
 * risks    : destination/end must be even and each alignment peel must fit; malformed
 *            size/alignment can overrun, trap, or make the qword loop non-terminating
 *
 * ## THERE IS NO BYTE PEEL
 *
 * Retail tests destination bits 1, 2, and 3 only. The final bnel writes one halfword
 * when the cursor differs from the exact end; odd addresses or lengths are outside
 * this primitive's contract.
 */
void memClear_Metropolis(void *destinationPointer, int byteCount)
{
    unsigned int cursor = (unsigned int)(uintptr_t)destinationPointer;
    unsigned int end = cursor + (unsigned int)byteCount;
    unsigned int end16 = end & ~15u;
    unsigned int end8 = end & ~7u;
    unsigned int end4 = end & ~3u;
    GeneralMemoryQword zeroQword = {{0}};

    if ((cursor & 2u) != 0) {
        *(unsigned short *)generalMemoryAddress(cursor) = 0;
        cursor += 2;
    }
    if ((cursor & 4u) != 0) {
        *(unsigned int *)generalMemoryAddress(cursor) = 0;
        cursor += 4;
    }
    if ((cursor & 8u) != 0) {
        *(unsigned long long *)generalMemoryAddress(cursor) = 0;
        cursor += 8;
    }

    while (cursor != end16) {
        *(GeneralMemoryQword *)generalMemoryAddress(cursor) = zeroQword;
        cursor += 16;
        if (cursor == end16)
            break;
        *(GeneralMemoryQword *)generalMemoryAddress(cursor) = zeroQword;
        cursor += 16;
    }
    if (cursor != end8) {
        *(unsigned long long *)generalMemoryAddress(cursor) = 0;
        cursor += 8;
    }
    if (cursor != end4) {
        *(unsigned int *)generalMemoryAddress(cursor) = 0;
        cursor += 4;
    }
    if (cursor != end)
        *(unsigned short *)generalMemoryAddress(cursor) = 0;
}

/* memCopy_Metropolis  40 instructions
 * contract : return on zero length; otherwise choose forward byte copies unless
 *            source, destination, and end are all word-aligned, upgrading to
 *            qword copies only when all three are qword-aligned
 * confidence: high
 * matchable: NO -- hand-written trapping add/addi plus aligned R5900 lq/sq
 * risks    : nonzero length must be an exact multiple of the selected quantum;
 *            overlap is forward-copy, and invalid counts can make the loop diverge
 *
 * ## ALIGNMENT INCLUDES THE DESTINATION END POINTER
 *
 * A word-aligned source/destination pair still falls back to bytes when the end is
 * not word-aligned. Qword selection likewise requires `(dst|src|end)&0xf == 0`.
 */
void memCopy_Metropolis(
    void *destinationPointer, const void *sourcePointer, int byteCount)
{
    unsigned int destination =
        (unsigned int)(uintptr_t)destinationPointer;
    unsigned int source = (unsigned int)(uintptr_t)sourcePointer;
    unsigned int end = destination + (unsigned int)byteCount;
    unsigned int alignment;

    if (byteCount == 0)
        return;
    alignment = destination | source | end;
    if ((alignment & 0x0Fu) == 0) {
        do {
            GeneralMemoryQword value =
                *(const GeneralMemoryQword *)generalMemoryAddress(source);
            source += 16;
            *(GeneralMemoryQword *)generalMemoryAddress(destination) = value;
            destination += 16;
        } while (destination != end);
    } else if ((alignment & 3u) == 0) {
        do {
            unsigned int value =
                *(const unsigned int *)generalMemoryAddress(source);
            source += 4;
            *(unsigned int *)generalMemoryAddress(destination) = value;
            destination += 4;
        } while (destination != end);
    } else {
        do {
            unsigned char value =
                *(const unsigned char *)generalMemoryAddress(source);
            source += 1;
            *(unsigned char *)generalMemoryAddress(destination) = value;
            destination += 1;
        } while (destination != end);
    }
}
