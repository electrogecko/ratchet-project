typedef struct {
    int format, dims, raw, indexed;
} Texture;

typedef struct {
    char unused[32];
    int base;
    char pad[16];
    int direct;
} Memory;

extern Memory D_001FC5D0;
extern int D_00240470, D_00240474;
extern int func_139EA0(void *, short, int, int, int, int, short, short);
extern void func_1264E0(int);
extern void func_13A1C8(void *, void *);
extern void func_1331A0(int, int);

void levelLoadUploadTexturePages_Metropolis(char *base, int count, int direct, Texture *entry)
{
    int packet[24];
    int i, address, j;

    D_00240470 = D_001FC5D0.base;
    D_00240474 = D_001FC5D0.base;

    /* Indexed pages and palettes share one scratch allocation cursor. */
    for (i = 0; i < count; i++, entry++) {
        char *src = base + entry->indexed;
        int width = entry->dims & 65535;
        int height = entry->dims >> 16;
        int local = D_00240470;
        int minimum = 1;

        if (entry->format == 19) {
            int stride = width >> 6;
            int bytes;

            func_139EA0(packet, local >> 8, stride ? stride : minimum,
                19, 0, 0, width, height);
            bytes = width * height;
            if (bytes < 256)
                bytes = 256;
            D_00240470 += bytes;
        } else if (entry->format == 2) {
            func_139EA0(packet, local >> 8, 1, 2, 0, 0, 16, 16);
            D_00240470 += 512;
        } else if (!entry->format) {
            func_139EA0(packet, local >> 8, 1, 0, 0, 0, 16, 16);
            D_00240470 += 1024;
        }

        func_1264E0(0);
        func_13A1C8(packet, src);
        func_1331A0(0, 0);
    }

    /* Direct pages use a separate address range. */
    D_00240474 = D_00240470;
    address = D_001FC5D0.direct;
    for (j = 0; j < direct; j++, entry++) {
        char *src = base + entry->raw;
        int width = entry->dims & 65535;
        int height = entry->dims >> 16;
        int stride = width >> 6;

        func_139EA0(packet, address >> 8, stride ? stride : 1, 27, 0, 0, width, height);
        address += width * height * 4;

        func_1264E0(0);
        func_13A1C8(packet, src);
        func_1331A0(0, 0);
    }
}
