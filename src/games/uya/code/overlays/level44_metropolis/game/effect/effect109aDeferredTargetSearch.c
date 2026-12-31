// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef unsigned char u8;
extern int D_002412AC;
extern int g_family2CurrentTick_Metropolis[];
extern int family2ActorTargetResolveUidPosition_Metropolis(int, UyaQuadword *, int, int);
extern float vecDistance3_Metropolis(u8 *, UyaQuadword *);
extern int family2ActorTargetFindNearbyUid_Metropolis(u8 *, int, int, int, float, float, float);
extern u8 *vaGuberGetObjectByUID_Metropolis(int);
extern int *family2ObjectAllocOutgoingPacket_Metropolis(void);
extern int family2ObjectBuildPacketHeader_Metropolis(int, int, int, int, int *);

void effect109aDeferredTargetSearch_Metropolis(u8 *obj)
{
    int *data;
    int uid;
    int target;
    int keep;
    u8 *candidate;
    UyaQuadword position;
    int *packet;

    if (!obj)
        return;
    uid = **(int **)(obj + 144);
    data = *(int **)(obj + 104);
    if ((D_002412AC & 8) != (((int)obj >> 8) & 8))
        return;

    target = -1;
    keep = 0;
    if (data[172] != -1) {
        if (family2ActorTargetResolveUidPosition_Metropolis(data[172], &position, -1, 0)) {
            if (vecDistance3_Metropolis(obj + 16, &position) < *(float *)(data + 145) * 3.5f) {
                target = data[172];
                keep = 1;
            }
            if (obj[32] == 1 && *(unsigned short *)(obj + 150) > 300)
                keep = 0;
        }
        if (keep)
            goto check;
    }
    target = family2ActorTargetFindNearbyUid_Metropolis(obj, data[171], 0, 0,
        *(float *)(data + 145) * 3.0f, -1.0f, 3.0f);

check:
    if (target == -1)
        return;

    candidate = vaGuberGetObjectByUID_Metropolis(target);
    if (candidate && !(candidate[3] & 15) && *(u8 **)(candidate + 9512) &&
        *(short *)(*(u8 **)(*(u8 **)(candidate + 9512) + 720) + 170) == 0x107e)
        target = -1;
    if (target == -1 || data[172] == target)
        return;

    packet = family2ObjectAllocOutgoingPacket_Metropolis();
    if (packet) {
        int header = family2ObjectBuildPacketHeader_Metropolis(1, uid, g_family2CurrentTick_Metropolis[0] + 500, target, packet);
        data[172] = target;
        packet[0] = header;
    }
}
