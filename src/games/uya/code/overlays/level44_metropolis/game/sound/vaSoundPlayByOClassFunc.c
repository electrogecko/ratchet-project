/* shelf-compile-profile: opt_stack */

struct SoundDef {
    char pad0[13];
    unsigned char count;
    char pad1[40 - 14];
    char *entries;
};

struct SoundInst {
    char pad0[202];
    short f202;
    char pad1[220 - 204];
    int f220;
    char pad2[264 - 224];
    int f264;
};

extern unsigned char D_0026E850[];
extern struct SoundDef *D_0026DE00[];
extern char D_001FE1A0[];

extern int vaSoundPlayFunc_Metropolis(char *, int, int, int, int);

int vaSoundPlayByOClassFunc_Metropolis(int idx, int a1, int a2, int oclass) {
    struct SoundDef *def = D_0026DE00[D_0026E850[oclass]];
    char *entries;
    int h;
    if (!def) {
        return -1;
    }
    entries = def->entries;
    if (!entries || idx >= def->count) {
        return -1;
    }
    h = vaSoundPlayFunc_Metropolis(entries + (idx << 5), a1, a2, 0, 1024);
    if (h >= 0) {
        struct SoundInst *inst = (struct SoundInst *)(D_001FE1A0 + (h << 7));
        inst->f220 = a2;
        inst->f202 = idx;
        inst->f264 = oclass;
    }
    return h;
}
