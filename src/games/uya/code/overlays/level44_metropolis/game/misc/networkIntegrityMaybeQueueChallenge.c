/* shelf-compile-profile: g8_opt_stack */
typedef struct {
    char pad0[4];
    int unk4;
    char pad8[8];
    int unk10;
} PVar;
typedef struct {
    char pad0[0x20];
    unsigned char unk20;
    char pad21[0x47];
    PVar *unk68;
} Moby;
typedef struct {
    char pad0[8];
    int unk8;
    char padC[0x11C];
    int unk128;
    int unk12C;
} NetMgr;
extern NetMgr D_001A5E50;
int randomIntMod_Metropolis(int);
int networkIntegrityHasQueuedChallengeEvent_Metropolis(Moby *);
void networkIntegrityQueueChallengeEvent_Metropolis(Moby *);

int networkIntegrityMaybeQueueChallenge_Metropolis(Moby *a0, int a1) {
    PVar *pv = a0->unk68;
    int s0;
    int n, rem, slot, chk, sub_rem;
    if (a1 != 0) {
        return 0;
    }
    s0 = a0->unk20;
    if (s0 != 0) {
        if (s0 != 1) {
            return 0;
        }
        n = (D_001A5E50.unk12C < 9) ? D_001A5E50.unk12C : 8;
        if (n <= a1) {
            n = s0;
        }
        rem = D_001A5E50.unk128 % (n * 10000);
        slot = rem / 10000;
        sub_rem = rem - slot * 10000;
        chk = (slot < 8) ? slot : 7;
        if (chk < 0) {
            chk = 0;
        }
        if (chk != D_001A5E50.unk8) {
            return 0;
        }
        if (sub_rem >= 5000) {
            return 0;
        }
        if (pv->unk10 != 0) {
            return 0;
        }
        if (pv->unk4 + 0xAFC8 >= D_001A5E50.unk128) {
            return 0;
        }
        if (randomIntMod_Metropolis(0xFA) != s0) {
            return 0;
        }
        if (networkIntegrityHasQueuedChallengeEvent_Metropolis(a0) != 0) {
            return 0;
        }
        networkIntegrityQueueChallengeEvent_Metropolis(a0);
    }
    return 0;
}
