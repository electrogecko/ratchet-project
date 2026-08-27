/* Save-buffer checksum, build/cache/apply, and dirty-write helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"
#include <stdint.h>

extern unsigned char g_saveChunkDescriptors_Metropolis[];       /* 0x3b6b48 */
extern unsigned char g_saveProfileSummaryTable_Metropolis[];    /* 0x1a4560 */
extern int g_saveCurrentProfileIndex_Metropolis;                 /* 0x1a46ac */
extern int g_saveChangedChunkCount_Metropolis;                   /* 0x243200 */
extern unsigned char g_saveDirtyChunkDescriptors_Metropolis[];   /* 0x243208 */
extern unsigned char g_saveIoContext_Metropolis[];               /* 0x2404a0 */
extern int g_saveSelectedCard_Metropolis;                         /* 0x1a46a8 */
extern int g_saveWritePhase_Metropolis;                           /* 0x1a46bc */
extern int g_saveIoState_Metropolis;                              /* 0x1a46c4 */
extern int g_saveIoCard_Metropolis;                               /* 0x1a46c8 */
extern void *g_saveWriteBuffer_Metropolis;                        /* 0x1a46d4 */
extern int g_saveDirtyWriteRequested_Metropolis;                  /* 0x1a46dc */
extern unsigned char g_saveBuildBuffer_Metropolis[];              /* 0x21e3e0 */

extern int saveBufferMeasureChunkList_Metropolis(
    const unsigned char *descriptors);
extern int saveBufferValidateChecksum_Metropolis(
    const unsigned char *buffer);
extern void memFill32_Metropolis(void *destination, int value, int bytes);
extern void memCopy_Metropolis(
    void *destination, const void *source, int bytes);
extern int saveBufferPayloadDiffers_Metropolis(
    const void *destination, const void *source, int bytes);      /* 0x11d2ec */
extern void saveIoPrepareContext_Metropolis(void *context);       /* 0x139328 */
extern void saveIoRefreshContext_Metropolis(void *context);       /* 0x192508 */

unsigned int saveBufferComputeChecksum_Metropolis(
    const void *data, int length);
int saveBufferBuildFromChunkList_Metropolis(
    void *destination, int sourceIndex, const void *descriptorList);

static unsigned int saveAlign4(unsigned int value)
{
    return (value + 3u) & ~3u;
}

/* saveBufferComputeChecksum_Metropolis  42 instructions
 * contract : reject unsigned lengths larger than the canonical chunk-list size;
 *            otherwise run eight high-bit-first 0x1f45 steps per byte from seed
 *            0xedb88320 and return the low 16 bits
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : canonical descriptors terminate only on zero source; data+length
 *            and all byte reads follow retail 32-bit unsigned pointer arithmetic
 *
 * ## ZERO LENGTH RETURNS 0x8320, NOT ZERO
 *
 * The full seed is installed before the empty-range test. Only a length exceeding
 * the measured maximum returns zero; negative lengths fail that unsigned bound too.
 */
unsigned int saveBufferComputeChecksum_Metropolis(
    const void *dataPointer, int length)
{
    const unsigned char *data = (const unsigned char *)dataPointer;
    unsigned int maximum = (unsigned int)
        saveBufferMeasureChunkList_Metropolis(g_saveChunkDescriptors_Metropolis);
    uintptr_t cursor;
    uintptr_t end;
    unsigned int checksum;

    if ((unsigned int)length > maximum)
        return 0;

    cursor = (uintptr_t)data;
    end = (uintptr_t)((unsigned int)cursor + (unsigned int)length);
    checksum = 0xEDB88320u;
    while ((unsigned int)cursor < (unsigned int)end) {
        int bit;

        checksum ^= (unsigned int)*(const unsigned char *)cursor << 8;
        cursor = (uintptr_t)((unsigned int)cursor + 1u);
        for (bit = 7; bit >= 0; --bit) {
            if ((checksum & 0x8000u) != 0)
                checksum = (checksum << 1) ^ 0x1F45u;
            else
                checksum <<= 1;
        }
    }
    return checksum & 0xFFFFu;
}

/* saveBufferBuildFromChunkList_Metropolis  69 instructions
 * contract : serialize 16-byte descriptors as {id,size,payload}, align each
 *            payload to four, append {-1,0}, checksum the serialized stream,
 *            write the eight-byte header, and return total bytes including header
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : descriptor source/size arithmetic and destination capacity are trusted;
 *            32-bit address multiplication/addition deliberately wraps like retail
 *
 * ## CHUNK ID 6000 IS ZERO-FILLED INSTEAD OF COPIED
 *
 * For every other chunk, source is descriptor[0] + sourceIndex*descriptor[1].
 * Header size includes the eight-byte terminator but excludes the header itself.
 */
