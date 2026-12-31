// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D6D2C D_001D6D18 D_001D6D14
struct ChallengeSlot
{
    int f0;
    short f4;
    short f6;
    int f8;
    int fc;
};

extern struct ChallengeSlot D_00257FC0[16];
extern int D_001D6D2C;
extern int D_001D6D18;
extern int D_001D6D14;
extern int networkIntegrityDecodeSecondaryChallengeRange_Metropolis(int, int *, short *);

int networkIntegrityQueueSecondaryChallenge_Metropolis(int a0)
{
    if (networkIntegrityDecodeSecondaryChallengeRange_Metropolis(a0, &D_00257FC0[D_001D6D2C].f0, &D_00257FC0[D_001D6D2C].f4) != 0)
    {
        int idx = D_001D6D2C;
        short token = (short)((D_001D6D18 << 6) | (unsigned short)D_001D6D14);
        D_00257FC0[idx].f6 = 1;
        D_00257FC0[idx].f8 = token;
        D_001D6D18++;
        D_001D6D2C = (idx + 1) & 0xF;
        return token;
    }
    return 0;
}
