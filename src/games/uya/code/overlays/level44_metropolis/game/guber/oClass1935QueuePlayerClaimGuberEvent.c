/* shelf-compile-profile: opt_stack */

extern int g_family2CurrentTick_Metropolis;
extern void *guberEventCreateForMoby_Metropolis(void *moby, int eventType, int delay, int arg3);
extern void guberEventWriteBytes_Metropolis(void *ev, void *data, int size);

void oClass1935QueuePlayerClaimGuberEvent_Metropolis(void *a0, int a1) {
    int local0;
    int local1;
    void *ev;

    if (a1 == -1) {
        ev = guberEventCreateForMoby_Metropolis(a0, 1, 0, 250);
    } else {
        ev = guberEventCreateForMoby_Metropolis(a0, 1, 0, -1);
    }
    local0 = a1;
    guberEventWriteBytes_Metropolis(ev, &local0, 4);
    local1 = g_family2CurrentTick_Metropolis;
    guberEventWriteBytes_Metropolis(ev, &local1, 4);
}
