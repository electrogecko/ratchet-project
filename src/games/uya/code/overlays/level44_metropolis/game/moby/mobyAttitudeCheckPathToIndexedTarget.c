/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;

typedef struct {
    float unk00;
    u8 pad04[0x38];
    int unk3c;
    u8 pad40[0x5c];
    int unk9c;
} AttState;

extern int* D_0028FE00[];
extern AttState* mobyAttitudeGetController_Metropolis(void*);
extern int polylineTestCrossesScanline_Metropolis(void*, void*, int);
extern int pathProjectPointToIndexedPolyline_Metropolis(int, void*, void*, float);

int mobyAttitudeCheckPathToIndexedTarget_Metropolis(char* moby) {
    int sp[4];
    AttState* st = mobyAttitudeGetController_Metropolis(moby);
    if (st == 0 || st->unk3c == -1) {
        return 0;
    }
    {
        int* tgt = D_0028FE00[st->unk3c];
        if (polylineTestCrossesScanline_Metropolis(moby + 16, tgt + 4, tgt[0]) != 0) {
            if (pathProjectPointToIndexedPolyline_Metropolis(st->unk3c, moby + 16, sp, st->unk00) == 0) {
                return 1;
            }
        }
        st->unk9c |= 1;
    }
    return 0;
}
