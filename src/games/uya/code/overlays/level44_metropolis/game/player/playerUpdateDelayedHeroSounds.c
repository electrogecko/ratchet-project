/* shelf-compile-profile: g8_opt_stack */
typedef unsigned char u8;
typedef struct {
    short unk0;
    short unk2;
    short unk4;
    short unk6;
} DelayedSnd;
typedef struct {
    u8 pad0[0x37B];
    u8 unk37B;
    u8 pad37C[0x23F0 - 0x37C];
    DelayedSnd unk23F0[2];
} Player;
int vaFastDecTimeShort_Metropolis(short *);
void playerPlayIndexedAnimVariantSound_Metropolis(Player *, int, int, int, int);
void vaSoundHeroPlayFunc_Metropolis(Player *, int, int);

void playerUpdateDelayedHeroSounds_Metropolis(Player *s1) {
    int i;
    for (i = 0; i < 2; i++) {
        if (vaFastDecTimeShort_Metropolis(&s1->unk23F0[i].unk4) == 2) {
            s1->unk23F0[i].unk0 = 0;
            if (s1->unk23F0[i].unk2 == 0x1C) {
                playerPlayIndexedAnimVariantSound_Metropolis(s1, s1->unk37B, 1, 1, 0x32);
            } else {
                vaSoundHeroPlayFunc_Metropolis(s1, s1->unk23F0[i].unk2, s1->unk23F0[i].unk6);
            }
        }
    }
}
