/* shelf-compile-profile: g8_opt_stack */
typedef struct {
    unsigned char unk0;
    unsigned char unk1;
    short unk2;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
} PrimaryChallengeEntry;

extern int D_001D6D14;
extern int D_001D6D18;
extern PrimaryChallengeEntry D_00257D40[0x10];

int networkIntegrityCanQueuePrimaryChallenge_Metropolis(int, int *, int *, unsigned short *, unsigned char *);

short networkIntegrityQueuePrimaryChallenge_Metropolis(int a0) {
    unsigned short sp0;
    unsigned char sp2;
    int sp4;
    int sp8;
    if (a0 != 0 && networkIntegrityCanQueuePrimaryChallenge_Metropolis(a0, &sp4, &sp8, &sp0, &sp2) != 0) {
        short t2 = (D_001D6D14 & 0xFFFF) | ((D_001D6D18 & 0xFFFF) << 6);
        D_00257D40[D_001D6D14].unk1 = sp2;
        D_00257D40[D_001D6D14].unk8 = sp4;
        D_00257D40[D_001D6D14].unkC = sp8;
        if (sp2 == 0) {
            D_00257D40[D_001D6D14].unk4 = sp4;
        } else {
            D_00257D40[D_001D6D14].unk4 = sp8;
        }
        D_001D6D18++;
        D_00257D40[D_001D6D14].unk0 = sp0;
        D_00257D40[D_001D6D14].unk2 = t2;
        D_00257D40[D_001D6D14].unk10 = -1;
        D_001D6D14 = (D_001D6D14 + 1) & 0xF;
        return t2;
    }
    return 0;
}
