typedef struct StreamDecodeWorkQueue {
    char *data;
    char *entries;
    volatile int head;
    volatile int count;
    int capacity;
} StreamDecodeWorkQueue;

extern StreamDecodeWorkQueue *D_00249260;
extern char D_00245958[], D_00245940[];
extern void streamCopyYieldThread_Metropolis(void);
extern void *streamDecodeWorkQueueGetFreeData_Metropolis(StreamDecodeWorkQueue *queue);
extern int func_143290(char *stream, void *dst, int width);
extern void streamCopyAssertMessageNoop_Metropolis(void *message);
extern void streamCopyBuildTextureUploadPacketList_Metropolis(char *list, char *data, int page, int width, int height);
extern void streamDecodeWorkQueueSubmit_Metropolis(StreamDecodeWorkQueue *queue);
extern int func_143360(char *stream);
extern int streamReaderGetState_Metropolis(char *stream);
extern int func_11E718(const char *message, ...);
extern void func_1432E0(char *stream);

int streamDecodeThreadLoop_Metropolis(char *stream)
{
    int status = 1;
    void *dst;

    while (!func_143360(stream)) {
        if (streamReaderGetState_Metropolis(stream) == 1) {
            status = -1;
            func_11E718(D_00245940);
            break;
        }
        while (!(dst = streamDecodeWorkQueueGetFreeData_Metropolis(D_00249260)))
            streamCopyYieldThread_Metropolis();
        if (func_143290(stream, dst, 832) < 0)
            streamCopyAssertMessageNoop_Metropolis(D_00245958);
        /* Build both upload lists for each queue slot on the first frame. */
        if (!((int *)stream)[2]) {
            int w = ((int *)stream)[0];
            int h = ((int *)stream)[1];
            int i;
            for (i = 0; i < D_00249260->capacity; i++) {
                streamCopyBuildTextureUploadPacketList_Metropolis(
                    D_00249260->entries + i * 0x27E40 + 64, D_00249260->data + i * 0xD0000, 0, w, h);
                streamCopyBuildTextureUploadPacketList_Metropolis(
                    D_00249260->entries + i * 0x27E40 + 0x13F40, D_00249260->data + i * 0xD0000, 1, w, h);
            }
        }
        streamDecodeWorkQueueSubmit_Metropolis(D_00249260);
        streamCopyYieldThread_Metropolis();
    }
    func_1432E0(stream);
    return status;
}
