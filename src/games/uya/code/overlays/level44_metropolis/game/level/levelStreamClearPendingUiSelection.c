/* shelf-compile-profile: g8_opt_stack */
#include "uya_overlay_types.h"

typedef struct {
    int unk0;
    int unk4;
    char pad[24];
    int unk20;
    int unk24;
} PendingUiSel;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
} Slot16;

typedef struct {
    char pad[9800];
    int arr[1];
} Struct1F0B80;

typedef struct {
    char pad[112];
    short unk70;
    char pad2[4];
    unsigned short unk76;
    char pad3[32];
    short unk98;
    char pad4[4];
    unsigned short unk9E;
} AssetTransferStateBlock;

extern PendingUiSel D_003B61E0;
extern Slot16 *D_001DCAB0;
extern Struct1F0B80 D_001F0B80;
extern AssetTransferStateBlock g_assetTransferStateBlock_Metropolis;

void levelStreamClearPendingUiSelection_Metropolis(void) {
    if (D_003B61E0.unk0 != 0) {
        int idx = D_003B61E0.unk20;
        if (idx != -1) {
            int a1 = D_001DCAB0[idx].unk8;
            if (a1 != -1 && D_001F0B80.arr[a1] != 0) {
                if (a1 == g_assetTransferStateBlock_Metropolis.unk98 - 7000 ||
                    a1 == g_assetTransferStateBlock_Metropolis.unk70 - 7000) {
                    if (g_assetTransferStateBlock_Metropolis.unk76 != 6 &&
                        g_assetTransferStateBlock_Metropolis.unk76 != 7) {
                        g_assetTransferStateBlock_Metropolis.unk76 = 5;
                    }
                    if (g_assetTransferStateBlock_Metropolis.unk9E != 6 &&
                        g_assetTransferStateBlock_Metropolis.unk9E != 7) {
                        g_assetTransferStateBlock_Metropolis.unk9E = 5;
                    }
                }
            }
        }
        D_003B61E0.unk0 = 0;
        D_003B61E0.unk24 = -1;
        D_003B61E0.unk20 = -1;
        D_003B61E0.unk4 = 0;
    }
}
