/* shelf-compile-profile: shared */
#include "uya_overlay_types.h"

int ammoPickupGetNetworkStateBlock_Metropolis(Moby *moby, void **outPtr, int *outSize) {
    void *pv = moby->pVar;
    *outSize = 12;
    *outPtr = pv;
    return 0;
}
