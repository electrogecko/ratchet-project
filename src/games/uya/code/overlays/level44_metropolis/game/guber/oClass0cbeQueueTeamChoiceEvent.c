/* shelf-compile-profile: opt_stack */

/* Guber Network Events: oClass 0x0CBE (Team Selection / Base Choice):
 * Handles creating and dispatching network synchronization events for player team selection.
 *
 * oClass0cbeQueueTeamChoiceEvent_Metropolis:
 *   Creates a Guber event of type 1 (priority 0x9C4) for moby class 0x0CBE.
 *   Determines the team choice value (either based on teamValue from table g_34f4ec
 *   or randomized via randomIntMod(2) if neutral/unassigned), writing the 4-byte payload.
 */

typedef struct Moby_TeamChoice {
    char pad[0x68];
    void *pVar; /* 0x68 */
} Moby_TeamChoice;

extern unsigned char *g_34f4ec;

void *guberEventCreateForMoby_Metropolis(Moby_TeamChoice *moby, int eventType, int arg, int priority);
int randomIntMod_Metropolis(int modulus);
void guberEventWriteBytes_Metropolis(void *event, const void *source, int byteCount);
void oClass0cbeQueueTeamChoiceEvent_Metropolis(Moby_TeamChoice *moby);

static inline void write_choice(void *event, int val) {
    guberEventWriteBytes_Metropolis(event, &val, 4);
}

void oClass0cbeQueueTeamChoiceEvent_Metropolis(Moby_TeamChoice *moby) {
    void *event = guberEventCreateForMoby_Metropolis(moby, 1, 0, 0x9C4);
    void *pVar = moby->pVar;
    unsigned char *table = g_34f4ec;
    int controlSlot = *(int *)((char *)pVar + 0x1C);
    int teamValue = *(int *)(table + controlSlot * 4 + 0x88);
    int choice;

    if (teamValue >= 0 && teamValue < 2) {
        choice = teamValue;
    } else {
        choice = randomIntMod_Metropolis(2);
    }

    write_choice(event, choice);
}
