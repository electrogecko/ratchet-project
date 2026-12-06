/* shelf-compile-profile: opt_stack */

extern void *guberEventCreateForMoby_Metropolis(void *moby, int eventType, int a2, int a3);
extern void guberEventWriteBytes_Metropolis(void *ev, int *data, int size);

void teamControlQueueTeamEvent_Metropolis(void *a0, int a1, int a2) {
    void *ev = guberEventCreateForMoby_Metropolis(a0, 0, 0, 250);
    int l0 = a1;
    guberEventWriteBytes_Metropolis(ev, &l0, 4);
    {
        int l1 = a2;
        guberEventWriteBytes_Metropolis(ev, &l1, 4);
    }
}
