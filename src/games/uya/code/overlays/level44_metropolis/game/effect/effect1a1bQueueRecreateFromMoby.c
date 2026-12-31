// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned char u8;
typedef struct { float x, y, z; } Point;

extern void effect1a1bUpdate_Metropolis(void);
extern void effect1a1bDeferredTargetSearch_Metropolis(void);
extern u8 *effect1a1bCreateFromEvent_Metropolis(int, int, int *);
extern void effectActorRegisterOClassCallbacks_Metropolis(int, void *, void *, void *);
extern int g_family2CurrentTick_Metropolis[];
extern u8 *D_002485DC;
extern void memFill32_Metropolis(void *, int, int);
extern u8 *family2ObjectAllocOutgoingPacket_Metropolis(void);
extern int func_197588(int);
extern int family2ObjectBuildPacketHeader_Metropolis(int, int, int, int, u8 *);

int effect1a1bQueueRecreateFromMoby_Metropolis(u8 *obj, const Point *pos)
{
    register u8 *p __asm__("$18") = *(u8 **)(obj + 104);
    int saved, uid;
    u8 *packet, *cursor;

    obj[32] = 0;
    *(int *)(p + 676) = 0;
    saved = *(int *)(p + 684);
    memFill32_Metropolis(p + 496, 0, 268);
    packet = family2ObjectAllocOutgoingPacket_Metropolis();
    if (!packet)
        return -1;

    uid = func_197588(2);
    cursor = packet + family2ObjectBuildPacketHeader_Metropolis(0, uid,
        g_family2CurrentTick_Metropolis[0] + 500, 0x1a1b, packet);
    *(int *)cursor = (obj - D_002485DC) >> 8;
    cursor += 4;
    *(Point *)cursor = *pos;
    cursor += sizeof(Point);
    *(int *)packet = cursor - packet;

    *(int *)(p + 672) = 2;
    effectActorRegisterOClassCallbacks_Metropolis(0x1a1b, effect1a1bUpdate_Metropolis,
        effect1a1bDeferredTargetSearch_Metropolis, effect1a1bCreateFromEvent_Metropolis);
    *(int *)(p + 684) = saved;
    return uid;
}
