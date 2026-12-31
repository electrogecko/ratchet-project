extern int *D_00249150;
extern void func_139EA0(int *, short, short, short, short, short, short, short);
extern void func_1264E0(int);
extern void func_13A1C8(int *, int);

void hudTextureEmitUploadPacket_Metropolis(int source, int page, int format, int w, int h, int immediate)
{
    int temp[24];
    int stride = (1 << w) >> 6;
    int count = 1 << (w + h - 4);
    int *packet;

    if (stride <= 0)
        stride = 1;

    if (!immediate) {
        D_00249150[0] = 0x10000006;
        D_00249150[1] = 0;
        D_00249150[2] = 0;
        D_00249150[3] = 0x50000006;
        packet = D_00249150 + 4;
        D_00249150 += 28;
    } else
        packet = temp;

    func_139EA0(packet, page, stride, format, 0, 0, 1 << w, 1 << h);

    if (!immediate) {
        D_00249150[0] = count | 0x30000000;
        D_00249150[1] = source;
        D_00249150[2] = 0;
        D_00249150[3] = count | 0x50000000;
        D_00249150 += 4;
    } else {
        func_1264E0(0);
        func_13A1C8(packet, source);
    }
}
