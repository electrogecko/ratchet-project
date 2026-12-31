// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

extern char *guberEventFindQueuedForMoby_Metropolis(void *, int, int);
extern char *guberEventCreateForMoby_Metropolis(void *, int, int, int);
extern void guberEventWriteBytes_Metropolis(void *, const void *, int);
extern void guberEventSetTiming_Metropolis(void *, int, int);

void teamDamageObjectiveQueueDamageEvent_Metropolis(float damage, char *moby, const void *source)
{
    char *data = *(char **)(moby + 0x68);
    char *event = guberEventFindQueuedForMoby_Metropolis(moby, 1, 1);
    if (event) {
        float amount;
        event[84] = 0;
        amount = damage;
        guberEventWriteBytes_Metropolis(event, &amount, 4);
        guberEventWriteBytes_Metropolis(event, source, 8);
    } else {
        float amount;
        event = guberEventCreateForMoby_Metropolis(moby, 1, 0, 250);
        amount = damage;
        guberEventWriteBytes_Metropolis(event, &amount, 4);
        guberEventWriteBytes_Metropolis(event, source, 8);
    }
    if (damage >= *(short *)(data + 52) * 0.1f) {
        guberEventSetTiming_Metropolis(event, 0, 250);
    } else {
        guberEventSetTiming_Metropolis(event, 250, 250);
    }
}
