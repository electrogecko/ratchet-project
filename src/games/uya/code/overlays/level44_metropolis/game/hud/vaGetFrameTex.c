typedef unsigned long u64;

typedef struct {
    short palette, image;
} Frame;

typedef struct {
    int source;
    unsigned short address;
    unsigned char w, h;
} Texture;

typedef struct {
    int palette;
    short unused, paletteAddress;
    int image;
    unsigned char w, h;
    short imageAddress;
} Upload;

extern Frame *D_00248380;
extern Texture *D_00248384, *D_00248388;
extern int D_0024807C, D_00240470, D_001FC5D4[];
extern Upload D_00259C80[];

u64 vaGetFrameTex_Metropolis(int frame)
{
    Frame *f = (Frame *)(frame * 4 + (unsigned)D_00248380);
    Texture *palette = &D_00248388[f->palette];
    Texture *image = &D_00248384[f->image];
    int queued = 0;
    int shift, format;
    register int one __asm__("$7");

    /* Retail seeds this slot before checking capacity in the two upload paths. */
    if (!palette->address || !image->address) {
        Upload *p = &D_00259C80[D_0024807C];
        D_00259C80[D_0024807C].palette = palette->source;
        p->unused = 0;
        p->paletteAddress = 16368;
        D_00259C80[D_0024807C].image = palette->source;
        p->w = 5;
        p->h = 5;
        p->imageAddress = 16368;
    }

    if (!palette->address) {
        palette->address = D_00240470 >> 8;
        D_00240470 += 1024;
        if (D_0024807C < 64) {
            Upload *p = &D_00259C80[D_0024807C];
            D_00259C80[D_0024807C].palette = palette->source;
            p->unused = 0;
            p->paletteAddress = palette->address;
            queued = 1;
        }
    }

    if (!image->address) {
        int base = D_00240470;
        unsigned char dim;

        image->address = base >> 8;
        dim = image->h < image->w ? image->w : image->h;
        D_00240470 = base + (1 << (dim * 2));
        if (D_0024807C < 64) {
            Upload *p = &D_00259C80[D_0024807C];
            D_00259C80[D_0024807C].image = image->source;
            p->w = image->w;
            p->h = image->h;
            p->imageAddress = image->address;
            queued = 1;
        }
    }

    if (queued)
        D_0024807C++;

    one = 1;
    shift = image->w - 6;
    if (shift < 0)
        shift = 0;
    format = image->address < (D_001FC5D4[0] >> 8) ? 27 : 19;
    shift = one << shift;

    return image->address | ((u64)shift << 14) | ((u64)format << 20) |
        ((u64)image->w << 26) | ((u64)image->h << 30) | 0x400000000UL |
        ((u64)palette->address << 37) | 0x8000000000000000UL;
}
