/* Small save-buffer sizing and checksum helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned int saveBufferComputeChecksum_Metropolis(
    const void *payload, int size);

/* saveBufferMeasureChunkList_Metropolis  14 instructions
 * contract : measure 16-byte descriptors as aligned payload records plus header/trailer
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : descriptor list requires a zero first word terminator
 *
 * ## SUMS EIGHT-BYTE RECORD HEADERS AND FOUR-BYTE-ALIGNED PAYLOADS
 */
int saveBufferMeasureChunkList_Metropolis(const unsigned char *descriptors)
{
    int size = 8;

    while (*(const unsigned int *)(descriptors + 0x00) != 0) {
        size += 8 + *(const int *)(descriptors + 0x04);
        size = (size + 3) & ~3;
        descriptors += 0x10;
    }
    return size + 8;
}

/* saveBufferValidateChecksum_Metropolis  15 instructions
 * contract : reject zero stored checksums; otherwise compare checksum(payload,size)
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : header-provided size is trusted
 *
 * ## VALIDATES THE PAYLOAD BEGINNING IMMEDIATELY AFTER THE EIGHT-BYTE HEADER
 */
int saveBufferValidateChecksum_Metropolis(const unsigned char *buffer)
{
    int size = *(const int *)(buffer + 0x00);
    unsigned int stored = *(const unsigned int *)(buffer + 0x04);

    if (stored == 0)
        return 0;
    return saveBufferComputeChecksum_Metropolis(buffer + 0x08, size) == stored;
}
