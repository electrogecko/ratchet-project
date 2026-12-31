typedef unsigned int Quad __attribute__((mode(TI)));
typedef unsigned long Word;
typedef unsigned char Byte;
typedef float Matrix[16] __attribute__((aligned(16)));

typedef struct { // 0x10
    /* 0x00 */ Word tex;
    /* 0x08 */ unsigned short image;
    /* 0x0a */ unsigned short palette;
    /* 0x0c */ short width;
    /* 0x0e */ short height;
} Texture;

typedef struct { // 0x2c
    /* 0x00 */ short count;
    /* 0x02 */ short faces;
    /* 0x04 */ short pad;
    /* 0x06 */ short textures;
    /* 0x08 */ short poses;
    /* 0x0a */ short pad2;
    /* 0x0c */ float scale;
    /* 0x10 */ void *vertices;
    /* 0x14 */ int *indices;
    /* 0x18 */ Texture *texture;
    /* 0x1c */ Quad *data;
    /* 0x20 */ int reserved;
    /* 0x24 */ int compact;
    /* 0x28 */ int param;
} Anim;

typedef struct { // 0x10
    /* 0x00 */ Quad *palette;
    /* 0x04 */ short flag;
    /* 0x06 */ short base;
    /* 0x08 */ Quad *image;
    /* 0x0c */ Byte width;
    /* 0x0d */ Byte height;
    /* 0x0e */ short start;
} Transfer;

typedef struct { // 0x20
    /* 0x00 */ Word u;
    /* 0x08 */ Word color;
    /* 0x10 */ Word xyz;
    /* 0x18 */ Word pad;
} Vertex;

extern int D_00240470, D_0024807C, D_00240480, D_00240484, D_00240490, D_00240494;
extern Transfer D_00259C80[];
extern Byte D_001D99B0, D_001A5990[];
extern float D_00259980[], D_001D99C0, D_00245274;
extern Quad D_001D9970;
extern int *D_00249150;
extern void guiEmitDrawGifStatePacket_Metropolis(void);
extern void vecScale_Metropolis(float *, float *, float);
extern void matrixMultiply4x4_Metropolis(float *, float *, float *);
extern void matrixInitIdentity4x4_Metropolis(float *);
extern void guiBuildAnimPoseMatrices_Metropolis(Anim *, Matrix *, float);
extern void func_00469AE8(void *, float *, int, int);
extern void func_00469C28(void *, float *, int, int, int);

void guiEmitAnimDrawPackets_Metropolis(Anim *anim, int color, float *transform, float x, float y, float time)
{
    Matrix screen;
    float vertical;
    int i, *indices;
    int j;
    Word tex, reg;
    Vertex *vertices;

    if (!(color >> 24))
        return;

    for (i = 0; i < anim->textures; i++) {
        Texture *t = &anim->texture[i];
        int clut = D_00240470 >> 8;
        int start, shift;
        Word width, palette;
        int index = D_0024807C;

        start = (D_00240470 + 1024) >> 8;
        shift = t->width - 6;
        if (shift < 0)
            shift = 0;
        __asm__ ("" : "+r"(shift));
        D_00240470 += 1024 + (1 << (t->width + t->height));
        width = ((Word)t->width << 26) | 0x1300000UL;
        palette = ((Word)clut << 37) | 0x400000000UL;
        __asm__ ("" : "+r"(width));
        t->tex = (Word)start | ((Word)(1 << shift) << 14) | width
               | ((Word)t->height << 30) | palette | 0x8000000000000000UL;

        if (index < 64) {
            Transfer *tr = &D_00259C80[index];
            tr->palette = &anim->data[t->palette];
            tr->base = clut;
            tr->flag = 0;
            D_00259C80[index].image = &anim->data[t->image];
            tr->width = t->width;
            tr->height = t->height;
            tr->start = start;
            D_0024807C++;
        }
    }

    guiEmitDrawGifStatePacket_Metropolis();
    if (D_001D99B0) {
        transform[0] *= 1.18f;
        transform[10] *= 1.126f;
    }
    vecScale_Metropolis(transform + 12, transform + 12, 166.666f);

    /* The GP-relative projection base is 0x245250. Its vertical scale is at +0x24. */
    D_001D99C0 = (D_00240480 >> 1) / D_00259980[44];
    vertical = -((D_00240484 >> 1) / D_00259980[45]);

    *(volatile float *)&D_00245274 = vertical;
    if (D_001A5990[173])
        D_00245274 = vertical * .75000006f;
    matrixMultiply4x4_Metropolis(screen, &D_001D99C0, transform);
    screen[12] += D_00240490 + x * 16.f;
    screen[13] += D_00240494 + y * 16.f;
    matrixInitIdentity4x4_Metropolis((float *)0x70001fc0);
    if (anim->poses)
        guiBuildAnimPoseMatrices_Metropolis(anim, (Matrix *)0x70002000, time);

    if (!anim->compact)
        func_00469AE8(anim->vertices, screen, anim->count, color);
    else
        func_00469C28(anim->vertices, screen, anim->count, anim->param, color);

    vertices = (Vertex *)0x70000000;
    tex = 0x80000004cc007ffbUL;
    if (anim->textures) {
        indices = anim->indices;
        reg = 92;
    } else {
        indices = anim->indices + 1;
        reg = 76;
    }

    /* Texture selectors consume an index word without submitting a face. */
    for (j = 0; j < anim->faces; j++, indices++) {
        Byte *id = (Byte *)indices;
        Word *out, *src;

        if (anim->textures && (*indices >> 8) == -1) {
            tex = id[0] < anim->textures ? anim->texture[id[0]].tex : 0x80000004cc007ffbUL;
            j--;
            continue;
        }

        D_00249150[0] = 0x10000008;
        D_00249150[1] = 0;
        D_00249150[2] = 0;
        D_00249150[3] = 0x50000008;
        D_00249150 += 4;
        *(Quad *)D_00249150 = D_001D9970;
        D_00249150 += 4;
        out = (Word *)D_00249150;
        out[0] = tex;
        __asm__ ("" : "+r"(out));
        out[1] = reg;

        /* The GIF strip uses corners 0, 1, 3, 2. */
        src = (Word *)&vertices[id[0]];
        out[2] = *src++;
        out[3] = src[0];
        out[4] = src[1];
        src = (Word *)&vertices[id[1]];
        out[5] = *src++;
        out[6] = src[0];
        out[7] = src[1];
        src = (Word *)&vertices[id[3]];
        out[8] = *src++;
        out[9] = src[0];
        out[10] = src[1];
        src = (Word *)&vertices[id[2]];
        out[11] = *src++;
        out[12] = src[0];
        out[13] = src[1];
        D_00249150 += 28;
    }
}
