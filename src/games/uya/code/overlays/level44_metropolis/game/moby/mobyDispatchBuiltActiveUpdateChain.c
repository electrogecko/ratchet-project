/* shelf-compile-profile: g8_opt_stack_nosplit */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef struct Moby {
    u8 pad0[0x20];
    s8 unk20;
    u8 pad21[7];
    struct Moby *unk28;
    u8 pad2c[8];
    u16 unk34;
    u8 pad36[0x2e];
    void (*unk64)(struct Moby *);
} Moby;
extern int D_002485EC[];
extern Moby *D_001DCD58;
Moby *mobyBuildActiveUpdateChainVu_Metropolis(int *);
void mobyAnimTickMain_Metropolis(Moby *);
void mobyRefreshTransformBoundsAndGrid_Metropolis(Moby *);

void mobyDispatchBuiltActiveUpdateChain_Metropolis(void) {
    Moby *s0;
    D_001DCD58 = mobyBuildActiveUpdateChainVu_Metropolis(D_002485EC);
    s0 = D_001DCD58;
    while (s0 != 0) {
        if (s0->unk20 >= 0) {
            if ((s0->unk34 & 0x40) == 0) {
                mobyAnimTickMain_Metropolis(s0);
            }
            if (s0->unk64 != 0 && (s0->unk34 & 2) == 0) {
                s0->unk64(s0);
            }
            if ((s0->unk34 & 4) == 0) {
                mobyRefreshTransformBoundsAndGrid_Metropolis(s0);
            }
        }
        s0 = s0->unk28;
    }
}
