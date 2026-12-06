/* shelf-compile-profile: opt_stack_nosplit */
typedef struct {
    int a, b, c, d;
} Header16;
typedef struct {
    Header16 f0;
    int f10[16];
    int f50[16];
    int pad90[19];
    int fdc[16];
    int f11c[16];
    int f15c[16];
    char f19c[16];
    char f1ac[16];
    int f1bc;
    int f1c0;
    char pad1c4[0x4010];
    int f41d4;
    int f41d8;
} GroupData;
typedef struct {
    GroupData* f0;
} Group;
GroupData* uiEnsureGroupPoolInitialized_Metropolis(unsigned int);
void uiResetGroupState_Metropolis(Group*);
int uiInitGroupHandle_Metropolis(Group* a0, unsigned int a1) {
    int i;
    Header16 z;
    if (a1 < 5) {
        a0->f0 = uiEnsureGroupPoolInitialized_Metropolis(a1);
        a0->f0->f0 = z;
        for (i = 0; i < 16; i++) {
            a0->f0->f10[i] = 0;
        }
        for (i = 0; i < 16; i++) {
            *(int*)((i << 2) + (int)a0->f0 + 0x50) = 0;
        }
        for (i = 0; i < 16; i++) {
            a0->f0->fdc[i] = 0;
            a0->f0->f11c[i] = 0;
            a0->f0->f15c[i] = 0;
            a0->f0->f19c[i] = 0;
            a0->f0->f1ac[i] = 0;
        }
        a0->f0->f1bc = 0;
        a0->f0->f1c0 = 0;
        a0->f0->f41d4 = 0;
        a0->f0->f1c0 = a1;
        a0->f0->f41d8 = 0;
        uiResetGroupState_Metropolis(a0);
        return 1;
    }
    return 0;
}
