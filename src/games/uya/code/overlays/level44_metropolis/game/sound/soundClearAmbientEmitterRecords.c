/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    signed char f0;
    signed char f1;
    signed char f2;
    signed char f3;
    u16 f4;
    u8 pad6[2];
    int f8;
    int fC;
    unsigned int f10;
    int f14;
    int f18;
    u8 pad1C[0x60 - 0x1C];
} EmitterRec;

extern EmitterRec D_002B5560[12];

void soundClearAmbientEmitterRecords_Metropolis(void) {
    int i;

    for (i = 0; i < 12; i++) {
        D_002B5560[i].f0 = 0;
        D_002B5560[i].f1 = -1;
        D_002B5560[i].f2 = -1;
        D_002B5560[i].f3 = -1;
        D_002B5560[i].fC = 0;
        D_002B5560[i].f8 = 0;
        D_002B5560[i].f4 = 0xFFFF;
        D_002B5560[i].f10 = 0xFFFFFFFFu;
        D_002B5560[i].f14 = 0;
        D_002B5560[i].f18 = -1;
    }
}
