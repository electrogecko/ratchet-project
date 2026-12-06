/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef int s32;

extern s32 g_family2CurrentTick_Metropolis[4];
extern u8 *family2ObjectAllocOutgoingPacket_Metropolis(void);
extern s32 family2ObjectBuildPacketHeader_Metropolis(s32, s32, s32, s32, u8 *);

void effectActorQueueType4PayloadEvent_Metropolis(s32 a0, s32 a1, u8 *a2) {
    u8 *s3 = *(u8 **)(a2 + 0x68);
    u8 *pkt = family2ObjectAllocOutgoingPacket_Metropolis();
    if (pkt != 0) {
        u8 *p = pkt + family2ObjectBuildPacketHeader_Metropolis(4, a0, g_family2CurrentTick_Metropolis[0] + 0x1F4, a1, pkt);
        *(s32 *)p = *(s32 *)(s3 + 0x26C);
        p += 4;
        *(s32 *)pkt = p - pkt;
    }
}
