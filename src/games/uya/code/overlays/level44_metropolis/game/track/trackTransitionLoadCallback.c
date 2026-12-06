/* shelf-compile-profile: g8_opt_stack */
typedef unsigned char u8;
typedef unsigned long u64;
struct Slot {
    int unk00;
    u8 pad04[0xA - 4];
    short state;
    u8 pad0C[0x20 - 0xC];
    int handleIdx;
};
struct SndHandle {
    int val;
    u8 pad[0x7C];
};
struct Snd {
    u8 pad0[0xC0];
    struct SndHandle handles[16];
};
struct TrackState {
    u8 pad0[0x94];
    int unk94;
    short unk98;
    short unk9A;
    short unk9C;
    u8 pad9E[0xB0 - 0x9E];
    int unkB0;
};
extern struct Snd D_001FE1A0;
extern struct TrackState D_002257E0;
extern void trackStartStreamSlot_Metropolis(int, int, int, int *, int);
void trackTransitionLoadCallback_Metropolis(int a0, u64 arg1) {
    struct Slot *s = (struct Slot *)arg1;
    if (s == 0) return;
    s->unk00 = a0;
    if (s->handleIdx >= 0) {
        ((struct Snd *)((s->handleIdx << 7) + (u8 *)&D_001FE1A0))->handles[0].val = a0;
    }
    if (a0 != 0) {
        if (s->state == 1) {
            s->state = 2;
        }
    } else {
        trackStartStreamSlot_Metropolis(D_002257E0.unk98, D_002257E0.unk9C, D_002257E0.unkB0, &D_002257E0.unk94, D_002257E0.unk9A);
    }
}
