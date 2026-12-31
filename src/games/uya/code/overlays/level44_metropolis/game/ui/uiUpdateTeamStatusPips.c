// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DD074 D_001DD070 D_001D7EE4

typedef struct {
    int pad[125];
    int size;
    int reserved[5];
    int *settings;
} MatchState;

extern MatchState D_0034F2E0;
extern int *D_002412A0;
extern int D_001DD074;
extern int D_001DD070;
extern int D_001D7EE4;
extern int vaWidgetSetPosition_Metropolis(int id, float x, float y);
extern int vaWidgetSetScale_Metropolis(int id, float x, float y);
extern int vaWidgetSetFrameContainerFlags_Metropolis(int id, int mask, int enabled);
extern int vaWidgetSetColor_Metropolis(int id, int color);

void uiUpdateTeamStatusPips_Metropolis(void)
{
    int team0 = 0;
    int team1 = 0;
    int scan, i;
    float width, start;

    for (scan = 0; scan < 8; scan++) {
        int team = D_0034F2E0.settings[42 + scan];

        if (team == 0)
            team0++;
        else if (team == 1)
            team1++;
    }

    /* Cache the layout size once, but count the two teams on every update. */
    if (!D_001DD074) {
        D_001DD070 = D_0034F2E0.size;
        D_001DD074 = 1;
    }

    width = 0.5f / (D_001DD070 + (D_001DD070 + 1));
    start = width * 1.5f + 0.25f;
    for (i = 0; i < D_001DD070; i++) {
        int id = 0x7001B + i;
        float x = start + (i * 2.0f) * width;
        int empty;
        long color;

        vaWidgetSetFrameContainerFlags_Metropolis(id, 1, 1);
        vaWidgetSetPosition_Metropolis(id, x, 0.5f);
        vaWidgetSetScale_Metropolis(id, width, 0.018f);
        empty = D_001DD070 - (team1 + team0);
        if (i < team0)
            color = 0x60FF0000;
        else if (i < team0 + empty)
            color = D_001D7EE4;
        else
            color = 0x600000FF;
        vaWidgetSetColor_Metropolis(id, color);
    }

    for (i = D_001DD070; i < 7; i++)
        vaWidgetSetFrameContainerFlags_Metropolis(0x7001B + i, 1, 0);

    vaWidgetSetPosition_Metropolis(0x70022, 0.5f, 0.5f);
    vaWidgetSetFrameContainerFlags_Metropolis(0x70022, 1, 1);
    vaWidgetSetColor_Metropolis(0x70022, 0x60000000);
    vaWidgetSetScale_Metropolis(0x70022, 0.48f, 0.02f);
    if (*D_002412A0 < 3)
        vaWidgetSetFrameContainerFlags_Metropolis(0x7001A, 1, 0);
}
