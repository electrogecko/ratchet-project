/* shelf-compile-profile: g8_opt_stack */
typedef unsigned char u8;
typedef unsigned int u32;

struct TexPair {
    short t0;
    short t1;
};

struct MatEntry {
    u8 pad0[0x13];
    u8 texIdx;
    u8 pad14[0x20 - 0x14];
    u32 reg20;
    u8 pad24[0x30 - 0x24];
    u32 reg30;
    u8 pad34[0x40 - 0x34];
};

struct Inner {
    int count;
    int count2;
    u8 pad8[8];
    u8 data[1];
};

struct SubMesh {
    u8 pad0[0x10];
    struct Inner inner;
};

struct ChunkSub {
    struct SubMesh *sm;
    u32 pad4;
};

struct Chunk {
    u8 pad0[0x28];
    short count;
    u8 pad2A[0x40 - 0x2A];
    struct ChunkSub sub[1];
};

extern int D_2B4C60[];
extern struct Chunk *D_2B31E0[];
extern struct TexPair D_2B4760[];

void gfxPatchWorldMaterialTextureRegs_Metropolis(void) {
    int *p = D_2B4C60;
    while (*p >= 0) {
        struct Chunk *c = D_2B31E0[*p];
        int i;
        for (i = 0; i < c->count; i++) {
            struct Inner *in = &c->sub[i].sm->inner;
            struct MatEntry *m = (struct MatEntry *)((u8 *)in + in->count2 * 16 + 0x10);
            int j;
            for (j = 0; j < in->count; j++, m++) {
                struct TexPair *tp = &D_2B4760[m->texIdx];
                if (tp->t0 != 0) {
                    m->reg30 = (m->reg30 & 0xFFFFC000) | tp->t0;
                }
                if (tp->t1 != 0) {
                    m->reg20 = (m->reg20 & 0xFFFFC000) | tp->t1;
                }
            }
        }
        p++;
    }
}
