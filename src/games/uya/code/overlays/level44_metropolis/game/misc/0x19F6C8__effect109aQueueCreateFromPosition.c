// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
typedef int qword __attribute__((mode(TI)));

struct PktPayload
{
    float pos[4];
    int a1;
    int a3;
    int a2;
};

extern char *D_002485DC;
extern int g_family2CurrentTick_Metropolis[];
extern int func_003E1200(char *);
extern int *family2ObjectAllocOutgoingPacket_Metropolis(void);
extern int func_197588(int);
extern int family2ObjectBuildPacketHeader_Metropolis(int, int, int, int, int *);

int effect109aQueueCreateFromPosition_Metropolis(qword *posIn, int a1, int a2, int a3)
{
    union { qword q; float f[4]; } pos;
    int existing;
    int *pkt;
    int uid;
    int hdrLen;
    struct PktPayload *pl;
    pos.q = *posIn;
    existing = func_003E1200(D_002485DC + (a2 << 8));
    if (existing != -1)
    {
        return existing;
    }
    pkt = family2ObjectAllocOutgoingPacket_Metropolis();
    if (pkt == 0)
    {
        return -2;
    }
    uid = func_197588(2);
    hdrLen = family2ObjectBuildPacketHeader_Metropolis(0, uid, g_family2CurrentTick_Metropolis[0] + 500, 0x109A, pkt);
    pl = (struct PktPayload *)((char *)pkt + hdrLen);
    pl->pos[0] = pos.f[0];
    pl->pos[1] = pos.f[1];
    pl->pos[2] = pos.f[2];
    pl->pos[3] = pos.f[3];
    pl->a1 = a1;
    pl->a3 = a3;
    pl->a2 = a2;
    *pkt = hdrLen + 0x1C;
    return uid;
}
