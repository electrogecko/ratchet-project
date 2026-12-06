/* shelf-compile-profile: shared */

struct SessionHostTable_Metropolis {
    char pad0[296];
    int f128;
};

struct GuberEvent_Metropolis {
    unsigned int f00;
    int f04;
    char pad[76 - 8];
    int f4c;
};

extern struct SessionHostTable_Metropolis g_sessionHostTable_Metropolis;

void guberEventSetTiming_Metropolis(struct GuberEvent_Metropolis *e, int delay, int dur) {
    int t = g_sessionHostTable_Metropolis.f128;
    e->f04 = t;
    if (dur > 0) {
        e->f00 = (e->f00 & 0x1fff) | ((g_sessionHostTable_Metropolis.f128 + delay + dur - t) << 13);
    } else {
        e->f00 &= 0x1fff;
    }
    e->f4c = g_sessionHostTable_Metropolis.f128 + delay;
}
