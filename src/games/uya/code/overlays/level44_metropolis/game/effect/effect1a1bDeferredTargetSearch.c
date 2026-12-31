// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    char pad[496];
    Vector home, pad1[2], goal;
    char gap[116];
    int mode, timer, group;
    char gap2[16];
    int target, cooldown;
} Actor;

typedef struct {
    char pad[32];
    unsigned char state, gap[71];
    Actor *actor;
    char gap2[36];
    int *owner;
} Moby;

extern int D_001A5F78[], D_002412AC;
extern struct { char pad[136]; int groups[0]; } *D_0034F4EC[];
extern float randomAngleRadians_Metropolis(void);
extern float randomFloatRange_Metropolis(float, float);
extern float vaFastCosf_Metropolis(float);
extern float vaFastSinf_Metropolis(float);
extern char *family2ObjectAllocOutgoingPacket_Metropolis(void);
extern int family2ObjectBuildPacketHeader_Metropolis(int, int, int, int, char *);
extern int family2ActorTargetFindNearbyUid_Metropolis(Moby *, int, int, int, float, float, float);
extern int family2ActorTargetResolveUidPosition_Metropolis(int, float *, int, int);
extern int mobyAnimCrossedScaledFrameTime_Metropolis(Moby *, float);
extern float vecDistance3_Metropolis(float *, float *);

void effect1a1bDeferredTargetSearch_Metropolis(Moby *obj)
{
    Actor *p = obj->actor;
    int uid = *obj->owner;
    Vector point;
    float angle, radius;
    char *packet, *cursor;
    int size;

    if (!p->mode)
        p->mode = 1;

    switch (p->mode) {
    case 1:
        if (++p->timer > 200) {
            p->timer = 0;
            angle = randomAngleRadians_Metropolis();
            radius = randomFloatRange_Metropolis(0.f, 3.f);
            point[0] = vaFastCosf_Metropolis(angle) * radius;
            point[1] = vaFastSinf_Metropolis(angle) * radius;
            point[2] = 0.f;

            /* Keep the home vector in the left operand to preserve its w lane. */
            {
                UyaQuadword home, offset;
                __asm__ volatile ("lqc2 %0,%1" : "=j"(home) : "m"(*(UyaQuadword *)p->home));
                __asm__ volatile ("lqc2 %0,%1" : "=j"(offset) : "m"(*(UyaQuadword *)point));
                __asm__ ("vadd.xyz %0,%0,%1" : "+j"(home) : "j"(offset));
                storeVector(p->goal, home);
            }

            packet = family2ObjectAllocOutgoingPacket_Metropolis();
            if (!packet)
                return;
            cursor = packet + family2ObjectBuildPacketHeader_Metropolis(1, uid, D_001A5F78[0] + 500, 0, packet);
            __builtin_memcpy(cursor, p->goal, 16);
            cursor += 16;
            *(int *)packet = cursor - packet;
        }
        p->target = family2ActorTargetFindNearbyUid_Metropolis(
                obj, D_0034F4EC[0]->groups[p->group], 0, 0, 28.f, -1.f, 3.f);
        if (p->target != -1) {
            packet = family2ObjectAllocOutgoingPacket_Metropolis();
            if (!packet)
                return;
            cursor = packet + family2ObjectBuildPacketHeader_Metropolis(1, uid, D_001A5F78[0] + 500, 1, packet);
            *(int *)cursor = p->target;
            cursor += 4;
            *(int *)packet = cursor - packet;
            p->mode = 4;
        }
        break;

    case 4:
        if (!family2ActorTargetResolveUidPosition_Metropolis(p->target, point, -1, 0) &&
            (D_002412AC & 63) == (((int)obj >> 8) & 63)) {
            p->target = family2ActorTargetFindNearbyUid_Metropolis(
                obj, D_0034F4EC[0]->groups[p->group], 0, 0, 28.f, -1.f, 3.f);
            if (p->target != -1) {
                packet = family2ObjectAllocOutgoingPacket_Metropolis();
                if (!packet)
                    return;
                cursor = packet + family2ObjectBuildPacketHeader_Metropolis(1, uid, D_001A5F78[0] + 500, 1, packet);
                *(int *)cursor = p->target;
                cursor += 4;
                *(int *)packet = cursor - packet;
                p->mode = 4;
            } else {
                packet = family2ObjectAllocOutgoingPacket_Metropolis();
                if (!packet)
                    return;
                *(int *)packet = family2ObjectBuildPacketHeader_Metropolis(1, uid, D_001A5F78[0] + 500, 2, packet);
                p->mode = 1;
            }
        } else if (obj->state == 4 && mobyAnimCrossedScaledFrameTime_Metropolis(obj, 14.f)) {
            packet = family2ObjectAllocOutgoingPacket_Metropolis();
            if (!packet)
                return;
            *(int *)packet = family2ObjectBuildPacketHeader_Metropolis(1, uid, D_001A5F78[0] + 500, 2, packet);
            p->mode = 10;
        } else if (vecDistance3_Metropolis(point, p->home) > 35.f) {
            packet = family2ObjectAllocOutgoingPacket_Metropolis();
            if (!packet)
                return;
            size = family2ObjectBuildPacketHeader_Metropolis(1, uid, D_001A5F78[0] + 500, 2, packet);
            p->mode = 10;
            *(int *)packet = size;
        }
        break;

    case 10:
        if (p->cooldown > 200) {
            p->cooldown = 0;
            p->mode = 1;
        } else {
            p->cooldown++;
        }
        break;
    }
}