int saveBufferBuildFromChunkList_Metropolis(
    void *destinationPointer, int sourceIndex,
    const void *descriptorListPointer)
{
    unsigned char *destination = (unsigned char *)destinationPointer;
    const unsigned char *descriptor =
        (const unsigned char *)descriptorListPointer;
    unsigned char *cursor = destination + 8;
    unsigned int serializedSize = 0;

    while (*(const unsigned int *)(descriptor + 0x00) != 0) {
        unsigned int sourceAddress =
            *(const unsigned int *)(descriptor + 0x00);
        int payloadSize = *(const int *)(descriptor + 0x04);
        int chunkId = *(const int *)(descriptor + 0x08);
        unsigned int source = sourceAddress +
            (unsigned int)sourceIndex * (unsigned int)payloadSize;

        *(int *)(cursor + 0x00) = chunkId;
        *(int *)(cursor + 0x04) = payloadSize;
        cursor += 8;
        serializedSize += 8u;
        if (chunkId == 6000) {
            memFill32_Metropolis(cursor, 0, payloadSize);
        } else {
            memCopy_Metropolis(
                cursor, (const void *)(uintptr_t)source, payloadSize);
        }
        cursor += (unsigned int)payloadSize;
        cursor = (unsigned char *)(uintptr_t)
            saveAlign4((unsigned int)(uintptr_t)cursor);
        serializedSize = saveAlign4(
            serializedSize + (unsigned int)payloadSize);
        descriptor += 0x10;
    }

    *(int *)(cursor + 0x00) = -1;
    *(int *)(cursor + 0x04) = 0;
    serializedSize += 8u;
    *(unsigned int *)(destination + 0x04) =
        saveBufferComputeChecksum_Metropolis(
            destination + 8, (int)serializedSize);
    *(unsigned int *)(destination + 0x00) = serializedSize;
    return (int)(serializedSize + 8u);
}

/* saveBufferCacheProfileSummary_Metropolis  46 instructions
 * contract : validate the save but always cache selected fields into summary
 *            [card*0xa0 + slot*0x1c], storing invalid flag !checksumValid
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : retail uses unaligned ldl/ldr/sdl/sdr for the final eight-byte field;
 *            caller indices and buffer length are trusted even when checksum fails
 *
 * ## INVALID INPUT STILL POPULATES EVERY SUMMARY FIELD
 */
void saveBufferCacheProfileSummary_Metropolis(
    const void *saveBufferPointer, int cardIndex, int slotIndex)
{
    const unsigned char *saveBuffer =
        (const unsigned char *)saveBufferPointer;
    unsigned char *summary = g_saveProfileSummaryTable_Metropolis +
        cardIndex * 0xA0 + slotIndex * 0x1C;
    int valid = saveBufferValidateChecksum_Metropolis(saveBuffer);

    *(int *)(summary + 0x48) = valid == 0;
    *(unsigned int *)(summary + 0x30) =
        *(const unsigned int *)(saveBuffer + 0x10);
    *(unsigned int *)(summary + 0x34) =
        *(const unsigned int *)(saveBuffer + 0x1C);
    *(unsigned int *)(summary + 0x38) =
        *(const unsigned char *)(saveBuffer + 0x4E);
    *(unsigned int *)(summary + 0x3C) =
        *(const unsigned int *)(saveBuffer + 0xA4);
    *(unsigned long long *)(summary + 0x40) =
        *(const unsigned long long *)(saveBuffer + 0xB0);
}

/* saveBufferApplyChangedChunks_Metropolis  164 instructions
 * contract : validate, clear expected statuses, match incoming chunks by id,
 *            classify size relation, count changed payloads, copy all non-6000
 *            matches, accumulate structural/status mismatches, and return the count
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : incoming end/record sizes and expected source addresses are trusted;
 *            status-stop id is read eight bytes beyond the terminating record
 *
 * ## INVALID CHECKSUM RETURNS ONE WITHOUT TOUCHING STATUS OR PROFILE ACCUMULATOR
 *
 * ## STATUS: 1 EXACT, -1 INCOMING SHORT, -2 INCOMING LONG
 *
 * Copy/compare length is min(incoming,expected). Chunk 6000 is compared but not
 * copied. Its serialized-size accounting uses incoming size; ordinary matches use
 * copy size. Unmatched chunks add one immediately and can add another through the
 * final measured-size mismatch.
 *
 * ## THE POST-STREAM WORD IS A STOP ID FOR STATUS ACCOUNTING
 *
 * After parsing stops, retail advances the incoming cursor by eight and reads that
 * word. Expected statuses <=0 are counted only before the descriptor carrying that
 * stop id; the stop descriptor itself is not checked.
 */
