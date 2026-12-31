typedef unsigned char u8;

typedef struct {
    int pad;
    float angle, phase;
    int gap[3], unused, index, gap2, state, gap3[6], check;
    int first[4][2], gap4, target, gap5[2], field, tick, gap6[5];
    int second[6], gap7, tracked, group, owner, elapsed, idle, timer, warn;
    int gap8[21], age, gap9[12], third[4][2], fourth[6], spare, other, last;
} State;

typedef struct {
    char pad[32];
    u8 state, gap[15], alpha, gap2;
    unsigned short distance, flags;
    char pad3[50];
    State *ctrl;
    char pad4[148];
} Moby;

typedef struct { float health; short max; } Health;

typedef struct {
    char pad[64];
    int objects[8], gap[10], ids[8], gap2[24];
    float max[8], previous[8], current[8];
} Status;

typedef struct { char pad[524]; Status *status; } Game;

typedef struct { char pad[384]; int hide; char gap[12]; signed char enabled, gap2[3], groups; } Settings;

typedef struct { char pad[9417]; u8 player; char gap[126]; int id; } Mission;

extern Settings *D_002417C0;
extern Game D_0034F2E0;
extern Moby *D_002485DC;
extern short *D_0028EAA0[];
extern int D_00248618;
extern int *D_002412A0;
extern void oClass0cbeDrawPrepCallback_Metropolis(Moby *);
extern void queueDeferredCallback_Metropolis(void (*)(Moby *), Moby *);
extern void vaMobyDeleteFunc_Metropolis(Moby *);
extern void guberMobyEnsureStatic_Metropolis(Moby *, int, int);
extern float randomAngleRadians_Metropolis(void);
extern Health *mobyGetPVarStateObject_Metropolis(Moby *);
extern int vaFastDecTimeInt_Metropolis(int *);
extern Mission *vaGetMissionDef_Metropolis(int);
extern void uiShowPopupMessage_Metropolis(int, int, int);
extern int mobyCountActiveInStateOrPVarGate_Metropolis(int, int, int);

static inline void addHealth(State *s, Moby *m, int initial)
{
    Health *health = mobyGetPVarStateObject_Metropolis(m);

    if (health) {
        if (initial)
            D_0034F2E0.status->max[s->index] += health->max;
        else
            D_0034F2E0.status->current[s->index] += health->health;
    }
}

static inline void totalHealth(State *s, int initial)
{
    if (D_002417C0->groups) {
        short *p = D_0028EAA0[s->group];
        int group;

        while ((u8)(group = s->group) != 255 && group <= D_00248618 && p &&
               (p[-1] >= 0 || p == D_0028EAA0[group])) {
            Moby *child = &D_002485DC[*p & 0x7fff];

            if (!child)
                break;
            addHealth(s, child, initial);
            p++;
        }
    }
    {
        int index = s->owner;

        if (index >= 0) {
            Moby *pool = D_002485DC;

            addHealth(s, (Moby *)((char *)pool + ((unsigned)index << 8)), initial);
        }
    }
}

void oClass0cbeUpdate_Metropolis(Moby *m)
{
    State *s = m->ctrl;
    int i, j, index;

    if (m->state)
        queueDeferredCallback_Metropolis(oClass0cbeDrawPrepCallback_Metropolis, m);

    if (!m->state) {
        if (!D_002417C0->enabled) {
            vaMobyDeleteFunc_Metropolis(m);
            return;
        }
        guberMobyEnsureStatic_Metropolis(m, -1, 1);
        {
            register int state __asm__("$3") = 1;

            m->state = state;
        }
        m->alpha = 255;
        m->distance = 511;
        s->unused = 0;
        s->angle = randomAngleRadians_Metropolis();
        s->phase = randomAngleRadians_Metropolis();
        s->timer = 600;
        s->warn = 1;
        s->elapsed = 0;

        index = 0;
        for (i = 0; i < 8; i++) {
            if (&D_002485DC[D_0034F2E0.status->objects[i]] == m) {
                index = i;
                break;
            }
        }

        D_0034F2E0.status->max[index] = 100.f;
        D_0034F2E0.status->current[index] = 100.f;
        D_0034F2E0.status->previous[index] = 100.f;

        for (i = 0; i < 4; i++)
            for (j = 0; j < 2; j++) {
                s->first[i][j] = 0;
                s->third[i][j] = 0;
            }
        for (i = 0; i < 6; i++) {
            s->second[i] = 0;
            s->fourth[i] = 0;
        }

        s->index = index;
        s->target = -1;
        s->state = 0;
        s->spare = 0;
        s->age = 0;
        s->other = 0;
        s->field = 0;
        s->last = 0;
        __asm__("" : : : "memory");
        s->tick = 0;
    } else if (m->state == 1) {
        D_0034F2E0.status->max[s->index] = 0.f;
        totalHealth(s, 1);
        D_0034F2E0.status->current[s->index] = D_0034F2E0.status->max[s->index];
        D_0034F2E0.status->previous[s->index] = D_0034F2E0.status->max[s->index];
        m->state = 2;
    } else if (m->state == 2) {
        D_0034F2E0.status->current[s->index] = 0.f;
        totalHealth(s, 0);
        vaFastDecTimeInt_Metropolis(&s->timer);

        if (!D_002417C0->hide &&
            D_0034F2E0.status->current[s->index] != D_0034F2E0.status->previous[s->index]) {
            int low = 0;

            /* Warn once below one fifth of the initial health. */
            if (s->warn == 1 &&
                D_0034F2E0.status->current[s->index] < D_0034F2E0.status->max[s->index] * .2f) {
                s->warn = 0;
                low = 1;
            }

            if ((s->warn && !s->timer) || low) {
                int slot;
                int id = D_0034F2E0.status->ids[s->index];

                s->timer = 2700;
                for (slot = 0; slot < *D_002412A0; slot++) {
                    Mission *mission = vaGetMissionDef_Metropolis(slot);

                    if (mission && mission->id == id) {
                        if (low)
                            uiShowPopupMessage_Metropolis(4448, -1, mission->player);
                        else
                            uiShowPopupMessage_Metropolis(4447, -1, mission->player);
                    }
                }
            }
        }

        if (s->check) {
            if (!mobyCountActiveInStateOrPVarGate_Metropolis(s->tracked, 7, 0))
                s->idle++;
            else
                s->idle = 0;
        }
    }
}
