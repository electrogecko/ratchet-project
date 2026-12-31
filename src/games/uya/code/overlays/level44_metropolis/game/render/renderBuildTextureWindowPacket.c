typedef unsigned long u64;

typedef struct { u64 base : 9; } Frame;
typedef struct {
    char pad[352];
    short width, height, format, base;
    int unused;
    short mode, buffer;
} Window;

extern Window D_00228700;
extern u64 D_00240500;
extern int *D_00249150;
extern void memClearBlock16_Metropolis(void *, int);
extern void func_139B38(u64 *, int, int, int, int, int);

void renderBuildTextureWindowPacket_Metropolis(int w, int h, int address, int adjust)
{
    int shift = w - 6;
    u64 *p;

    if (shift < 1)
        shift = 1;
    D_00228700.base = address >> 13;
    D_00228700.width = 1 << w;
    D_00228700.height = 1 << h;
    D_00240500 = (address >> 8) | ((u64)(1 << shift) << 14) |
        ((u64)w << 26) | ((u64)h << 30) | 0x400000000UL;

    memClearBlock16_Metropolis(D_00249150, 240);
    D_00249150[0] = 0x1000000e;
    D_00249150[1] = 0;
    D_00249150[2] = 0;
    D_00249150[3] = 0x5000000e;
    D_00249150 += 4;
    p = (u64 *)D_00249150;
    p[0] = 0x1000000000000008UL;
    p[1] = 14;
    D_00249150 += 4;
    p = (u64 *)D_00249150;

    func_139B38(p, D_00228700.format, D_00228700.width, D_00228700.height, 3, 0);
    /* Preserve the frame setup except for the nine-bit buffer base. */
    ((Frame *)p)->base = D_00228700.base;
    if (!adjust) {
        p[2] = D_00228700.buffer | ((u64)(D_00228700.mode & 15) << 24);
    } else {
        int bits = w + h;

        if (bits > 16)
            bits = 16;
        p[2] = ((address - (4 << bits)) >> 13) | ((u64)(D_00228700.mode & 15) << 24);
    }

    {
        /* Retain the EE register allocation for the final sprite packet. */
        u64 *p;
        register u64 ad __asm__("$6") = 14;
        register u64 test __asm__("$8") = 0x30003;
        register u64 testId __asm__("$9") = 71;
        register u64 sprite __asm__("$7") = 0x4400000000008001UL;
        register u64 layout __asm__("$2") = 17424;

        D_00249150 += 32;
        p = (u64 *)D_00249150;
        p[0] = 0x1000000000000001UL;
        p[1] = ad;
        p[2] = test;
        p[3] = testId;
        p[4] = sprite;
        p[5] = layout;
        p[6] = 262;
        p[7] = 0;
        p[8] = (32768 - (D_00228700.width << 3)) | ((u64)(32768 - (D_00228700.height << 3)) << 16);
        p[9] = (32768 + (D_00228700.width << 3)) | ((u64)(32752 + (D_00228700.height << 3)) << 16);
        D_00249150 += 20;
    }
}

