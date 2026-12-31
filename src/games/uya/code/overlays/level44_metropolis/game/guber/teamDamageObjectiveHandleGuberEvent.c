typedef unsigned char u8;

typedef struct {
    u8 pad[88];
    float totals[8];
} Stats;

extern Stats D_34F2E0;
extern struct {
    u8 pad[296];
    int time;
} D_1A5E50;
extern int *D_002412A0;
extern void guberEventReadBytes_Metropolis(u8 *, void *, int);
extern void mobySetStateAndRememberPrevious_Metropolis(u8 *, int, int);
extern u8 *vaGetMissionDef_Metropolis(int);
extern void uiShowPopupMessage_Metropolis(int, int, int);

void teamDamageObjectiveHandleGuberEvent_Metropolis(u8 *obj, u8 *event)
{
    u8 credit[8];
    float damage;
    u8 *state = *(u8 **)(obj + 104);
    Stats *stats;
    float *totals;
    int i;
    int j;

    switch (*(int *)event & 15) {
    case 0:
        guberEventReadBytes_Metropolis(event, credit, 8);
        stats = &D_34F2E0;
        totals = stats->totals;
        for (i = 0; i < 8; i++)
            *totals++ += credit[i];

        if (obj[32] != 2)
            mobySetStateAndRememberPrevious_Metropolis(obj, 2, -1);
        *(float *)(state + 48) = 0.0f;
        *(int *)(state + 128) = 1;
        break;

    case 1:
        guberEventReadBytes_Metropolis(event, &damage, 4);
        guberEventReadBytes_Metropolis(event, credit, 8);
        stats = &D_34F2E0;
        totals = stats->totals;
        for (i = 0; i < 8; i++)
            *totals++ += credit[i];

        if (!*(int *)(state + 128) && *(int *)(state + 132) < *(int *)(event + 4)) {
            float health = *(float *)(state + 48) - damage;
            health = health > 0.0f ? health : 0.0f;
            *(float *)(state + 48) = health;
        }

        /* The popup timer runs independently of the health update. */
        if (D_1A5E50.time - *(int *)(state + 144) > 10000) {
            *(int *)(state + 144) = D_1A5E50.time;
            for (j = 0; j < *D_002412A0; j++) {
                u8 *player = vaGetMissionDef_Metropolis(j);
                if (player && *(int *)(player + 9544) == *(int *)(state + 136))
                    uiShowPopupMessage_Metropolis(5945, -1, player[9417]);
            }
        }
        break;
    }
}
