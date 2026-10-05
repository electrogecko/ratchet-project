/* shelf-compile-profile: shared */
#include "uya_overlay_types.h"

int gatlingTurretGetNetworkStateBlock_Metropolis(Moby *moby, void **outPtr, int *outSize) {
    void *pv = (char *)moby->pVar + 0x220;
    *outSize = 16;
    *outPtr = pv;
    return 0;
}
