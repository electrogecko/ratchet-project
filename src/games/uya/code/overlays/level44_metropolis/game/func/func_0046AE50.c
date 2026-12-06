/* shelf-compile-profile: g8_opt_stack */
typedef unsigned char u8;
struct ClassRec {
    u8 pad0[0x2E];
    short unk2E;
};
struct Moby {
    u8 pad0[0x24];
    struct ClassRec *pclass;
};
int func_0046AE50(struct Moby *m, int idx) {
    struct ClassRec *c = m->pclass;
    if (c->unk2E == 0) return 0;
    return ((u8 *)(idx + (int)((u8 *)c + (c->unk2E << 4))))[1] != 0xFF;
}
