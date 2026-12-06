/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

struct EvHdr {
    u32 pad0 : 4;
    u32 size : 6;
    u32 pad1 : 22;
};

extern void memCopy_Metropolis(u8 *dst, void *src, s32 len);

void guberEventWriteBytes_Metropolis(u8 *ev, void *src, s32 len) {
    struct EvHdr *hdr = (struct EvHdr *)ev;
    memCopy_Metropolis(ev + (*(u8 *)(ev + 0x54) + 0xC), src, len);
    *(u8 *)(ev + 0x54) += len;
    if (hdr->size < (u32)*(u8 *)(ev + 0x54)) {
        hdr->size = *(u8 *)(ev + 0x54);
    }
}
