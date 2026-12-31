typedef unsigned char u8;

typedef struct {
    int active, tick;
} Network;

typedef struct {
    int links[8];
    Network net;
    int pad, index, target, path, pulse, meter, terrain;
} State;

typedef struct {
    u8 pad[104];
    State *p;
    u8 gap[148];
} Moby;

typedef struct {
    unsigned flags;
    int time;
} Event;

typedef struct {
    u8 pad[168];
    int teams[8];
} Control;

typedef struct {
    u8 pad[56];
    u8 captures[8];
    u8 gap[436];
    int total;
    float fraction[2];
    u8 pad2[12];
    Control *control;
} Match;

extern int D_002498F0[2], D_001A5E58[];
extern int *D_002412A0;
extern Moby *D_002485DC;
extern Match D_0034F2E0;
extern signed char *D_002417C0;
extern void guberEventReadBytes_Metropolis(Event *, int *, int);
extern u8 *vaGetMissionDef_Metropolis(int);
extern void playerQueueStateEventNotification_Metropolis(u8 *, int);
extern void vaSoundPlayByOClassFunc_Metropolis(int, int, Moby *, int);
extern void teamControlActivatePathNode_Metropolis(int, int);
extern void effectPathPulseChildrenForTeam_Metropolis(Moby *, int);
extern void teamControlNotifyLinkedMobies_Metropolis(Moby *, int, int);
extern void teamControlRefreshLinkedMobyColors_Metropolis(Moby *, int);
extern void mobyTerrainInstanceUpdateBinding_Metropolis(Moby *, int *, int);

void teamControlHandleTeamEvent_Metropolis(Moby *obj, Event *event)
{
    State *p = obj->p;
    Network *net = &p->net;
    int team, who;
    int sound, previous, i;

    if (event->flags & 15)
        return;

    sound = 1;
    previous = -1;
    if (p->index >= 0)
        previous = D_0034F2E0.control->teams[p->index];

    net->active = 0;
    net->tick = event->time;
    guberEventReadBytes_Metropolis(event, &team, 4);
    guberEventReadBytes_Metropolis(event, &who, 4);
    if ((unsigned)team < 2)
        ++D_002498F0[team];

    for (i = 0; i < *D_002412A0; ++i) {
        u8 *player = vaGetMissionDef_Metropolis(i);

        if (*(int *)(player + 9544) == team) {
            playerQueueStateEventNotification_Metropolis(player, 10);
            sound = 2;
        } else if (*(int *)(player + 9544) == previous) {
            playerQueueStateEventNotification_Metropolis(player, 28);
        }
    }

    vaSoundPlayByOClassFunc_Metropolis(sound, 272, obj, 7215);
    if ((unsigned)who < 8)
        ++D_0034F2E0.captures[who];

    if (p->index >= 0) {
        int ours = 0, theirs = 0;

        D_0034F2E0.control->teams[p->index] = team;
        {
            register int remaining __asm__("$8");
            int *ids = D_0034F2E0.control->teams;

            for (remaining = 7; remaining >= 0; --remaining) {
                int owner = *ids;

                if (owner == team)
                    ++ours;
                else if (owner == (team + 1) % 2)
                    ++theirs;
                ++ids;
            }
        }

        /* Each side uses the total number of control points as the denominator. */
        if (D_002417C0[406]) {
            D_0034F2E0.fraction[team] = (float)ours / D_0034F2E0.total;
            D_0034F2E0.fraction[(team + 1) % 2] = (float)theirs / D_0034F2E0.total;
        }
    }

    if (p->meter >= 0) {
        float *x = (float *)D_002485DC[p->meter].p;

        if (!team)
            *x = 0.f;
        else
            *x = 1.f;
    }

    teamControlActivatePathNode_Metropolis(p->path, team);
    if (p->pulse >= 0 && ((event->flags >> 10) & 7) == D_001A5E58[0])
        effectPathPulseChildrenForTeam_Metropolis(&D_002485DC[p->pulse], team);
    teamControlNotifyLinkedMobies_Metropolis(obj, team, 0);
    teamControlRefreshLinkedMobyColors_Metropolis(obj, 1);
    mobyTerrainInstanceUpdateBinding_Metropolis(obj, &p->terrain, -1);
}
