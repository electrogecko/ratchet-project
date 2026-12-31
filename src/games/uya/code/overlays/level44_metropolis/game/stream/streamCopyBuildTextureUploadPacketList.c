// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned int u32;
typedef unsigned long u64;

extern int D_001FC5D4[];
extern u32 D_00249298[2];
extern void streamCopyEmitUploadAndStatusTextDma_Metropolis(int addr, int flag);

void streamCopyBuildTextureUploadPacketList_Metropolis(char *list, char *data, int page, int width, int height)
{
    u64 *p = (u64 *)list;
    int x, y;

    /* Set up the destination and a 16 by 16 pixel transfer. */
    p[0] = 0x10000003;
    p[1] = 0;
    p[2] = 0x1000000000000002UL;
    p[3] = 14;
    p[4] = ((long)*D_001FC5D4 >> 8 << 32) | 0x8000000000000UL;
    p[5] = 80;
    p[6] = 0x1000000010UL;
    p[7] = 82;
    p += 8;
    width >>= 4;
    height >>= 4;
    /* Source tiles are ordered by column, with 1024 bytes per tile. */
    for (x = 0; x < width; x++) {
        for (y = 0; y < height; y++) {
            p[0] = 0x10000004;
            p[1] = 0;
            p[2] = 0x1000000000000002UL;
            p[3] = 14;
            p[4] = ((u64)(x << 4) << 32) | ((u64)(y << 4) << 48);
            p[5] = 81;
            p[6] = 0;
            p[7] = 83;
            p[8] = 0x800000000000040UL;
            p[9] = 0;
            ((u32 *)p)[20] = 0x30000040;
            ((u32 *)p)[21] = (u32)data & 0x0FFFFFFF;
            p[11] = 0;
            p += 12;
            data += 1024;
        }
    }
    ((u32 *)p)[0] = 0x20000000;
    ((u32 *)p)[1] = D_00249298[page];
    ((u32 *)p)[2] = 0;
    ((u32 *)p)[3] = 0;
    streamCopyEmitUploadAndStatusTextDma_Metropolis((D_00249298[page] & 0x0FFFFFFF) | 0x20000000, 1);
}
