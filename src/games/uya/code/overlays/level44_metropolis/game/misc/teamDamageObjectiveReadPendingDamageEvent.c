/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef int s32;
typedef float f32;

extern u8 *guberEventFindQueuedForMoby_Metropolis(void *moby, s32 a1, s32 a2);
extern void guberEventReadBytes_Metropolis(u8 *ev, void *dst, s32 size);

f32 teamDamageObjectiveReadPendingDamageEvent_Metropolis(void *moby, void *out) {
    f32 dmg = 0.0f;
    u8 *ev = guberEventFindQueuedForMoby_Metropolis(moby, 1, 1);

    if (ev != 0) {
        *(u8 *)(ev + 0x54) = 0;
        guberEventReadBytes_Metropolis(ev, &dmg, 4);
        guberEventReadBytes_Metropolis(ev, out, 8);
    }
    return dmg;
}
