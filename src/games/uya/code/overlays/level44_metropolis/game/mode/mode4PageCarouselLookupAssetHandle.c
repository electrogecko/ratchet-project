/* shelf-compile-profile: shared */

#include "uya_overlay_types.h"

typedef struct Mode4AssetRecord {
    void *handle;
    int assetId;
    int reserved0;
    int reserved1;
} Mode4AssetRecord;

typedef struct Mode4State {
    unsigned char pad[0x0C];
    Mode4AssetRecord *assets;
    int count;
} Mode4State;

extern Mode4State g_mode4State_Metropolis;

void *mode4PageCarouselLookupAssetHandle_Metropolis(int assetId)
{
    int i;

    for (i = 0; i < g_mode4State_Metropolis.count; ++i) {
        if (g_mode4State_Metropolis.assets[i].assetId == assetId) {
            return g_mode4State_Metropolis.assets[i].handle;
        }
    }
    return 0;
}
