// shelf-compile-profile: g32_opt_stack_ps2eeas_g32
// shelf-hoist-only: D_1D8598 D_1D85B8 D_1D85D8 D_1D8590

extern const char *vaUiMsgStringFunc_Metropolis(int id);
extern int func_120048(char *dst, const char *format, ...);
extern const char *D_2B3100[6][3];
extern const char *D_002B3148[12][3];
extern const char D_243EC8[];
extern char D_1D8598[32], D_1D85B8[32];
extern char D_1D85D8[8], D_1D8590[8];

void uiBuildPauseControlsTextTables_Metropolis(void)
{
    /* Populate one column at a time, including lookups for message zero. */
    D_2B3100[0][0] = vaUiMsgStringFunc_Metropolis(4953);
    D_2B3100[1][0] = vaUiMsgStringFunc_Metropolis(402);
    D_2B3100[2][0] = vaUiMsgStringFunc_Metropolis(402);
    D_2B3100[3][0] = vaUiMsgStringFunc_Metropolis(571);
    D_2B3100[4][0] = vaUiMsgStringFunc_Metropolis(374);
    D_2B3100[5][0] = vaUiMsgStringFunc_Metropolis(374);

    D_2B3100[0][1] = vaUiMsgStringFunc_Metropolis(4951);
    D_2B3100[1][1] = vaUiMsgStringFunc_Metropolis(403);
    D_2B3100[2][1] = vaUiMsgStringFunc_Metropolis(403);
    D_2B3100[3][1] = vaUiMsgStringFunc_Metropolis(570);
    D_2B3100[4][1] = vaUiMsgStringFunc_Metropolis(373);
    D_2B3100[5][1] = vaUiMsgStringFunc_Metropolis(373);

    D_2B3100[0][2] = vaUiMsgStringFunc_Metropolis(4952);
    D_2B3100[1][2] = vaUiMsgStringFunc_Metropolis(0);
    D_2B3100[2][2] = vaUiMsgStringFunc_Metropolis(0);
    D_2B3100[3][2] = vaUiMsgStringFunc_Metropolis(569);
    D_2B3100[4][2] = vaUiMsgStringFunc_Metropolis(0);
    D_2B3100[5][2] = vaUiMsgStringFunc_Metropolis(0);

    func_120048(D_1D8598, D_243EC8, 22, vaUiMsgStringFunc_Metropolis(6182));
    func_120048(D_1D85B8, D_243EC8, 23, vaUiMsgStringFunc_Metropolis(6173));

    /* The third profile uses both formatted strings. */
    D_002B3148[0][0] = vaUiMsgStringFunc_Metropolis(6157);
    D_002B3148[1][0] = vaUiMsgStringFunc_Metropolis(6154);
    D_002B3148[2][0] = D_1D85D8;
    D_002B3148[3][0] = vaUiMsgStringFunc_Metropolis(6155);
    D_002B3148[4][0] = vaUiMsgStringFunc_Metropolis(6153);
    D_002B3148[5][0] = vaUiMsgStringFunc_Metropolis(6172);
    D_002B3148[6][0] = vaUiMsgStringFunc_Metropolis(6158);
    D_002B3148[7][0] = vaUiMsgStringFunc_Metropolis(6475);
    D_002B3148[8][0] = vaUiMsgStringFunc_Metropolis(6160);
    D_002B3148[9][0] = vaUiMsgStringFunc_Metropolis(6161);
    D_002B3148[10][0] = vaUiMsgStringFunc_Metropolis(6156);
    D_002B3148[11][0] = vaUiMsgStringFunc_Metropolis(2278);

    D_002B3148[0][1] = vaUiMsgStringFunc_Metropolis(6166);
    D_002B3148[1][1] = vaUiMsgStringFunc_Metropolis(6475);
    D_002B3148[2][1] = D_1D8590;
    D_002B3148[3][1] = vaUiMsgStringFunc_Metropolis(6163);
    D_002B3148[4][1] = vaUiMsgStringFunc_Metropolis(6174);
    D_002B3148[5][1] = vaUiMsgStringFunc_Metropolis(6172);
    D_002B3148[6][1] = vaUiMsgStringFunc_Metropolis(6166);
    D_002B3148[7][1] = vaUiMsgStringFunc_Metropolis(6475);
    D_002B3148[8][1] = vaUiMsgStringFunc_Metropolis(6168);
    D_002B3148[9][1] = vaUiMsgStringFunc_Metropolis(6169);
    D_002B3148[10][1] = vaUiMsgStringFunc_Metropolis(6165);
    D_002B3148[11][1] = vaUiMsgStringFunc_Metropolis(2278);

    D_002B3148[0][2] = vaUiMsgStringFunc_Metropolis(6176);
    D_002B3148[1][2] = vaUiMsgStringFunc_Metropolis(6475);
    D_002B3148[2][2] = D_1D8598;
    D_002B3148[3][2] = D_1D85B8;
    D_002B3148[4][2] = vaUiMsgStringFunc_Metropolis(6174);
    D_002B3148[5][2] = vaUiMsgStringFunc_Metropolis(6181);
    D_002B3148[6][2] = vaUiMsgStringFunc_Metropolis(6176);
    D_002B3148[7][2] = vaUiMsgStringFunc_Metropolis(6475);
    D_002B3148[8][2] = vaUiMsgStringFunc_Metropolis(6178);
    D_002B3148[9][2] = vaUiMsgStringFunc_Metropolis(6179);
    D_002B3148[10][2] = vaUiMsgStringFunc_Metropolis(6175);
    D_002B3148[11][2] = vaUiMsgStringFunc_Metropolis(2278);
}
