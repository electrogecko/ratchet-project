/* shelf-compile-profile: g8_opt_stack_nosplit */
typedef struct {
    char pad0[0x24C9];
    unsigned char unk24C9;
    char pad24CA[0x4E];
    unsigned char unk2518;
} MissionDef;

extern int D_00241298[];
extern unsigned char D_001DA778[4];
extern MissionDef *vaGetMissionDef_Metropolis(int);
extern void vaDrawScreenOverlay_Metropolis(int, int, int, int);

void uiUpdateAndDrawMissionDefOverlayFade_Metropolis(void) {
    MissionDef *m = vaGetMissionDef_Metropolis(D_00241298[0]);
    if (m->unk2518 != 0) {
        if (D_001DA778[m->unk24C9] < 0x60) {
            D_001DA778[m->unk24C9] += 2;
        }
    } else if (D_001DA778[m->unk24C9] != 0) {
        D_001DA778[m->unk24C9] -= 2;
    } else {
        return;
    }
    if (D_001DA778[m->unk24C9] != 0) {
        vaDrawScreenOverlay_Metropolis(0, 0, 0, D_001DA778[m->unk24C9]);
    }
}
