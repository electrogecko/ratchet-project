/* shelf-compile-profile: shared */

#include "uya_overlay_types.h"

extern int D_001DAAE8;
extern unsigned char D_333EC0[];

void *vehicleChildFindByOwner_Metropolis(void *owner)
{
    int i;

    for (i = 0; i < D_001DAAE8; i++) {
        unsigned char *record = D_333EC0 + i * 0x340;
        if (*(void **)(record + 0x2D0) == owner) {
            return record;
        }
    }
    return 0;
}
