// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned long u64;

typedef struct {
    int pad[2], width, height;
    char unused[16], palette[1024], image[1];
} Texture;

typedef struct {
    char *palette, *image;
    char unused[12];
    int size;
    char pad[52];
    int w, h;
    char tail[12];
} Scratch;

typedef struct {
    char *palette;
    short pad, paletteAddress;
    char *image;
    unsigned char width, height;
    short imageAddress;
} Upload;

extern Upload D_00259C80[];
extern int D_0024807C, D_00240470;

static __inline__ int leadingBits(int value)
{
    int count;
    __asm__ ("plzcw %0,%1" : "=r" (count) : "r" (value));
    return count;
}

u64 levelTextureBuildScratchFrameTex_Metropolis(Texture *t)
{
    Scratch temp;
    int shift, image, palette;
    u64 tex;

    temp.w = 30 - leadingBits(t->width);
    temp.h = 30 - leadingBits(t->height);
    shift = temp.w - 6;
    palette = D_00240470 >> 8;
    D_00240470 += 1024;
    image = D_00240470 >> 8;
    if (shift < 0)
        shift = 0;

    {
        register int bytes __asm__("$4") = 1024;
        temp.size = bytes;
    }

    tex = image | ((u64)(1 << shift) << 14) | 0x1300000 | ((u64)temp.w << 26) |
        ((u64)temp.h << 30) | 0x400000000UL | ((u64)palette << 37) | 0x8000000000000000UL;
    temp.palette = t->palette;
    temp.image = t->image;
    D_00240470 += 1 << (temp.w + temp.h);

    /* Scratch space advances even when the upload queue is full. */
    if (D_0024807C < 64) {
        Upload *p = &D_00259C80[D_0024807C];

        D_00259C80[D_0024807C].palette = temp.palette;
        p->pad = 0;
        p->paletteAddress = palette;
        D_00259C80[D_0024807C].image = temp.image;
        p->width = temp.w;
        p->height = temp.h;
        p->imageAddress = image;
        D_0024807C++;
    }
    return tex;
}
