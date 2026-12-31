extern struct { char pad[336]; short width, height; } D_00228700;
extern int *D_00249150;

void vaSetScissor_Metropolis(int left, int right, int top, int bottom)
{
    int maxX = D_00228700.width - 1;
    int maxY = D_00228700.height - 1;

    right = maxX < right ? maxX : right;
    bottom = maxY < bottom ? maxY : bottom;
    left = left >= 0 ? left : 0;
    top = top >= 0 ? top : 0;

    D_00249150[0] = 0x10000002;
    D_00249150[1] = 0;
    D_00249150[2] = 0;
    D_00249150[3] = 0x50000002;
    D_00249150[4] = 0x8001;
    D_00249150[5] = 0x10000000;
    D_00249150[6] = 14;
    D_00249150[7] = 0;
    *(long *)&D_00249150[8] = left | ((long)right << 16) |
                             ((long)top << 32) | ((long)bottom << 48);
    D_00249150[10] = 64;
    D_00249150[11] = 0;
    D_00249150 += 12;
}
