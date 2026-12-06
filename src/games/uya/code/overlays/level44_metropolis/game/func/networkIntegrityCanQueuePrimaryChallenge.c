/* shelf-compile-profile: g8_opt_stack */
typedef struct {
    char pad0[8];
    int unk8;
    int unkC;
    char pad10[4];
} PrimaryChallengeEntry;

extern int D_001D6D14;
extern int D_001D6D10;
extern PrimaryChallengeEntry D_00257D40[0x10];

unsigned char networkIntegrityDecodePrimaryChallengeRange_Metropolis(int, int *, int *, unsigned short *);

int networkIntegrityCanQueuePrimaryChallenge_Metropolis(int a0, int *s0, int *s1, short *s2, unsigned char *s3) {
    unsigned short sp0;
    int sp4;
    int sp8;
    unsigned char t0;
    int i;
    if (((D_001D6D14 + 1) & 0xF) == D_001D6D10) {
        return 0;
    }
    t0 = networkIntegrityDecodePrimaryChallengeRange_Metropolis(a0, &sp4, &sp8, &sp0);
    for (i = 0; i < 0x10; i++) {
        if (sp4 == D_00257D40[i].unk8 && sp8 == D_00257D40[i].unkC) {
            return 0;
        }
    }
    if (s0 != 0) {
        *s0 = sp4;
        *s1 = sp8;
        *s2 = sp0;
        *s3 = t0;
    }
    return 1;
}
