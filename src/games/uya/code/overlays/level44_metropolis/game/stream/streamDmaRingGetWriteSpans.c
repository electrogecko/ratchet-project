/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef int s32;

typedef struct {
    u8 *buf;
    void *tags;
    s32 numTags;
    s32 u0c;
    s32 u10;
    s32 u14;
    s32 ringSize;
    u8 pad1c[0x24];
    s32 u40;
} StreamDmaRing;

extern void func_1262A0(s32);
extern void func_126280(s32);

void streamDmaRingGetWriteSpans_Metropolis(StreamDmaRing *ring, u8 **p0, s32 *s0, u8 **p1, s32 *s1) {
    s32 u10;
    s32 next;
    s32 u14;
    s32 rem;
    s32 avail;
    func_1262A0(ring->u40);
    u10 = ring->u10;
    next = u10 + 2;
    u14 = ring->u14;
    rem = (((ring->u0c + u10) << 11) + u14) % ring->ringSize;
    avail = ((ring->numTags - next) << 11) - u14;
    if (ring->ringSize - rem >= avail) {
        *p0 = ring->buf + rem;
        *s0 = avail;
        *p1 = 0;
        *s1 = 0;
    } else {
        *p0 = ring->buf + rem;
        *s0 = ring->ringSize - rem;
        *p1 = ring->buf;
        *s1 = avail - (ring->ringSize - rem);
    }
    func_126280(ring->u40);
}
