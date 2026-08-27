extern int guberEventFindQueuedForMoby_Metropolis(void *a0, int a1, int a2);

int attachedMobyHasQueuedPlayerIndexedEffectGuberEvent_Metropolis(void *a0, int a1) { return guberEventFindQueuedForMoby_Metropolis(a0, a1, 0) != 0; }
