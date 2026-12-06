/* shelf-compile-profile: opt_stack */

struct SessionHostTable_Metropolis {
    char pad0[8];
    int f08;
    char pad1[300 - 12];
    int f12c;
};

extern struct SessionHostTable_Metropolis g_sessionHostTable_Metropolis;
extern int guberIsHostInSessionList_Metropolis(int);
extern int family2HostShouldMigrateToLocal_Metropolis(int);

int family2HostIsLocalOrMigratable_Metropolis(int id) {
    int host = id % g_sessionHostTable_Metropolis.f12c;
    if (host == g_sessionHostTable_Metropolis.f08) {
        return 1;
    }
    if (guberIsHostInSessionList_Metropolis(host)) {
        return 0;
    }
    return family2HostShouldMigrateToLocal_Metropolis(host);
}
