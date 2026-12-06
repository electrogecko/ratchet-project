/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    short unk00;
    short unk02;
} MatPair;

typedef struct {
    u32 unk00;
    u8 pad04[0x1f];
    u8 unk23;
    u8 pad24[0xc];
    u32 unk30;
    u8 pad34[0x1c];
} TerrainMat;

typedef struct {
    TerrainMat* unk00;
    int unk04;
} TerrainChunk;

extern TerrainChunk D_002B6400[];
extern MatPair D_002B6100[];

void gfxPatchTerrainMaterialRegs_Metropolis(void) {
    TerrainChunk* p = D_002B6400;
    for (; p->unk00 != 0; p++) {
        int count = p->unk04;
        TerrainMat* q = p->unk00;
        int i;
        for (i = 0; i < count; i++, q++) {
            MatPair* m = &D_002B6100[q->unk23];
            if (m->unk00 != 0) {
                q->unk00 = (q->unk00 & 0xffffc000) | m->unk00;
            }
            if (m->unk02 != 0) {
                q->unk30 = (q->unk30 & 0xffffc000) | m->unk02;
            }
        }
    }
}
