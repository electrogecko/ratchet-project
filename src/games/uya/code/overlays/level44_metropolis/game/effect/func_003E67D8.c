/* shelf-compile-profile: g8_opt_stack_nosplit */
typedef unsigned char u8;
struct MobyPVar {
    int unk00;
    int unk04;
};
struct Moby {
    u8 pad0[0x68];
    struct MobyPVar *pvar;
};
extern struct Moby *D_002495C0[8];
int func_003E67D8(int target) {
    int i;
    for (i = 0; i < 8; i++) {
        if (D_002495C0[i] != 0 && D_002495C0[i]->pvar->unk04 == target) {
            return D_002495C0[i]->pvar->unk00;
        }
    }
    return 0;
}
