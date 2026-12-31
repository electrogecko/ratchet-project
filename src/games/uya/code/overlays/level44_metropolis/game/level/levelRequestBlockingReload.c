// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D71E4 D_001DC930

typedef struct { // 0x180
    /* 0x000 */ char pad[24];
    /* 0x018 */ short state;
    /* 0x01a */ char gap[354];
    /* 0x17c */ int active;
} Context;

extern Context D_001A4560;
extern int D_001D71E4, D_001DC930, D_0024145C, D_00240580, D_0024057C;
extern void levelReloadRequestFilterNoop_Metropolis(int *);

void levelRequestBlockingReload_Metropolis(int level)
{
    levelReloadRequestFilterNoop_Metropolis(&level);
    D_001D71E4 = 1;
    D_00240580 = D_0024145C;
    D_001DC930 = level;

    if (level == -1) {
        if (D_001A4560.active)
            D_001A4560.active = 0;
        if (D_001A4560.state >= 0)
            D_001A4560.state = -1;
        D_0024057C &= ~512;
    }
}
