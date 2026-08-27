extern int guberEventFindQueued_Metropolis(void *a0, int a1, int a2);

int guberEventQueuedExists_Metropolis(void *a0, int a1) { return guberEventFindQueued_Metropolis(a0, a1, 0) != 0; }
