extern int D_00248620;
extern unsigned int *D_00248624;
extern unsigned int *D_00249150;
extern int D_00242AA4;
extern int D_002481F4;
extern void gfxBuildOverlayShapePacketList_Metropolis(int, int);
extern void gfxDrawOverlayShapePacketList_Metropolis(int);

void mobyRenderFlushOverlayShapeList_Metropolis(void)
{
    unsigned int *first;
    register unsigned int *cursor __asm__("$2");

    if (!D_00248620) {
        D_00248624[0] = 0x10000000;
        D_00248624[1] = 0;
        D_00248624[2] = 0;
        D_00248624[3] = 0;
        return;
    }

    /* Reserve a jump over the generated packet list. */
    cursor = D_00249150;
    first = cursor;
    cursor += 4;
    D_00249150 = cursor;
    D_00248624[0] = 0x20000000;
    D_00248624[1] = (unsigned int)D_00249150;
    D_00248624[2] = 0;
    D_00248624[3] = 0;
    gfxBuildOverlayShapePacketList_Metropolis(D_002481F4, D_00242AA4);
    gfxDrawOverlayShapePacketList_Metropolis(D_002481F4);
    D_00249150[0] = 0x20000000;
    D_00249150[1] = (unsigned int)(D_00248624 + 4);
    D_00249150[2] = 0;
    D_00249150[3] = 0;
    D_00249150 += 4;

    first[0] = 0x20000000;
    first[1] = (unsigned int)D_00249150;
    first[2] = 0;
    first[3] = 0;
}
