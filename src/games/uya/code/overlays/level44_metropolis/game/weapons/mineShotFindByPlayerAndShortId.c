/* shelf-compile-profile: shared */

struct MineList_Metropolis {
    short ids[64];
};

extern struct MineList_Metropolis g_mineLists_Metropolis[];

void *mineShotFindByPlayerAndShortId_Metropolis(int player, int targetId) {
    int i;
    for (i = 1; i <= g_mineLists_Metropolis[player].ids[0]; i++) {
        char *moby = *(char **)0x002485dc + (g_mineLists_Metropolis[player].ids[i] * 256);
        char *pvar = *(char **)(moby + 104);
        if (pvar && *(short *)(pvar + 126) == targetId) {
            return moby;
        }
    }
    return 0;
}
