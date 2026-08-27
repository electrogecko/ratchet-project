/* Stream decode producer loop (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct StreamDecodeWorkQueue {
    unsigned char *dataBase;
    unsigned char *entryBase;
    int writeIndex;
    int readyCount;
    int capacity;
} StreamDecodeWorkQueue;

extern int streamReaderPlatformShouldStop_Metropolis(void *reader);          /* 0x143360 */
extern int streamReaderPlatformRead_Metropolis(
    void *reader, void *destination, int size);                              /* 0x143290 */
extern void streamReaderPlatformClose_Metropolis(void *reader);             /* 0x1432e0 */
extern int streamReaderGetState_Metropolis(void *reader);                    /* 0x4cec28 */
extern void *streamDecodeWorkQueueGetFreeData_Metropolis(
    StreamDecodeWorkQueue *queue);                                          /* 0x4cf2e8 */
extern void streamDecodeWorkQueueSubmit_Metropolis(
    StreamDecodeWorkQueue *queue);                                          /* 0x4cf278 */
extern void streamCopyYieldThread_Metropolis(void);                          /* 0x4cc380 */
extern void streamCopyAssertMessageNoop_Metropolis(const char *message);     /* 0x4cc638 */
extern void streamCopyBuildTextureUploadPacketList_Metropolis(
    void *packet, unsigned int textureBase, int bufferIndex,
    int height, int width);                                                  /* 0x4cd1b0 */
extern void streamCopyLog_Metropolis(const char *message);                   /* 0x11e718 */

extern StreamDecodeWorkQueue *g_streamDecodeWorkQueue_Metropolis;           /* 0x249260 */
extern const char g_streamDecodeAborted_Metropolis[];                        /* 0x245940 */
extern const char g_streamDecodeReadError_Metropolis[];                      /* 0x245958 */

#define STREAM_DECODE_DATA_STRIDE  0xD0000
#define STREAM_DECODE_ENTRY_STRIDE 0x27E40

/* streamDecodeThreadLoop  420 bytes / 105 instructions
 * contract : (reader) -> one on ordinary stop, minus one on reader state one
 * confidence: high -- loop order, free-slot wait, read failure path, both packet lists, and exits are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : platform reader calls and the two reader dimensions retain neutral names pending their ABI
 *
 * ## A FAILED HEADER READ STILL SUBMITS THE QUEUE ENTRY
 *
 * Each iteration tests platform stop first, then reader state. State one logs "aborted", changes
 * the eventual result to minus one, closes, and exits. Otherwise retail waits for a free queue
 * slot, yielding after every failed lookup, and requests 0x340 bytes into it.
 *
 * A negative read result only calls the assertion no-op; execution continues. When reader +8 is
 * zero, two upload-packet lists are built for every queue slot, not merely the current write slot.
 * Each pair shares one 0xd0000-byte data region and uses entry offsets +0x40 and +0x13f40.
 * Retail submits the entry and yields even after read failure, then returns to the stop checks.
 */
int streamDecodeThreadLoop_Metropolis(unsigned char *reader)
{
    int result = 1;

    for (;;) {
        void *freeData;

        if (streamReaderPlatformShouldStop_Metropolis(reader) != 0)
            break;
        if (streamReaderGetState_Metropolis(reader) == 1) {
            result = -1;
            streamCopyLog_Metropolis(g_streamDecodeAborted_Metropolis);
            break;
        }

        while ((freeData = streamDecodeWorkQueueGetFreeData_Metropolis(
                    g_streamDecodeWorkQueue_Metropolis)) == 0) {
            streamCopyYieldThread_Metropolis();
        }

        if (streamReaderPlatformRead_Metropolis(reader, freeData, 0x340) < 0)
            streamCopyAssertMessageNoop_Metropolis(
                g_streamDecodeReadError_Metropolis);

        if (*(int *)(reader + 8) == 0) {
            int i;
            int height = *(int *)(reader + 0);
            int width = *(int *)(reader + 4);

            for (i = 0; i < g_streamDecodeWorkQueue_Metropolis->capacity; ++i) {
                unsigned char *entry =
                    g_streamDecodeWorkQueue_Metropolis->entryBase +
                    i * STREAM_DECODE_ENTRY_STRIDE;
                unsigned int textureBase =
                    (unsigned int)(g_streamDecodeWorkQueue_Metropolis->dataBase +
                                   i * STREAM_DECODE_DATA_STRIDE);

                streamCopyBuildTextureUploadPacketList_Metropolis(
                    entry + 0x40, textureBase, 0, height, width);
                streamCopyBuildTextureUploadPacketList_Metropolis(
                    entry + 0x13F40, textureBase, 1, height, width);
            }
        }

        streamDecodeWorkQueueSubmit_Metropolis(
            g_streamDecodeWorkQueue_Metropolis);
        streamCopyYieldThread_Metropolis();
    }

    streamReaderPlatformClose_Metropolis(reader);
    return result;
}
