/* shelf-compile-profile: opt_stack_nosplit */
typedef unsigned char u8;
typedef struct Moby {
    u8 pad0[0x10];
    float unk10[4];
    u8 pad20[8];
    struct Moby *unk28;
    u8 pad2c[0x7e];
    short unkaa;
} Moby;
extern Moby *D_002485E8;
float vecDistance_Metropolis(float *, float *);

Moby *effectFindNearestOClass166f_Metropolis(Moby *a0) {
    Moby *best = 0;
    Moby *m = D_002485E8;
    float bestDist = 9999.0f;
    while (m != 0) {
        if (m->unkaa == 0x166F) {
            float d = vecDistance_Metropolis(a0->unk10, m->unk10);
            if (d < bestDist) {
                bestDist = d;
                best = m;
            }
        }
        m = m->unk28;
    }
    return best;
}
