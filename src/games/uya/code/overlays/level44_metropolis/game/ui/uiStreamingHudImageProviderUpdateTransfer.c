// shelf-compile-profile: opt_stack

typedef struct { unsigned offset; int size; } Frame;
typedef struct {
    int state;
    int pad[2];
    void *buffer, *output;
    Frame *frames;
    unsigned base;
    int index;
} Provider;

extern short D_2257E4[];
extern int assetStartAsyncTransfer_Metropolis(void *, const void *, int);
extern void assetDecompressWadPayload_Metropolis(void *, void *);

int uiStreamingHudImageProviderUpdateTransfer_Metropolis(Provider *p)
{
    int state = p->state;
    /* Keeping the XOR results explicit preserves the branch delay slots. */
    int code = state ^ 16;

    if (!code) {
        if (!D_2257E4[0]) {
            Frame *frame = (Frame *)(p->index * sizeof(Frame) + (unsigned)p->frames);

            assetStartAsyncTransfer_Metropolis(p->buffer,
                (const void *)(frame->offset + p->base), frame->size);
            p->state = 4;
        }
    } else if (!(code = state ^ 8)) {
        if (!D_2257E4[0])
            p->state = 1;
    } else if (!(code = state ^ 4)) {
        if (!D_2257E4[0]) {
            if (p->output)
                assetDecompressWadPayload_Metropolis(p->buffer, p->output);
            p->state = 2;
        }
    }
    return 1;
}
