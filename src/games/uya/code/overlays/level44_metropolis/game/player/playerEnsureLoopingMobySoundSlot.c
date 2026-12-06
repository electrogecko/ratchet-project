/* shelf-compile-profile: g8_opt_stack */

typedef struct {
    char pad[0xD0];
    unsigned char unkD0;
    char padD1[0xB];
    int unkDC;
} SoundSlot;

typedef struct {
    char pad[0x2400];
    int unk2400[9];
    int unk2424[9];
} Player;

extern char D_001FE1A0[];
int vaSoundMobyPlayFunc_Metropolis(int, int, int);

void playerEnsureLoopingMobySoundSlot_Metropolis(Player *a0, int a1, int a2, int a3) {
    int slot = a0->unk2400[a1];
    if (slot == -1 ||
        ((SoundSlot *)(D_001FE1A0 + (slot << 7)))->unkDC != a2 ||
        ((SoundSlot *)(D_001FE1A0 + (slot << 7)))->unkD0 == 0) {
        a0->unk2400[a1] = vaSoundMobyPlayFunc_Metropolis(a3, 4, a2);
    }
    a0->unk2424[a1] = a2;
}
