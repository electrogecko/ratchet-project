/* shelf-compile-profile: shared */

#include "uya_overlay_types.h"

typedef struct TrackGlobalRecord_Metropolis {
    unsigned char pad0[0x50];
    short f50;
    unsigned char pad1[0x26];
    short f78;
    unsigned char pad2[0x4E];
    short fc8;
} TrackGlobalRecord_Metropolis;

extern TrackGlobalRecord_Metropolis g_assetTransferStateBlock_Metropolis;

void trackPrimeQuickFadeScalars_Metropolis(void)
{
    g_assetTransferStateBlock_Metropolis.f50 = 4;
    g_assetTransferStateBlock_Metropolis.fc8 = 4;
    g_assetTransferStateBlock_Metropolis.f78 = 4;
}
