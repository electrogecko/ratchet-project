/* shelf-compile-profile: g8_opt_stack */
#include "uya_overlay_types.h"

typedef struct {
    int unk0;
    char pad[44];
    int unk30;
    char pad2[20];
    int unk48;
} GuberMoby;

typedef struct {
    unsigned int unk0;
    int unk4;
    char pad[72];
    int unk50;
} GuberEvt;

extern int D_001DAC40;
GuberEvt *vaGuberEventCreate_Metropolis(int, int, int, int);
void guberEventWriteBytes_Metropolis(GuberEvt *, void *, int);

void guberMobyQueueMasterTransfer_Metropolis(GuberMoby *m, unsigned char a1, unsigned char a2, unsigned char a3) {
    unsigned char b[16];
    int sp10;
    GuberEvt *evt = vaGuberEventCreate_Metropolis(D_001DAC40, 3, 0, 0);
    evt->unk50 = m->unk48;
    sp10 = m->unk0;
    guberEventWriteBytes_Metropolis(evt, &sp10, 4);
    b[0] = a1;
    guberEventWriteBytes_Metropolis(evt, b, 1);
    b[0] = a2;
    guberEventWriteBytes_Metropolis(evt, b, 1);
    b[0] = a3;
    guberEventWriteBytes_Metropolis(evt, b, 1);
    m->unk30 = evt->unk4 + (evt->unk0 >> 13);
}
