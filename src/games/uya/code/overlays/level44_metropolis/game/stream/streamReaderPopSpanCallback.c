/* shelf-compile-profile: opt_stack_nosplit */
typedef unsigned char u8;
typedef struct {
    long f0;
    long f8;
    int f10;
    int f14;
} SpanEntry;
typedef struct {
    u8 pad0[8];
    long f8;
    long f10;
} OutSpan;
typedef struct {
    int pad[18];
    int f48;
} GlobalStream;
extern GlobalStream* D_0024928C;
void streamDmaRingPopSpan_Metropolis(void*, SpanEntry*);
int streamReaderPopSpanCallback_Metropolis(int a0, OutSpan* a1) {
    SpanEntry s;
    streamDmaRingPopSpan_Metropolis(&D_0024928C->f48, &s);
    a1->f8 = s.f0;
    a1->f10 = s.f8;
    return 1;
}
