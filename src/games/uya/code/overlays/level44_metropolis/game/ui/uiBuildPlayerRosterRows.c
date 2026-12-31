// shelf-compile-profile: g32_opt_stack_ps2eeas_g32

typedef struct PlayerRow PlayerRow;
struct PlayerRow {
    char *name;
    int score, deaths, diff, index, team;
    PlayerRow *next;
};

typedef struct {
    char *name;
    int score, deaths, diff, team;
    PlayerRow *head;
} TeamRow;

typedef struct {
    char names[8][16];
    char pad[256];
    int mode;
} Match;

typedef struct {
    char pad[24];
    short stats[8][2];
    char gap[16];
    unsigned char scores[8], deaths[8];
    char rest[320];
    short penalties[8];
} Stats;

typedef struct { char pad[9544]; int team; } Player;

extern Match *D_002417C0;
extern Stats D_0034F2E0;
extern Player *D_002494A0[8];
extern char *matchHudGetEndStateActorLabelString_Metropolis(int);

int uiBuildPlayerRosterRows_Metropolis(TeamRow *rows, PlayerRow *players)
{
    int alt = 0;
    int i, j, count = 0, n;
    TeamRow temp;

    if (D_002417C0)
        alt = D_002417C0->mode == 1;
    for (i = 0; i < 8; i++) {
        if (D_002494A0[i]) {
            players[count].name = D_002417C0->names[i];
            players[count].next = 0;
            if (alt) {
                players[count].deaths = D_0034F2E0.deaths[i];
                players[count].score = D_0034F2E0.scores[i];
            } else {
                players[count].deaths = D_0034F2E0.stats[i][1];
                players[count].score = D_0034F2E0.stats[i][0] - D_0034F2E0.penalties[i];
            }
            players[count].index = i;
            players[count].team = D_002494A0[i]->team;
            players[count].diff = players[count].score - players[count].deaths;
            count++;
        }
        rows[i].head = 0;
        rows[i].team = -1;
    }

    n = count;
    count = 0;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < n; j++) {
            PlayerRow *p;

            if (players[j].team != i)
                continue;
            if (!rows[count].head) {
                rows[count].name = matchHudGetEndStateActorLabelString_Metropolis(i);
                rows[count].head = &players[j];
                rows[count].deaths = players[j].deaths;
                rows[count].score = players[j].score;
                rows[count].diff = players[j].diff;
                rows[count].team = i;
            } else {
                p = rows[count].head;
                rows[count].deaths += players[j].deaths;
                rows[count].score += players[j].score;
                if (p->diff < players[j].diff) {
                    players[j].next = p;
                    rows[count].head = &players[j];
                } else {
                    /* Preserve slot order among players with equal differences. */
                    for (; p->next; p = p->next) {
                        if (players[j].diff > p->next->diff)
                            break;
                    }
                    players[j].next = p->next;
                    p->next = &players[j];
                }
            }
        }
        if (rows[count].head)
            count++;
    }

    for (i = 1; i < count; i++) {
        temp = rows[i];
        j = i;
        while (j > 0 && (rows[j - 1].score < temp.score ||
               (rows[j - 1].score == temp.score && rows[j - 1].deaths > temp.deaths))) {
            rows[j] = rows[j - 1];
            j--;
        }
        if (j != i)
            rows[j] = temp;
    }

    return count;
}
