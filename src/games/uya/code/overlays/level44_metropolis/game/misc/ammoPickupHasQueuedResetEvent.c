extern int guberEventFindQueuedForMoby_Metropolis(void *a0, int a1, int a2);
extern void guberEventCreateForMoby_Metropolis(void *a0, int a1, int a2, int a3);

int ammoPickupHasQueuedResetEvent_Metropolis(void *a0) { return guberEventFindQueuedForMoby_Metropolis(a0, 1, 0) != 0; }
