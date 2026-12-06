/* shelf-compile-profile: opt_stack_nosplit */
typedef struct {
    long f0;
    long f8;
    int f10;
    int f14;
} SpanEntry;
typedef struct {
    int pad[18];
    int f48;
} StreamObj;
typedef struct {
    int pad[18];
    int f48;
} GlobalStream;
extern GlobalStream* D_0024928C;
int streamDmaRingQueueSpan_Metropolis(void*, SpanEntry*);
int streamReaderQueueSpan_Metropolis(StreamObj* a0, long a1, long a2, int a3, int t0) {
    SpanEntry s;
    s.f0 = a1;
    s.f8 = a2;
    s.f10 = a3 - a0->f48;
    s.f14 = t0;
    return streamDmaRingQueueSpan_Metropolis(&D_0024928C->f48, &s);
}
