/* shelf-compile-profile: sony991111_g8_o2 */

#define mobyLoadedOClassByMClass_Metropolis D_26E670
#define mobyFunctionsIndexByMClass_Metropolis D_26E580
#define mobyFallbackFunctionsIndexByMClass_Metropolis D_270A50
#define mobyFunctionsTable_Metropolis D_003BB778

#include "uya_overlay_types.h"

extern unsigned char mobyFunctionsTable_Metropolis[];
extern unsigned char mobyFunctionsIndexByMClass_Metropolis[];
extern unsigned char mobyFallbackFunctionsIndexByMClass_Metropolis[];
extern short mobyLoadedOClassByMClass_Metropolis[];

#define MOBY_MCLASS       0x0022
#define MOBY_OCLASS       0x00AA
#define FUNCS_ENTRY_SIZE  9

unsigned char *vaGetMobyFunctions_Metropolis(unsigned char *moby)
{
    unsigned char mclass = moby[MOBY_MCLASS];

    if (mobyLoadedOClassByMClass_Metropolis[mclass] == *(short *)(moby + MOBY_OCLASS)) {
        return &mobyFunctionsTable_Metropolis[
            mobyFunctionsIndexByMClass_Metropolis[mclass] * FUNCS_ENTRY_SIZE * 4];
    }
    return &mobyFunctionsTable_Metropolis[
        mobyFallbackFunctionsIndexByMClass_Metropolis[mclass] * FUNCS_ENTRY_SIZE * 4];
}
