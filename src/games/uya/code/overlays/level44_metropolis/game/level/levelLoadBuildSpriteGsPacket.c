// shelf-compile-profile: g8_opt_stack_spritefields_ps2eeas_g8

typedef unsigned long u64;

typedef struct { // 0x10
    /* 0x000 */ int id;
    /* 0x004 */ short width;
    /* 0x006 */ short height;
    /* 0x008 */ short mode;
    /* 0x00a */ short pixels;
    /* 0x00c */ short low;
    /* 0x00e */ short high;
} Sprite;

typedef struct { // 0x38
    /* 0x000 */ char pad[32];
    /* 0x020 */ int base;
    /* 0x024 */ char unused[16];
    /* 0x034 */ int images;
} Memory;

extern Memory D_001FC5D0;
extern u64 D_00248470[], D_00248488[];

static __inline__ int leadingBits(int value)
{
    int count;

    __asm__ ("plzcw %0,%1" : "=r" (count) : "r" (value));
    return count;
}

void levelLoadBuildSpriteGsPacket_Metropolis(u64 *packet, Sprite *sprite, int alpha, int mode,
        int blend, int flags, int index)
{
    int base = D_001FC5D0.base >> 8;
    int pixels = base + sprite->pixels;
    int low = base + sprite->low;
    int high = base + sprite->high;
    int sw = sprite->width >> 6;
    int half = sprite->width >> 7;
    int tw = 30 - leadingBits(sprite->width);
    int th = 30 - leadingBits(sprite->height);
    int kind = sprite->mode;

    if (sw < 1)
        sw = 1;
    if (half < 1)
        half = 1;

    /* Write only the data half of each 16-byte register pair. */
    if (index >= 0) {
        if (!kind) {
            int image = (D_001FC5D0.images + sprite->id * 4) >> 8;

            *packet = 32 | ((u64)mode << 6) | ((u64)alpha << 32);
            packet += 2;
            *packet = blend | ((u64)flags << 2) | ((u64)index << 24);
            packet += 2;
            packet[0] = image | ((u64)sw << 14) | 0x1b00000 | ((u64)tw << 26) |
                ((u64)th << 30) | 0x400000000UL | ((u64)pixels << 37) | 0x8000000000000000UL;
            packet[2] = 0x40000400004000UL;
        } else {
            *packet = ((u64)(kind - 1) << 2) | 32 | ((u64)mode << 6) | ((u64)alpha << 32);
            packet += 2;
            *packet = blend | ((u64)flags << 2) | ((u64)index << 24);
            packet += 2;
            packet[0] = ((u64)sw << 14) | 0x1300000 | ((u64)tw << 26) |
                ((u64)th << 30) | 0x400000000UL | ((u64)pixels << 37) | 0x8000000000000000UL;
            packet[2] = ((u64)half << 14) | ((u64)low << 20) | 0x400000000UL |
                ((u64)high << 40) | 0x40000000000000UL;
        }
    } else if (index < -1) {
        u64 *preset = D_00248470;

        if (index == -3)
            preset = D_00248488;
        *packet = 32 | ((u64)mode << 6) | ((u64)alpha << 32);
        packet += 2;
        *packet = 5;
        packet += 2;
        packet[0] = preset[0];
        packet[2] = preset[2];
    } else {
        *packet = 32 | ((u64)mode << 6) | ((u64)alpha << 32);
        packet += 2;
        *packet = 5;
        packet += 2;
        packet[0] = 0x80000004cc007ffbUL;
        packet[2] = 0;
    }
}
