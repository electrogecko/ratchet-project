extern int guberEventFindQueuedForMoby_Metropolis(void *a0, int a1, int a2);
extern void guberEventCreateForMoby_Metropolis(void *a0, int a1, int a2, int a3);
extern void loadingGifEmitTextureTilePair_Metropolis(void *a0, int a1, int a2, int a3, int a4);

int ammoPickupHasQueuedPickupEvent_Metropolis(void *a0) { return guberEventFindQueuedForMoby_Metropolis(a0, 0, 0) != 0; }
