/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef long s64;

struct Span {
    s64 a;
    s64 b;
    s32 off;
    s32 len;
};

struct Ring {
    u32 buf;
    u32 tags;
    s32 numTags;
    s32 u0c;
    s32 u10;
    s32 u14;
    u8 pad18[0x2C];
    s32 u44;
    u8 pad48[8];
    struct Span *spans;
    s32 numSpans;
    s32 activeSpans;
    s32 headSpan;
};

extern void streamBuildDmaTag_Metropolis(u32 tag, u32 addr, s32 id, s32 qwc);
extern void streamWriteDmaChannel1Control_Metropolis(s32 val);

s32 streamDmaRingReset_Metropolis(struct Ring *ring) {
    s32 i;

    ring->u44 = 1;
    ring->u0c = 0;
    ring->u10 = 0;
    ring->u14 = 0;
    ring->activeSpans = 0;
    ring->headSpan = 0;
    for (i = 0; i < ring->numSpans; i++) {
        ring->spans[i].a = -1;
        ring->spans[i].b = -1;
        ring->spans[i].off = 0;
        ring->spans[i].len = 0;
    }
    for (i = 0; i < ring->numTags; i++) {
        streamBuildDmaTag_Metropolis(ring->tags + (i << 4), (ring->buf + (i << 11)) & 0x0FFFFFFF, 3, 0x80);
    }
    streamBuildDmaTag_Metropolis(ring->tags + (i << 4), ring->tags & 0x0FFFFFFF, 2, 0);
    *(volatile u32 *)0x1000B420 = 0;
    *(volatile u32 *)0x1000B410 = ring->buf & 0x0FFFFFFF;
    *(volatile u32 *)0x1000B430 = ring->tags & 0x0FFFFFFF;
    streamWriteDmaChannel1Control_Metropolis(5);
    return 1;
}
