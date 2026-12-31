#include "metropolis_quadword.h"

typedef unsigned long u64;

typedef struct {
    short palette, image;
} Frame;

typedef struct {
    int source;
    unsigned short address;
    unsigned char w, h;
} Texture;

extern Frame *D_00248380;
extern Texture *D_00248384;
extern int *D_00249150;
extern int D_00240490, D_00240494, D_0024836C;
extern u64 vaGetFrameTex_Metropolis(int);
extern UyaQuadword D_002445F0[];

void hudTextureDrawFrameQuadColored_Metropolis(int frame, int x, int y,
    int width, int height, int *colors)
{
    Frame *f = (Frame *)(frame * 4 + (unsigned)D_00248380);
    Texture *image = &D_00248384[f->image];
    int w = 1 << image->w;
    int h = 1 << image->h;
    u64 *p;

    D_00249150[0] = 0x10000008;
    D_00249150[1] = 0;
    D_00249150[2] = 0;
    D_00249150[3] = 0x50000008;
    D_00249150 += 4;
    *(UyaQuadword *)D_00249150 = D_002445F0[0];
    D_00249150 += 4;

    p = (u64 *)D_00249150;
    p[0] = vaGetFrameTex_Metropolis(frame);
    p[1] = 348;
    p[2] = colors[0];
    p[3] = 0;
    p[4] = ((x << 4) + D_00240490 - 8) |
        ((u64)((y << 4) + D_00240494 - 8) << 16) |
        ((u64)D_0024836C << 32);
    p[5] = colors[1];
    p[6] = w << 4;
    p[7] = (((x + width) << 4) + D_00240490 - 8) |
        ((u64)((y << 4) + D_00240494 - 8) << 16) |
        ((u64)D_0024836C << 32);
    p[8] = colors[2];
    p[9] = h << 20;
    p[10] = ((x << 4) + D_00240490 - 8) |
        ((u64)(((y + height) << 4) + D_00240494 - 8) << 16) |
        ((u64)D_0024836C << 32);
    p[11] = colors[3];
    p[12] = (h << 20) + (w << 4);
    p[13] = (((x + width) << 4) + D_00240490 - 8) |
        ((u64)(((y + height) << 4) + D_00240494 - 8) << 16) |
        ((u64)D_0024836C << 32);

    D_00249150 += 28;
}
