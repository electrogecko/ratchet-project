/* shelf-compile-profile: g8_opt_stack */
typedef unsigned char u8;
struct Session {
    u8 pad0[8];
    int localHost;
};
extern struct Session D_001A5E50;
extern int guberIsHostInSessionList_Metropolis(int);
int family2HostShouldMigrateToLocal_Metropolis(int host) {
    int cur;
    if (guberIsHostInSessionList_Metropolis(host)) return 0;
    cur = host + 1;
    while (cur != host) {
        if (cur >= 8) cur = 0;
        if (cur == D_001A5E50.localHost) return 1;
        if (guberIsHostInSessionList_Metropolis(cur)) break;
        cur++;
    }
    guberIsHostInSessionList_Metropolis(cur);
    return 0;
}
