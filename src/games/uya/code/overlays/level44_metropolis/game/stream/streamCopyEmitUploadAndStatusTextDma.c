typedef unsigned int u32;
extern u32 *D_00249150;
extern char *D_00240588;
extern u32 D_002290A0[];
extern int D_00259180[];
extern int D_0025B7C0[];
extern void renderDrawNetworkWaitPulseText_Metropolis(void);
extern void renderDrawTimedLevelMessage_Metropolis(void);

void streamCopyEmitUploadAndStatusTextDma_Metropolis(int addr, int flag)
{
    /* Emit the two references, then let the text renderer advance the list. */
    D_00249150 = (u32 *)addr;
    D_00249150[0] = 0x30000009;
    D_00249150[1] = (u32)(D_00240588 + 192) & 0x0FFFFFFF;
    D_00249150[2] = 0;
    D_00249150[3] = 0x50000009;
    D_00249150[4] = 0x30000025;
    D_00249150[5] = (u32)D_002290A0;
    D_00249150[6] = 0;
    D_00249150[7] = 0x50000025;
    D_00249150 += 8;
    D_00259180[13]++;
    if (*D_0025B7C0)
        renderDrawNetworkWaitPulseText_Metropolis();
    else
        renderDrawTimedLevelMessage_Metropolis();
    D_00249150[0] = 0x70000000;
    D_00249150[1] = 0;
    D_00249150 += 4;
}
