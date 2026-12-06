/* shelf-compile-profile: opt_stack */

extern char *guberEventCreateForMoby_Metropolis(void *moby, int eventType, int a2, int a3);
extern void guberEventWriteBytes_Metropolis(void *ev, int *data, int size);

void networkIntegrityQueueChallengeResultEvent_Metropolis(void *a0, unsigned char a1, int a2) {
    int local;
    char *ev = guberEventCreateForMoby_Metropolis(a0, 1, 0, 0);
    *(int *)(ev + 80) = a1;
    local = a2;
    guberEventWriteBytes_Metropolis(ev, &local, 4);
}
