/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef int s32;
typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    u128 anchor;
    u8 pad[0x460 - 16];
} PlayerCtx;

extern PlayerCtx D_24A1D0[];

void cameraCopyPlayerAnchor_Metropolis(u8 *cam, u128 *dst) {
    *dst = D_24A1D0[*(s32 *)(cam + 0x94)].anchor;
}
