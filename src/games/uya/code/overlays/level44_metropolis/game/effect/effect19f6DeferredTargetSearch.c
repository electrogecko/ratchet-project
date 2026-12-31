// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef unsigned char u8;
extern int *g_34f4ec[];
extern int g_family2CurrentTick_Metropolis[];
extern int family2ActorTargetFindNearbyUid_Metropolis(u8 *, int, int, int, float, float, float);
extern u8 *vaGuberGetObjectByUID_Metropolis(int);
extern void mobyGetJointWorldPosition_Metropolis(u8 *, int, UyaQuadword *);
extern int effect109aQueueCreateFromPosition_Metropolis(UyaQuadword *, int, int, int);
extern int *family2ObjectAllocOutgoingPacket_Metropolis(void);
extern int family2ObjectBuildPacketHeader_Metropolis(int, int, int, int, int *);
extern u8 *family2ObjectFindByUid_Metropolis(int);

void effect19f6DeferredTargetSearch_Metropolis(u8 *obj)
{
    int *data = *(int **)(obj + 104);
    int uid = **(int **)(obj + 144);
    int target;
    u8 *current;
    u8 *candidate;
    UyaQuadword position;
    int *packet;

    switch (data[109]) {
    case 0:
        data[109] = 1;
        break;
    case 1:
        current = *(u8 **)(data + 106);
        target = -1;
        if (!current || !current[49] || *(short *)(*(u8 **)(current + 28) + 170) != 0x109a) {
            /* The search has a separate no-target result during the delay. */
            target = -1;
            if (++data[117] > 10) {
                target = family2ActorTargetFindNearbyUid_Metropolis(obj,
                    *(int *)((u8 *)g_34f4ec[0] + (data[104] << 2) + 136),
                    0, 0, *(float *)(data + 114), -1.0f, 10.0f);
                if (target == -1)
                    return;

                candidate = vaGuberGetObjectByUID_Metropolis(target);
                if (candidate && !(candidate[3] & 15) && *(u8 **)(candidate + 9512) &&
                    *(short *)(*(u8 **)(*(u8 **)(candidate + 9512) + 720) + 170) == 0x107e)
                    target = -1;
                if (target == -1)
                    return;
                data[117] = 0;
            }
        }

        if (target != -1) {
            mobyGetJointWorldPosition_Metropolis(obj, 0, &position);
            target = effect109aQueueCreateFromPosition_Metropolis(&position, data[104], data[116], -1);
            data[110] = 0;
            data[109] = 2;
            data[107] = target;
            packet = family2ObjectAllocOutgoingPacket_Metropolis();
            if (packet)
                packet[0] = family2ObjectBuildPacketHeader_Metropolis(1, uid,
                    g_family2CurrentTick_Metropolis[0] + 500, 0, packet);
        }
        break;
    case 2:
        if (++data[110] > data[115]) {
            data[109] = 1;
            *(u8 **)(data + 106) = family2ObjectFindByUid_Metropolis(data[107]);
        }
        break;
    }
}
