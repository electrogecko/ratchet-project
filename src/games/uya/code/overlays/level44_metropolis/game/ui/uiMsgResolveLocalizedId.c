/* shelf-compile-profile: opt_stack */

extern int uiMsgFindEntryIndex_Metropolis(int id);

int uiMsgResolveLocalizedId_Metropolis(int id) {
    int idx = uiMsgFindEntryIndex_Metropolis(id);
    short alt = *(short *)(*(char **)0x00248340 + idx * 16 + 12);
    if (alt > 0 && (*(unsigned char **)0x002412e4)[1360] != 0) {
        return alt;
    }
    return id;
}
