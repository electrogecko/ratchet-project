/* shelf-compile-profile: shared */
#include "uya_overlay_types.h"

int nodeOrTurretGetNetworkStateBlock_Metropolis(Moby *moby, void **outPtr, int *outSize) {
    void *pv = (char *)moby->pVar + 0x200;
    *outSize = 12;
    *outPtr = pv;
    return 0;
}
