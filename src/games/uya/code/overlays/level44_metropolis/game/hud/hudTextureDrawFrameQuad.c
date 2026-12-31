// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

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

void hudTextureDrawFrameQuad_Metropolis(int frame, int x, int y,
    int width, int height, int alpha)
{
    Frame *f = (Frame *)(frame * 4 + (unsigned)D_00248380);
    Texture *image = &D_00248384[f->image];
    int w = 1 << image->w;
    int h = 1 << image->h;
    u64 *p;

    D_00249150[0] = 0x10000005;
    D_00249150[1] = 0;
    D_00249150[2] = 0;
    D_00249150[3] = 0x50000005;
    D_00249150 += 4;

    p = (u64 *)D_00249150;
    p[0] = 0x7400000000008001UL;
    p[1] = 0x5353106;
    p[2] = vaGetFrameTex_Metropolis(frame);
    p[3] = 342;
    p[4] = 0x7f7f7f | ((u64)alpha << 24);
    p[5] = 0;
    p[6] = ((x << 4) + D_00240490 - 8) |
        ((u64)((y << 4) + D_00240494 - 8) << 16) |
        ((u64)D_0024836C << 32);
    p[7] = (h << 20) + (w << 4);
    p[8] = (((x + width) << 4) + D_00240490 - 8) |
        ((u64)(((y + height) << 4) + D_00240494 - 8) << 16) |
        ((u64)D_0024836C << 32);
    p[9] = 0;

    D_00249150 += 20;
}
