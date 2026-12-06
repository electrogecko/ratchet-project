/* shelf-compile-profile: g8_opt_stack */
typedef unsigned char u8;
typedef struct {
    u8 pad0[0x11];
    u8 unk11;
    u8 unk12;
    u8 pad13[9];
    void *unk1C[1];
} AnimSeq;
typedef struct {
    u8 pad0[0x48];
    AnimSeq *unk48[1];
} MobyClass;
typedef struct {
    u8 pad0[0x24];
    MobyClass *unk24;
    u8 pad28[0x18];
    u8 unk40;
    u8 unk41;
    u8 unk42;
    u8 unk43;
    u8 pad44[0x14];
    void *unk58;
    void *unk5C;
    u8 pad60[0xC];
    u8 unk6C;
    u8 pad6D;
    u8 unk6E;
} Moby;
typedef struct {
    u8 pad0[0x800];
} Seq2048;
extern Seq2048 D_2657C0[];

void mobyAnimRefreshFramePointers_Metropolis(Moby *t0) {
    if (t0->unk42 != 0xFF) {
        MobyClass *a0 = t0->unk24;
        t0->unk58 = a0->unk48[t0->unk42]->unk1C[t0->unk40];
        t0->unk6E = a0->unk48[t0->unk42]->unk12;
        t0->unk6C = a0->unk48[t0->unk42]->unk11;
    } else {
        t0->unk6C = t0->unk42;
        t0->unk6E = 0;
        t0->unk58 = &D_2657C0[t0->unk40];
    }
    t0->unk5C = t0->unk24->unk48[t0->unk43]->unk1C[t0->unk41];
}
