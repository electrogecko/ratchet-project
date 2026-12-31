typedef unsigned char u8;
extern u8 *D_00249064, *D_00249068;
extern u8 *D_00248F78, *D_00248F7C;
extern u8 *D_002485DC, *D_002485E0;
extern int levelRegionFindContainingPoint_Metropolis(u8 *);

void levelRegionApplyVisibilityFilter_Metropolis(int region)
{
    u8 *p;

    for (p = D_00249064; p != D_00249068; p += 32) {
        if (levelRegionFindContainingPoint_Metropolis(p) != region)
            p[30] |= 4;
        else
            p[30] &= ~4;
    }

    for (p = D_00248F78; p != D_00248F7C; p += 32) {
        if (levelRegionFindContainingPoint_Metropolis(p) != region)
            p[22] |= 1;
        else
            p[22] &= ~1;
    }

    for (p = D_002485DC; p != D_002485E0; p += 256) {
        if (*(short *)(p + 170)) {
            if (levelRegionFindContainingPoint_Metropolis(p + 16) != region)
                *(unsigned short *)(p + 52) |= 128;
            else
                *(unsigned short *)(p + 52) &= ~128;
        }
    }
}
