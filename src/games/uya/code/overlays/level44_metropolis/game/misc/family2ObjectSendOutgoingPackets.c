// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DDD5C
struct NetCfg
{
    int f0;
    int f4;
    char pad8[0x168];
    int offline;
    char pad174[0x660];
    unsigned char flags;
};

extern int *D_2495EC;
extern int *D_001DDD5C;
extern struct NetCfg D_1A5E50;
extern int D_00240744;
extern void func_14AD08(int, int, int, int, int, int *);
extern void networkReceiveFamily2ObjectPacket_Metropolis(int, int, int, int *);
extern int *family2ObjectFreeOutgoingPacket_Metropolis(int *);

void family2ObjectSendOutgoingPackets_Metropolis(int maxCount)
{
    int sent = 0;
    int *pkt = D_2495EC;
    while (pkt != 0)
    {
        if (D_1A5E50.offline == 0)
        {
            func_14AD08(D_1A5E50.flags | 0x50, D_1A5E50.f4, -1, D_00240744, pkt[0], pkt);
        }
        networkReceiveFamily2ObjectPacket_Metropolis(0, 0, 0, pkt);
        sent++;
        pkt = family2ObjectFreeOutgoingPacket_Metropolis(pkt);
        if (sent >= maxCount)
        {
            D_001DDD5C = pkt;
            return;
        }
    }
}
