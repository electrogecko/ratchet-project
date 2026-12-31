// shelf-compile-profile: g8_opt_stack

typedef struct {
    int unk0;
    int unk4;
    unsigned char unk8;
    char pad9[3];
    unsigned char unkC;
    char padD[3];
    int unk10;
    char pad14[4];
    char unk18[0x20];
    char unk38[0x28];
    char pad60[0x198 - 0x60];
    char unk198[0x10];
    char pad1A8[0x20C - 0x1A8];
    unsigned char *slots;
} MatchState;
typedef struct {
    char pad0[4];
    int unk4;
    char pad8[0xBC - 8];
    unsigned char pending;
    char padBD[0x168 - 0xBD];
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

void matchStateSendForwardedSummaryPacket_Metropolis(int recipient)
{
    int i;
    unsigned char *slots;
    struct {
        unsigned char f0;
        char pad1[3];
        int f4;
        int f8;
        unsigned char fC;
        unsigned char fD;
        short fE;
        short f10;
        unsigned char players[8];
        char pad1A[2];
        int f1C;
        B32 f20;
        B16 f40;
        B8 f50;
        B8 f58;
        B8 f60;
    } pkt;

    /* The forwarded variant leaves bytes 0..3, 14..17 and 26..27 untouched. */
    pkt.fC = D_0034F2E0.unk8;
    pkt.fD = D_0034F2E0.unkC;
    pkt.f4 = D_0034F2E0.unk0;
    pkt.f8 = D_0034F2E0.unk4;
    pkt.f1C = -1;
    pkt.f20 = *(B32 *)D_0034F2E0.unk18;
    pkt.f40 = *(B16 *)D_0034F2E0.unk198;
    pkt.f50 = *(B8 *)(D_0034F2E0.unk38 + 0x0);
    pkt.f58 = *(B8 *)(D_0034F2E0.unk38 + 0x10);
    pkt.f60 = *(B8 *)(D_0034F2E0.unk38 + 0x18);

    slots = D_0034F2E0.slots;
    D_001A5E50.pending = 0;
    for (i = 0; i < 8; ++i)
        pkt.players[i] = slots[0x88 + 4 * i];

    if (D_001A5E50.unk170 == 0) {
        func_14AD08(D_001A5E50.unk7D4 | 0x40, D_001A5E50.unk4, recipient,
                    *(int *)0x24073C, 0x68, &pkt);
    }
}
