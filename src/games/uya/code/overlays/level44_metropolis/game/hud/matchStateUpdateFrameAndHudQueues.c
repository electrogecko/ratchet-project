typedef struct { int life, delay; char pad[12]; } Event;
typedef struct {
    int limit, start, active, frame, winner, unused;
    struct { short score, unused; } player[8];
    char pad[352];
    short penalty[8];
    int events;
    char gap[12];
    union {
        Event event[3];
        struct { char pad[56]; int end; } state;
    } queue;
    char tail[28];
    int *values;
} Match;

typedef struct {
    char pad[208];
    short team[8], id[8];
    char gap[144];
    int mode;
    char rest[19];
    signed char goal, target, pad2[4], teams;
} Settings;

typedef struct {
    char pad[188];
    unsigned char paused;
    char gap[107];
    int time, frame;
    char rest[56];
    unsigned char host;
} Game;

typedef struct { char pad[9508]; int hud, gap[3], sound; } Mission;
typedef struct { char pad[64]; int team; } Info;
typedef struct { int id; Info *info; } Session;
typedef struct { char pad[9560]; Session *session; } Player;

extern Match D_0034F2E0;
extern Game D_001A5E50;
extern int *D_002412A0;
extern int D_001A5FC0[], D_002415C0, D_00242A94;
extern int D_00249620, D_00249600[8];
extern char D_0034F4F8[][48];
extern unsigned char D_001DACD0;
extern float D_001A6BCC[];
extern Settings *D_002417C0;
extern Player *D_002494A0[8];
extern Mission *vaGetMissionDef_Metropolis(int);
extern void playerSoundClearQueuedPatternGroup_Metropolis(int);
extern void renderQueueScreenSpriteCallback_Metropolis(void (*)(void),int);
extern void levelRequestBlockingReload_Metropolis(int,int);
extern void func_1206F4(char *, char *);
extern void matchStateSendForwardedSummaryPacket_Metropolis(int);
extern void vaGameEndFunc_Metropolis(int);
extern void matchStateApplyElapsedTimeAdjustment_Metropolis(void);
extern void matchHudDrawEndStateMessageCallback_Metropolis(void);
extern void matchHudDrawTimedTextMessagesCallback_Metropolis(void);
extern void matchHudDrawScoreEventListCallback_Metropolis(void);

#define M D_0034F2E0
#define G D_001A5E50
#define S D_002417C0

void matchStateUpdateFrameAndHudQueues_Metropolis(void)
{
    int i, j, elapsed, k;

    if (M.queue.state.end) {
        register void (*cb)(void) __asm__("$16");
        for (i = 0; i < *D_002412A0; i++)
            playerSoundClearQueuedPatternGroup_Metropolis(vaGetMissionDef_Metropolis(i)->sound);

        M.queue.state.end++;
        __asm__("" : : : "memory");
        /* Materialize the callback before looking up view zero. */
        cb = matchHudDrawEndStateMessageCallback_Metropolis;
        __asm__ volatile("" : "+r"(cb) : : "memory");
        renderQueueScreenSpriteCallback_Metropolis(cb, vaGetMissionDef_Metropolis(0)->hud);

        if (M.queue.state.end >= 300) {
            int flag = *D_001A5FC0;
            int mode;

            __asm__("" : : "r"(flag));
            mode = 4;
            if (flag) {
                mode = 3;
                /* Align the shared store at the end of this path. */
                __asm__(".p2align 3" : : "r"(mode));
            }
            D_002415C0 = mode;
            D_00242A94 = 0;
            __asm__("" : : : "memory");
            levelRequestBlockingReload_Metropolis(39, 1);
        }
        return;
    }

    if (D_00249620) {
        for (i = 0; i < D_00249620; i++) {
            if (!--D_00249600[i]) {
                D_00249620--;
                if (i < D_00249620) {
                    D_00249600[i] = D_00249600[D_00249620];
                    func_1206F4(D_0034F4F8[i], D_0034F4F8[D_00249620]);
                }
            }
        }
        renderQueueScreenSpriteCallback_Metropolis(matchHudDrawTimedTextMessagesCallback_Metropolis, 0);
    }

    M.frame = G.frame;
    if (M.start == -1) {
        M.start = G.time;
        M.active = 1;
        if (G.host)
            matchStateSendForwardedSummaryPacket_Metropolis(-1);
    }
    if (D_001DACD0 || (M.limit != -1 && G.time - M.start >= M.limit))
        vaGameEndFunc_Metropolis(1);

    elapsed = G.time - M.start;
    if (!G.paused && elapsed > 0 && elapsed > *D_001A6BCC * 1000.f)
        matchStateApplyElapsedTimeAdjustment_Metropolis();

    if (G.host && !M.queue.state.end) {
        switch (S->mode) {
        case 0:
            if (M.winner != -1)
                vaGameEndFunc_Metropolis(3);
            break;
        case 1:
            if (S->target > 0) {
                if (M.values[2] >= S->target)
                    M.winner = 0;
                else if (M.values[3] >= S->target)
                    M.winner = 1;
                else
                    break;
                vaGameEndFunc_Metropolis(4);
            }
            break;
        case 2:
            if (S && S->goal > 0) {
                for (k = 0; k < 8; k++) {
                    if (S->teams) {
                        int score = 0;
                        for (j = 0; j < 8; j++)
                            if (S->id[j] != -1 && S->team[j] == k)
                                score += M.player[j].score - M.penalty[j];
                        if (score >= S->goal) {
                            M.winner = k;
                            vaGameEndFunc_Metropolis(2);
                            break;
                        }
                    } else if (S->id[k] != -1 &&
                               M.player[k].score - M.penalty[k] >= S->goal) {
                        M.winner = D_002494A0[k]->session->info->team;
                        vaGameEndFunc_Metropolis(2);
                        break;
                    }
                }
            }
            break;
        }
    }

    if (M.events && S) {
        register Match *m __asm__("$17") = &M;
        renderQueueScreenSpriteCallback_Metropolis(matchHudDrawScoreEventListCallback_Metropolis, 0);

        {
            register int z __asm__("$4") = 2;
            Event *e = m->queue.event;

            for (; z >= 0; z--, e++) {
                if (e->delay)
                    e->delay--;
                else if (e->life && !--e->life)
                    m->events--;
            }
        }
    }
}
