/* shelf-compile-profile: opt_stack */
void *guberEventCreateForMoby_Metropolis(void *moby, int eventId, int arg2, int arg3);
void guberEventWriteBytes_Metropolis(void *ev, void *buf, int size);

void gatlingTurretQueueTargetEvent_Metropolis(void *moby, void *target)
{
    void *ev = guberEventCreateForMoby_Metropolis(moby, 0, 0, 250);
    void *buf = target;

    guberEventWriteBytes_Metropolis(ev, &buf, 4);
}
