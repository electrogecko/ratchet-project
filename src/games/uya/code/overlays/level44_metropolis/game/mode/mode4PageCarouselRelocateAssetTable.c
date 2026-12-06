/* shelf-compile-profile: shared */

#include "uya_overlay_types.h"

typedef struct Mode4AssetRecord {
    void *handle;
    int assetId;
    int reserved0;
    int reserved1;
} Mode4AssetRecord;

typedef struct Mode4State {
    unsigned char pad0[8];
    unsigned int *indexBuf;
    Mode4AssetRecord *assets;
    int count;
} Mode4State;

extern Mode4State g_mode4State_Metropolis;

void mode4PageCarouselRelocateAssetTable_Metropolis(void)
{
    int i = 0;

    g_mode4State_Metropolis.assets = (Mode4AssetRecord *)g_mode4State_Metropolis.indexBuf;
    g_mode4State_Metropolis.count = (int)(*g_mode4State_Metropolis.indexBuf >> 4);
    if (g_mode4State_Metropolis.count != 0) {
        do {
            g_mode4State_Metropolis.assets[i].handle =
                (void *)((unsigned int)g_mode4State_Metropolis.assets[i].handle +
                         (unsigned int)g_mode4State_Metropolis.assets);
            ++i;
        } while (i < g_mode4State_Metropolis.count);
    }
}
