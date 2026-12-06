/* shelf-compile-profile: opt_stack */
typedef struct {
    unsigned char pad0[0xdc];
    int unkdc[16];
    int unk11c[16];
} GroupData;

typedef struct {
    GroupData* unk00;
} GroupWrap;

extern int uiGetMenuHandleState_Metropolis(int);

int uiQueueHandleInGroup_Metropolis(GroupWrap* grp, int handle) {
    int res = -1;
    if (uiGetMenuHandleState_Metropolis(handle) == 0) {
        int i;
        for (i = 0; i < 16; i++) {
            if (grp->unk00->unkdc[i] == 0 && grp->unk00->unk11c[i] == 0) {
                grp->unk00->unk11c[i] = handle;
                res = i;
                break;
            }
        }
    }
    return res;
}
