/* shelf-compile-profile: opt_stack */

struct SessionHostTable_Metropolis {
    char pad0[8];
    int f08;
    char pad1[296 - 12];
    int f128;
};

extern struct SessionHostTable_Metropolis g_sessionHostTable_Metropolis;
extern int *family2ObjectAllocOutgoingPacket_Metropolis(void *moby);
extern int family2ObjectBuildPacketHeader_Metropolis(int, void *, int, int, void *);

void family2ObjectQueueOwnerMigrationPacket_Metropolis(void *moby) {
    int *pkt = family2ObjectAllocOutgoingPacket_Metropolis(moby);
    if (pkt) {
        pkt[0] = family2ObjectBuildPacketHeader_Metropolis(
            6, moby, g_sessionHostTable_Metropolis.f128, g_sessionHostTable_Metropolis.f08, pkt);
    }
}
