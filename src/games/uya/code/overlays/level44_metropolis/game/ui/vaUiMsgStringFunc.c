// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_1D73A8

extern int uiMsgFindEntryIndex_Metropolis(int id);
extern char D_1D73A8[4];
extern unsigned char *g_uiMsgEntryTable_Metropolis;

char *vaUiMsgStringFunc_Metropolis(int id)
{
    int index = uiMsgFindEntryIndex_Metropolis(id);
    register char *result __asm__("$2") = D_1D73A8;

    /* A missing ID retains the original fallback string. */
    if (index >= 0)
        result = *(char **)(g_uiMsgEntryTable_Metropolis + index * 16);
    return result;
}
