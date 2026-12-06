/* shelf-compile-profile: g8_opt_stack */
#include "uya_overlay_types.h"

extern int D_001DAC40;
unsigned int guberObjectReserveNextUid_Metropolis(int, int);
int vaGuberEventCreate_Metropolis(int, int, int, int);
void guberEventWriteBytes_Metropolis(int, void *, int);

unsigned int guberMobyQueueDynamicCreateEvent_Metropolis(int arg0, int *outEvt, int *pVal) {
    int sp0;
    int sp4;
    int sp8;
    unsigned int val = 0xffffffffu;
    unsigned int uid = guberObjectReserveNextUid_Metropolis(7, -1);
    int evt = vaGuberEventCreate_Metropolis(D_001DAC40, 0, 0, 250);
    if (pVal != 0) {
        val = *pVal;
    }
    sp0 = uid;
    guberEventWriteBytes_Metropolis(evt, &sp0, 4);
    sp4 = arg0;
    guberEventWriteBytes_Metropolis(evt, &sp4, 4);
    sp8 = val;
    guberEventWriteBytes_Metropolis(evt, &sp8, 4);
    if (outEvt != 0) {
        *outEvt = evt;
    }
    return uid;
}
