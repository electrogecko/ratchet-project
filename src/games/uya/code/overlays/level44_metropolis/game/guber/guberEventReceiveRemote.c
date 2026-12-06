/* shelf-compile-profile: g8_opt_stack */

typedef struct {
    unsigned int unk0;
    int unk4;
    char pad8[0x48];
    int unk50;
} GuberEvent;

typedef struct {
    char pad0[8];
    int unk8;
    char padC[0x11C];
    int unk128;
} NetMgr;

extern NetMgr D_001A5E50;
GuberEvent *guberEventAlloc_Metropolis(void);
void memCopy_Metropolis(void *, void *, int);
void guberEventClampLateRemoteDuration_Metropolis(GuberEvent *);

int guberEventReceiveRemote_Metropolis(int a0, int a1, int a2, unsigned int *a3) {
    int s2 = ((*a3 >> 4) & 0x3F) + 0xC;
    if (D_001A5E50.unk8 != a2) {
        GuberEvent *s0 = guberEventAlloc_Metropolis();
        unsigned int hdr;
        memCopy_Metropolis(s0, a3, s2);
        s0->unk50 = -1;
        hdr = s0->unk0;
        if ((int)(s0->unk4 + (hdr >> 13) - D_001A5E50.unk128) < 0 && (hdr & 0xFFFFE000) != 0) {
            guberEventClampLateRemoteDuration_Metropolis(s0);
        }
    }
    return s2;
}
