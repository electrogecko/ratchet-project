typedef unsigned long u64;

typedef struct { // 0x10
    /* 0x000 */ int start;
    /* 0x004 */ int count;
    /* 0x008 */ float distance;
    /* 0x00c */ int flags;
} Terrain;

typedef struct { // 0x40
    /* 0x000 */ char pad[16];
    /* 0x010 */ char *data;
    /* 0x014 */ char space[8];
    /* 0x01c */ unsigned short offset;
    /* 0x01e */ char tail[10];
    /* 0x028 */ unsigned char count;
    /* 0x029 */ unsigned char extra[23];
} Block;

typedef struct { // 0x10
    /* 0x000 */ int unused;
    /* 0x004 */ short w;
    /* 0x006 */ short h;
    /* 0x008 */ short levels;
    /* 0x00a */ short palette;
    /* 0x00c */ short mip1;
    /* 0x00e */ short mip2;
} Texture;

typedef struct { // 0x24
    /* 0x000 */ char pad[32];
    /* 0x020 */ int base;
} Memory;

extern Memory D_001FC5D0;
extern Block *D_00249020;
extern int D_00249024, D_00264E98[];
extern float D_0024902C, D_00249030[];
extern void gfxRebuildTerrainLodCurve_Metropolis(void);

static __inline__ int leadingBits(int value)
{
    int count;
    __asm__ ("plzcw %0,%1" : "=r" (count) : "r" (value));
    return count;
}

void levelLoadRelocateTerrainPackets_Metropolis(volatile Terrain *t, Texture *textures)
{
    int i, j;
    Block *blocks;

    D_00249024 = t->count;
    D_0024902C = t->distance;
    D_00249030[0] = D_0024902C * 6.0f;
    D_00249030[1] = D_0024902C * 4.0f;
    D_00249030[2] = D_0024902C * 2.0f;
    D_00264E98[0] = t->flags;
    gfxRebuildTerrainLodCurve_Metropolis();

    /* Relocate every block before walking its 80-byte GS records. */
    blocks = D_00249020 = (Block *)((char *)t + t->start);
    if (D_00249024 > 0) {
        Block *b = blocks;
        int count = D_00249024;

        do {
            b->data = (char *)blocks + (int)b->data;
            b++;
        } while (--count);
    }

    for (i = 0; i < D_00249024; i++) {
        for (j = 0; j < D_00249020[i].count; j++) {
            u64 *p = (u64 *)(D_00249020[i].data + D_00249020[i].offset + 80 * j);
            int base = D_001FC5D0.base >> 8;
            int id = *(int *)p;
            Texture *tex = textures + id;
            int width = tex->w >> 6;
            int half = tex->w >> 7;
            int u, v, m1, m2, levels;
            int x = ((int *)p)[4], y = ((int *)p)[5];

            if (width < 1)
                width = 1;
            if (half < 1)
                half = 1;

            levels = tex->levels;
            m2 = tex->mip2;
            m1 = tex->mip1;

            *p = ((u64)width << 14) | 0x1300000 | ((u64)(30 - leadingBits(tex->w)) << 26) |
                ((u64)(30 - leadingBits(tex->h)) << 30) | 0x400000000UL |
                ((u64)(tex->palette + base) << 37) | 0x8000000000000000UL;
            u = ((int *)p)[8];
            v = ((int *)p)[9];
            p += 2;
            *p = ((u64)(levels - 1) << 2) | 32 | ((u64)y << 6) | ((u64)x << 32);
            p += 2;
            *p = u | ((u64)v << 2) | ((u64)id << 24);
            p += 2;
            *p = ((u64)half << 14) | ((u64)(m1 + base) << 20) | 0x400000000UL |
                ((u64)(m2 + base) << 40) | 0x40000000000000UL;
            p[2] = 0;
        }
    }
}
