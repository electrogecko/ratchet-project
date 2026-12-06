/* shelf-compile-profile: g8_opt_stack */

typedef struct {
    char pad0[0x4C];
    int unk4C;
    char pad50[8];
    int unk58[3];
    int unk64[3];
    int unk70[3];
} NetData;

typedef struct {
    char pad[4];
    NetData *unk4;
} Sub2558;

typedef struct {
    char pad0[0x2544];
    int unk2544;
    char pad2548[0x10];
    Sub2558 *unk2558;
} Player;

extern int D_001A5A50[3][8];
extern int D_001A5AB0[3][8];
extern int D_001A5B10[3][8];
extern struct {
    char pad[0x128];
    int unk128;
} D_001A5E50;

void playerCopyReplicatedVectorLanesToNetData_Metropolis(Player *a0) {
    int idx = a0->unk2544;
    NetData *t1 = a0->unk2558->unk4;
    int i;
    for (i = 0; i < 3; i++) {
        t1->unk58[i] = D_001A5A50[i][idx];
        t1->unk64[i] = D_001A5AB0[i][idx];
        t1->unk70[i] = D_001A5B10[i][idx];
    }
    if (t1->unk4C < D_001A5E50.unk128 - 0x4B0) {
        t1->unk4C = D_001A5E50.unk128;
    }
}
