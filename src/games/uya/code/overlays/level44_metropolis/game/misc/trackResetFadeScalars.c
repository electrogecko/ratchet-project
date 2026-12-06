/* shelf-compile-profile: shared */

#include "uya_overlay_types.h"

typedef struct TrackGlobalRecord_Metropolis {
    unsigned char pad0[0x50];
    short f50;
    short f52;
    unsigned char pad1[0x24];
    short f78;
    short f7a;
    unsigned char pad2[0x4C];
    short fc8;
    short fca;
} TrackGlobalRecord_Metropolis;

extern TrackGlobalRecord_Metropolis g_assetTransferStateBlock_Metropolis;

void trackResetFadeScalars_Metropolis(int includeTransitionSlot)
{
    if (includeTransitionSlot != 0) {
        g_assetTransferStateBlock_Metropolis.f78 = -32768;
        g_assetTransferStateBlock_Metropolis.f7a = 0;
    }
    g_assetTransferStateBlock_Metropolis.f50 = -32768;
    g_assetTransferStateBlock_Metropolis.f52 = 0;
    g_assetTransferStateBlock_Metropolis.fc8 = -32768;
    g_assetTransferStateBlock_Metropolis.fca = 0;
}
