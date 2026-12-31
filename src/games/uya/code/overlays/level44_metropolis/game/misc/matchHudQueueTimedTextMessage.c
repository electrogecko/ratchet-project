// shelf-compile-profile: g32_opt_stack_ps2eeas_g32
extern char D_0034F4F8[];
extern int D_00249600[8], D_00249620;
extern char *vaUiMsgStringFunc_Metropolis(int);
extern int D_00120048(char *, const char *, int);

void matchHudQueueTimedTextMessage_Metropolis(int value)
{
    char *slot = D_0034F4F8 + D_00249620 * 48;
    D_00120048(slot, vaUiMsgStringFunc_Metropolis(0x1877), value);
    D_00249600[D_00249620] = 1800;
    ++D_00249620;
}
