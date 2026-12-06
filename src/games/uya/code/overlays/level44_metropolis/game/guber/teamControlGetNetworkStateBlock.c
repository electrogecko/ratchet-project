/* shelf-compile-profile: shared */
#include "uya_overlay_types.h"

int teamControlGetNetworkStateBlock_Metropolis(Moby *moby, void **outPtr, int *outSize) {
    void *pv = (char *)moby->pVar + 0x20;
    *outSize = 8;
    *outPtr = pv;
    return 0;
}
