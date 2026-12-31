extern unsigned int *D_00249150;
extern char D_00244270[];
extern char D_00244290[];
extern char D_00228E10[];
extern char D_00244200[];

void renderQueueClearAndDefaultGifState_Metropolis(int mode)
{
    D_00249150[0] = 0x30000002U;
    if (mode)
        D_00249150[1] = (unsigned int)D_00244270;
    else
        D_00249150[1] = (unsigned int)D_00244290;
    D_00249150[2] = 0;
    D_00249150[3] = 0x50000002U;
    D_00249150 += 4;

    D_00249150[0] = 0x30000029U;
    D_00249150[1] = (unsigned int)D_00228E10;
    D_00249150[2] = 0;
    D_00249150[3] = 0x50000029U;
    D_00249150 += 4;

    D_00249150[0] = 0x30000003U;
    D_00249150[1] = (unsigned int)D_00244200;
    D_00249150[2] = 0;
    D_00249150[3] = 0x50000003U;
    D_00249150 += 4;
}
