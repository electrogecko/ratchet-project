// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
extern char *family2ObjectAllocOutgoingPacket_Metropolis(void);
extern int family2ObjectBuildPacketHeader_Metropolis(int type, int a0, int time, int count, char *pkt);
extern int g_family2CurrentTick_Metropolis[];

int family2ObjectQueueDeferredPayloadPacket_Metropolis(int a0, int count, int *src)
{
    char *pkt;
    int *dst;
    int i;
    if (count < 0)
    {
        return -1;
    }
    pkt = family2ObjectAllocOutgoingPacket_Metropolis();
    if (pkt == 0)
    {
        return -1;
    }
    dst = (int *)(pkt + family2ObjectBuildPacketHeader_Metropolis(3, a0, g_family2CurrentTick_Metropolis[0], count, pkt));
    for (i = 0; i < count; i++)
    {
        *dst++ = src[i];
    }
    *(int *)pkt = (int)((char *)dst - pkt);
    return a0;
}
