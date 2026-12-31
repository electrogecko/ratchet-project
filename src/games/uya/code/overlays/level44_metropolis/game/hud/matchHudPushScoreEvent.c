typedef struct {
    int scorer, victim, icon, timer, duration;
} Score;

typedef struct {
    char pad[424];
    int count;
    Score scores[3];
} Match;

typedef struct {
    char pad[9540];
    int index;
} Player;

extern Match D_0034F2E0;
extern int *D_002412A0;
extern Player *vaGetMissionDef_Metropolis(int);

void matchHudPushScoreEvent_Metropolis(int scorer, int victim, int icon)
{
    int slot = 0, i, local;
    int minimum = D_0034F2E0.scores[0].timer;
    Player *player;

    ++D_0034F2E0.count;
    if (*D_002412A0 < 3) {
        if (D_0034F2E0.count > 3)
            D_0034F2E0.count = 3;
    } else {
        if (D_0034F2E0.count > 2)
            D_0034F2E0.count = 2;
    }

    if (minimum > 0) {
        for (i = 0; i < (*D_002412A0 < 3 ? 3 : 2); ++i) {
            if (D_0034F2E0.scores[i].timer < minimum) {
                minimum = D_0034F2E0.scores[i].timer;
                slot = i;
            }
        }
    }

    local = -1;
    player = vaGetMissionDef_Metropolis(0);
    if (player)
        local = player->index;

    if (scorer == local) {
        D_0034F2E0.scores[slot].duration = 45;
        D_0034F2E0.scores[slot].timer = 180;
    } else {
        D_0034F2E0.scores[slot].duration = 15;
        D_0034F2E0.scores[slot].timer = 120;
    }

    D_0034F2E0.scores[slot].scorer = scorer;
    D_0034F2E0.scores[slot].victim = victim;
    D_0034F2E0.scores[slot].icon = icon;
}
