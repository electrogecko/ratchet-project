/* shelf-compile-profile: g8_opt_stack_nosplit */
typedef struct {
    char pad0[0xb50];
} Bundle;

typedef struct {
    char pad0[0x18a0];
    Bundle unk18A0[4];
} HudMap;

extern int D_0024145C[4];
extern int *D_002412A0[4];
void guiPlayerHudBundleUpdateMissionDef_Metropolis(Bundle *, int);
void guiMemoryMapUpdatePlayerHudBundle_Metropolis(HudMap *, int);

void guiMemoryMapUpdatePlayerHudBundles_Metropolis(HudMap *a0) {
    if (D_0024145C[0] != 39) {
        int i;
        for (i = 0; i < *D_002412A0[0]; i++) {
            guiPlayerHudBundleUpdateMissionDef_Metropolis(&a0->unk18A0[i], i);
            guiMemoryMapUpdatePlayerHudBundle_Metropolis(a0, i);
        }
    }
}
