/* shelf-compile-profile: g8_opt_stack */
typedef struct {
    char pad0[0x48];
    short unk48;
    short unk4A;
    char pad4C[0xC];
    int unk58;
    int unk5C;
    char pad60[0x10];
    int unk70;
    int unk74;
    int unk78;
    char pad7C[0x14];
} Slot90;

typedef struct {
    char pad0[0x1C0];
    int unk1C0;
    int unk1C4;
} Sub2534;

typedef struct {
    char pad0[0x2534];
    Sub2534 *unk2534;
    char pad2538[0xC];
    int unk2544;
} MissionDef;

extern Slot90 D_003B6310[];
extern unsigned char D_001DAE20[4];
extern MissionDef *vaGetMissionDef_Metropolis(int);
extern int padMapMaskForControlScheme_Metropolis(int, int);
extern void func_0053A2B8(MissionDef *);

void hudNotifyInitializeSlotCallback_Metropolis(Slot90 *slot) {
    int idx = (slot - D_003B6310) - 8;
    MissionDef *m = vaGetMissionDef_Metropolis(idx);
    int mask = padMapMaskForControlScheme_Metropolis(8, m->unk2544);
    Sub2534 *s = m->unk2534;
    if (s->unk1C0 & (mask | 2)) {
        s->unk1C4 = 0;
        D_001DAE20[idx] = 5;
    } else {
        D_001DAE20[idx] = 0;
    }
    func_0053A2B8(m);
    slot->unk58 = 0xD2;
    slot->unk5C = 0xC8;
    slot->unk74 = -2;
    slot->unk78 = 0x1E;
    slot->unk48 = 0;
    slot->unk4A = 0;
    slot->unk70 = 0;
}
