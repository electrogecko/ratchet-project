/* shelf-compile-profile: opt_stack */
typedef struct {
    char pad0[0xC];
    short fC;
    char padE[0x21 - 0xE];
    signed char f21;
    char pad22[0x80 - 0x22];
} WepEntry;
typedef struct {
    char pad0[0x34];
    int (*f34)(void *, int, int, int, int);
} PlayerVtable;
typedef struct {
    char pad0[0x14];
    PlayerVtable *vt;
    char pad18[0x190 - 0x18];
    float f190[4];
    char pad1A0[0x3FC - 0x1A0];
    int f3FC;
    char pad400[0x474 - 0x400];
    int f474;
    int f478;
    char pad47C[0x748 - 0x47C];
    int f748;
    char pad74C[0x754 - 0x74C];
    int f754;
    char pad758[0xFB4 - 0x758];
    float fFB4;
    char padFB8[0x1A05 - 0xFB8];
    unsigned char f1A05;
    char pad1A06;
    unsigned char f1A07;
    unsigned char f1A08;
    char pad1A09[0x2448 - 0x1A09];
    int f2448;
    int f244C;
} Player;
extern WepEntry D_003BA090[];
void playerResolvePendingWeaponSwitch_Metropolis(Player *);
int playerHasWeaponUpgradeBit_Metropolis(Player *, int);
void vecClampLengthInPlace_Metropolis(float *, float);
void playerTransitionAnim_Metropolis(Player *, int, int, int, float);

int playerTryPendingWeaponSwitchAnim_Metropolis(Player *a0) {
    int s1;
    WepEntry *w;
    if (a0->f1A07 == 0 || a0->f1A05 == 0 || a0->f1A08 != 0) {
        return 0;
    }
    if (a0->f474 == 2) {
        s1 = a0->f478;
    } else {
        s1 = -1;
    }
    if (s1 != a0->f244C) {
        playerResolvePendingWeaponSwitch_Metropolis(a0);
        return 0;
    }
    if (a0->f3FC < 5) {
        return 0;
    }
    if (playerHasWeaponUpgradeBit_Metropolis(a0, s1) != 0) {
        w = &D_003BA090[D_003BA090[s1].f21];
    } else {
        w = &D_003BA090[s1];
    }
    s1 = w->fC;
    if (a0->vt->f34(a0, 0, 0, 0, 1) != 0) {
        vecClampLengthInPlace_Metropolis(a0->f190, 0.025000002f);
        if (a0->fFB4 > 0.025000002f) {
            a0->fFB4 = 0.025000002f;
        }
        playerTransitionAnim_Metropolis(a0, s1, 0, 0, 11.0f);
        if (a0->f748 != 0) {
            a0->f754 = 1;
        }
        a0->f2448 = s1;
        return 1;
    }
    return 0;
}
