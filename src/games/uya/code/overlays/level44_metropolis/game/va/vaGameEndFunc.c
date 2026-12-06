/* shelf-compile-profile: g8_opt_stack */
typedef struct {
    char pad0[8];
    short unk8;
    short unkA;
    short unkC;
} MatchSub;
typedef struct {
    int unk0;
    int unk4;
    int unk8;
    unsigned char unkC;
    char padD[3];
    int unk10;
    char pad14[4];
    char unk18[0x20];
    char unk38[0x18];
    char unk50[0x10];
    char pad60[0x198 - 0x60];
    char unk198[0x10];
    char pad1A8[0x210 - 0x1A8];
    MatchSub *unk210;
} MatchState;
typedef struct {
    char pad0[4];
    int unk4;
    char pad8[0x168 - 8];
    unsigned char unk168;
    char pad169[7];
    int unk170;
    char pad174[0x7D4 - 0x174];
    unsigned char unk7D4;
} NetSys;
typedef struct { char b0[16]; } B16;
typedef struct { char b0[32]; } B32;
typedef struct { char b0[8]; } B8;
extern NetSys D_001A5E50;
extern MatchState D_0034F2E0;
void func_14AD08(int, int, int, int, int, void *);
void matchStateFinalizeEndState_Metropolis(int);

void vaGameEndFunc_Metropolis(int a0) {
    if (D_001A5E50.unk168 != 0) {
        struct {
            unsigned char f0;
            char pad1[3];
            int f4;
            int f8;
            unsigned char fC;
            unsigned char fD;
            short fE;
            short f10;
            char pad12[0xA];
            int f1C;
            B32 f20;
            B16 f40;
            B8 f50;
            B8 f58;
            B8 f60;
        } pkt;
        pkt.fC = 0x82;
        pkt.fD = D_0034F2E0.unkC;
        pkt.f4 = D_0034F2E0.unk0;
        pkt.f8 = D_0034F2E0.unk4;
        pkt.f0 = a0;
        pkt.f1C = D_0034F2E0.unk10;
        pkt.f10 = D_0034F2E0.unk210->unkC;
        pkt.fE = D_0034F2E0.unk210->unk8;
        pkt.f20 = *(B32 *)D_0034F2E0.unk18;
        pkt.f40 = *(B16 *)D_0034F2E0.unk198;
        pkt.f50 = *(B8 *)(D_0034F2E0.unk38 + 0x0);
        pkt.f58 = *(B8 *)(D_0034F2E0.unk38 + 0x10);
        pkt.f60 = *(B8 *)(D_0034F2E0.unk38 + 0x18);
        if (D_001A5E50.unk170 == 0) {
            func_14AD08(D_001A5E50.unk7D4 | 0x40, D_001A5E50.unk4, -1, *(int *)0x24073C, 0x68, &pkt);
        }
        matchStateFinalizeEndState_Metropolis(a0);
    }
}
