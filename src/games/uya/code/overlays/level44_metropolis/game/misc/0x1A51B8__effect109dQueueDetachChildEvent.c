// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
struct MissionDef
{
    int id;
    char pad4[0x1A0D];
    unsigned char f1A11;
};
struct Pvar
{
    char pad0[0x264];
    int magic;
    char pad268[0x9C];
    int targetId;
};
struct Moby
{
    char pad0[0x68];
    struct Pvar *pvar;
};

extern int *D_002412A0;
extern int g_family2CurrentTick_Metropolis[4];
extern struct MissionDef *vaGetMissionDef_Metropolis(int);
extern int *family2ObjectAllocOutgoingPacket_Metropolis(void);
extern int family2ObjectBuildPacketHeader_Metropolis(int, int, int, int, int *);

void effect109dQueueDetachChildEvent_Metropolis(struct Moby *moby, int a1)
{
    struct Pvar *pv = moby->pvar;
    struct MissionDef *md = 0;
    int i;
    if (pv->magic != 0x539)
    {
        return;
    }
    if (pv->targetId <= 0)
    {
        return;
    }
    for (i = 0; i < *D_002412A0; i++)
    {
        md = vaGetMissionDef_Metropolis(i);
        if (md->id == pv->targetId)
        {
            break;
        }
    }
    if (i == *D_002412A0)
    {
        return;
    }
    if (md->f1A11 != 2)
    {
        return;
    }
    {
        int *pkt = family2ObjectAllocOutgoingPacket_Metropolis();
        if (pkt != 0)
        {
            *pkt = family2ObjectBuildPacketHeader_Metropolis(1, a1, g_family2CurrentTick_Metropolis[0], 6, pkt);
        }
    }
}
