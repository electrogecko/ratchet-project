extern unsigned int *D_00249150;
extern unsigned int *D_002485D0;
extern int D_00240470;
extern void mobyRenderUploadFrameBaseMatrix_Metropolis(int frame);
extern void gfxEmitWorldGifStatePacket_Metropolis(void);

void mobyRenderEmitWorldStateChain_Metropolis(void)
{
    register unsigned int *cursor __asm__("$2") = D_00249150;
    unsigned int *link = cursor;

    cursor += 4;
    D_00249150 = cursor;
    D_002485D0[0] = 0x20000000;
    D_002485D0[1] = (unsigned int)D_00249150;
    D_002485D0[2] = 0;
    D_002485D0[3] = 0;

    mobyRenderUploadFrameBaseMatrix_Metropolis(D_00240470);
    gfxEmitWorldGifStatePacket_Metropolis();

    D_00249150[0] = 0x20000000;
    D_00249150[1] = (unsigned int)(D_002485D0 + 4);
    D_00249150[2] = 0;
    D_00249150[3] = 0;
    D_00249150 += 4;

    /* Backpatch the skip tag after both packet writers have advanced the cursor. */
    link[0] = 0x20000000;
    link[1] = (unsigned int)D_00249150;
    link[2] = 0;
    link[3] = 0;
}
