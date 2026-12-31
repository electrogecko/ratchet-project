// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
extern int family2MobyGetLocalStateLatch_Metropolis(void *moby);
extern char *family2ObjectAllocOutgoingPacket_Metropolis(void);
extern int family2ObjectBuildPacketHeader_Metropolis(int type, int uid1, int time, int uid2, char *pkt);
extern void *family2ObjectFreeQueuedPacket_Metropolis(void *q, void *headPtr);
extern void family2ObjectUnregisterActiveActorTarget_Metropolis(int uid);
extern void family2ObjectNoopMaintenance_Metropolis(void);
extern int g_family2CurrentTick_Metropolis[];

void family2ObjectReleaseForMobyAndQueuePacket_Metropolis(char *moby)
{
    char *guber = *(char **)(moby + 0x90);
    int uid = *(int *)guber;
    if (family2MobyGetLocalStateLatch_Metropolis(moby) != 0)
    {
        char *pkt = family2ObjectAllocOutgoingPacket_Metropolis();
        if (pkt == 0)
        {
            return;
        }
        *(int *)pkt = family2ObjectBuildPacketHeader_Metropolis(2, uid, g_family2CurrentTick_Metropolis[0], uid, pkt);
    }
    if (guber != 0)
    {
        void *q = *(void **)(guber + 0x38);
        while (q != 0)
        {
            q = family2ObjectFreeQueuedPacket_Metropolis(q, guber + 0x38);
        }
        *(unsigned char *)(guber + 0x31) = 0;
    }
    family2ObjectUnregisterActiveActorTarget_Metropolis(uid);
    family2ObjectNoopMaintenance_Metropolis();
}