int saveBufferApplyChangedChunks_Metropolis(
    const void *saveBufferPointer, const void *saveBufferEndPointer,
    int destinationIndex, void *expectedChunksPointer)
{
    const unsigned char *saveBuffer =
        (const unsigned char *)saveBufferPointer;
    const unsigned char *saveBufferEnd =
        (const unsigned char *)saveBufferEndPointer;
    unsigned char *expectedChunks =
        (unsigned char *)expectedChunksPointer;
    const unsigned char *incoming;
    unsigned int matchedSerializedSize;
    int mismatches;

    if (saveBufferValidateChecksum_Metropolis(saveBuffer) == 0)
        return 1;

    incoming = saveBuffer + 8;
    mismatches = 0;
    matchedSerializedSize = 8;
    if (*(unsigned int *)(expectedChunks + 0x00) != 0) {
        unsigned char *clear = expectedChunks;

        do {
            *(int *)(clear + 0x0C) = 0;
            clear += 0x10;
        } while (*(unsigned int *)(clear + 0x00) != 0);
    }

    while ((uintptr_t)incoming < (uintptr_t)saveBufferEnd &&
           *(const int *)(incoming + 0x00) != -1) {
        int incomingId = *(const int *)(incoming + 0x00);
        int incomingSize = *(const int *)(incoming + 0x04);
        unsigned char *expected = expectedChunks;

        while (*(unsigned int *)(expected + 0x00) != 0 &&
               *(int *)(expected + 0x08) != incomingId) {
            expected += 0x10;
        }

        if (*(unsigned int *)(expected + 0x00) == 0) {
            ++mismatches;
        } else {
            unsigned int sourceAddress =
                *(unsigned int *)(expected + 0x00);
            int expectedSize = *(int *)(expected + 0x04);
            unsigned int destinationAddress = sourceAddress +
                (unsigned int)destinationIndex * (unsigned int)expectedSize;
            unsigned char *destination =
                (unsigned char *)(uintptr_t)destinationAddress;
            int copySize;

            if (incomingSize == expectedSize) {
                copySize = expectedSize;
                *(int *)(expected + 0x0C) = 1;
            } else if (incomingSize < expectedSize) {
                copySize = incomingSize;
                *(int *)(expected + 0x0C) = -1;
            } else {
                copySize = expectedSize;
                *(int *)(expected + 0x0C) = -2;
            }

            if (saveBufferPayloadDiffers_Metropolis(
                    destination, incoming + 8, copySize) != 0) {
                g_saveChangedChunkCount_Metropolis =
                    g_saveChangedChunkCount_Metropolis + 1;
            }
            if (*(int *)(expected + 0x08) != 6000) {
                memCopy_Metropolis(destination, incoming + 8, copySize);
                matchedSerializedSize += 8u + saveAlign4((unsigned int)copySize);
            } else {
                matchedSerializedSize +=
                    8u + saveAlign4((unsigned int)incomingSize);
            }
        }

        incoming += 8u + saveAlign4(
            (unsigned int)*(const int *)(incoming + 0x04));
    }

    matchedSerializedSize += 8u;
    if (matchedSerializedSize != (unsigned int)
            saveBufferMeasureChunkList_Metropolis(expectedChunks)) {
        ++mismatches;
    }

    incoming += 8;
    if (*(unsigned int *)(expectedChunks + 0x00) != 0) {
        int stopId = *(const int *)(incoming + 0x00);

        if (*(int *)(expectedChunks + 0x08) != stopId) {
            unsigned char *expected = expectedChunks;

            for (;;) {
                if (*(int *)(expected + 0x0C) < 1)
                    ++mismatches;
                expected += 0x10;
                if (*(unsigned int *)(expected + 0x00) == 0 ||
                    *(int *)(expected + 0x08) == stopId) {
                    break;
                }
            }
        }
    }

    *(int *)(g_saveProfileSummaryTable_Metropolis + 0x24 +
             g_saveCurrentProfileIndex_Metropolis * 0xA0) += mismatches;
    return mismatches;
}

/* saveBufferStartDirtyWriteIfNeeded_Metropolis  52 instructions
 * contract : always prepare/refresh save context; with selected card, optionally
 *            build the shared buffer and transition idle state to opcode 0x22,
 *            then report whether live state equals 0x22
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : shared save state can be mutated by both context calls and builder;
 *            all retail gates reload the live globals at their use points
 *
 * ## BUILD RECHECKS IDLE STATE BEFORE PUBLISHING OPCODE AND CARD
 */
int saveBufferStartDirtyWriteIfNeeded_Metropolis(void)
{
    saveIoPrepareContext_Metropolis(g_saveIoContext_Metropolis);
    saveIoRefreshContext_Metropolis(g_saveIoContext_Metropolis);

    if (g_saveSelectedCard_Metropolis == -1)
        return 0;
    if (g_saveDirtyWriteRequested_Metropolis != 0 &&
        g_saveWritePhase_Metropolis < 3 &&
        g_saveIoState_Metropolis < 0) {
        g_saveWriteBuffer_Metropolis = g_saveBuildBuffer_Metropolis;
        saveBufferBuildFromChunkList_Metropolis(
            g_saveBuildBuffer_Metropolis, 0,
            g_saveDirtyChunkDescriptors_Metropolis);
        if (g_saveIoState_Metropolis < 0) {
            g_saveIoState_Metropolis = 0x22;
            g_saveIoCard_Metropolis = g_saveSelectedCard_Metropolis;
        }
    }
    return g_saveIoState_Metropolis == 0x22;
}
