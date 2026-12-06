/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef int s32;

extern u8 *guberEventCreateForMoby_Metropolis(u8 *moby, s32 a1, s32 a2, s32 a3);
extern void guberEventWriteBytes_Metropolis(u8 *ev, void *data, s32 size);
extern u8 *guberEventFindQueuedForMoby_Metropolis(u8 *moby, s32 a1, s32 a2);
extern void guberEventRemoveQueued_Metropolis(u8 *ev);

void teamDamageObjectiveQueueDestroyedEvent_Metropolis(u8 *moby, void *data) {
    u8 *ev = guberEventCreateForMoby_Metropolis(moby, 0, 0, 250);

    guberEventWriteBytes_Metropolis(ev, data, 8);
    ev = guberEventFindQueuedForMoby_Metropolis(moby, 1, 0);
    if (ev != 0 && *(u8 *)(ev + 0x55) != 0) {
        guberEventRemoveQueued_Metropolis(ev);
    }
}
