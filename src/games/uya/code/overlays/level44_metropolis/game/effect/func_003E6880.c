/* shelf-compile-profile: g8_opt_stack */
typedef unsigned char u8;
struct ChildPVar {
    u8 pad0[0x26C];
    int unk26C;
    u8 pad270[0x33E - 0x270];
    u8 unk33E;
};
struct ChildMoby {
    u8 pad0[0x68];
    struct ChildPVar *pvar;
};
struct PVar {
    u8 pad0[0x2FC];
    int count;
    u8 pad300[0x310 - 0x300];
    struct ChildMoby *children[8];
};
struct Moby {
    u8 pad0[0x68];
    struct PVar *pvar;
};
void func_003E6880(struct Moby *m, int val) {
    struct PVar *p = m->pvar;
    int i;
    for (i = 0; i < p->count; i++) {
        struct ChildPVar *cp = p->children[i]->pvar;
        cp->unk26C = val;
        cp->unk33E = 1;
    }
}
