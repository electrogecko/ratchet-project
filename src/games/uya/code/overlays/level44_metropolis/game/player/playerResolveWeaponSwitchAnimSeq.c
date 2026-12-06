/* shelf-compile-profile: g8_opt_stack */

typedef struct {
    char pad0[0xC];
    short unkC;
    char padE[0x13];
    signed char unk21;
    char pad22[0x5E];
} WepInfo;

typedef struct {
    char pad0[0x474];
    int unk474;
    int unk478;
    char pad47C[0x1589];
    unsigned char unk1A05;
    char pad1A06[2];
    unsigned char unk1A08;
} Player;

extern WepInfo D_003BA090[];
int playerHasWeaponUpgradeBit_Metropolis(Player *, int);

int playerResolveWeaponSwitchAnimSeq_Metropolis(Player *a0, int a1) {
    if (a1 != 0 && a0->unk1A05 != 0 && a0->unk1A08 == 0) {
        int s0 = -1;
        if (a0->unk474 == 2) {
            s0 = a0->unk478;
        }
        if (s0 != -1) {
            WepInfo *v0;
            if (playerHasWeaponUpgradeBit_Metropolis(a0, s0) != 0) {
                v0 = &D_003BA090[D_003BA090[s0].unk21];
            } else {
                v0 = &D_003BA090[s0];
            }
            return v0->unkC;
        }
    }
    return 0;
}
