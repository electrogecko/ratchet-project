typedef unsigned char u8;
typedef unsigned int u32;
typedef struct { u32 *tag; u32 object; } Entry;
extern Entry D_28F920[], *D_00248628;
extern u32 *D_00249150;
extern u32 D_003B6E80[], D_00244730[];
extern void memCopyBlock16_Metropolis(void *, const void *, int);

void mobyRenderFlushDeferredPacketList_Metropolis(void)
{
    Entry *item;
    u32 *first;

    if (D_00248628 == D_28F920)
        return;

    first = D_00249150;
    D_00249150 += 4;
    for (item = D_28F920; item < D_00248628; ) {
        u32 *tag = item->tag;
        register u32 obj __asm__("$4") = item->object;
        int index = obj & 15;
        Entry *next = item + 1;
        u8 *model;
        register int rows __asm__("$3");
        int columns;
        short *ids;
        register u32 *ref __asm__("$4");
        u32 *packet;

        tag[0] = 0x20000000;
        tag[1] = (u32)D_00249150;
        tag[3] = 0x11000000;

        /* The object pointer carries the column index in its low nibble. */
        model = *(u8 **)((obj & ~15) + 36);
        rows = model[11] >> 4;
        columns = model[11] & 15;
        ids = (short *)(*(u8 **)(model + 32) - columns * rows * 1024 - 16);
        if (rows) {
            u8 *data = (u8 *)ids + 16 + index * 1024;
            short *ptr = ids;
            int stride = columns * 1024;
            register int i __asm__("$17") = rows;
            do {
                short id = *ptr++;
                memCopyBlock16_Metropolis(D_00249150, D_003B6E80, 112);
                *(short *)(D_00249150 + 9) = id;
                D_00249150[25] = (u32)data;
                data += stride;
                D_00249150 += 28;
            } while (--i);
        }

        /* Append the reference and jump back past the original tag. */
        packet = D_00244730;
        ref = packet;
        item = next;
        D_00249150[0] = 0x30000003;
        D_00249150[1] = (u32)ref;
        D_00249150[2] = 0;
        D_00249150[3] = 0x50000003;
        D_00249150 += 4;
        D_00249150[0] = 0x20000000;
        D_00249150[1] = (u32)(tag + 4);
        D_00249150[2] = 0;
        D_00249150[3] = 0;
        D_00249150 += 4;
    }

    first[0] = 0x20000000;
    first[1] = (u32)D_00249150;
    first[2] = 0;
    first[3] = 0;
}
