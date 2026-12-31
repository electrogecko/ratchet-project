// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001DBFEC D_001DBFF0 D_001DBFE8

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct { int x, y, z; } Point;
typedef struct { int count; Vector points[1]; } PathData;

typedef struct {
    char pad[656];
    int group, gap[2], child, flags, mode, timer;
    char gap1[12];
    float range;
    int misc[2], index;
    char gap2[24];
    Vector point;
    char gap3[32];
    void *source[6];
    void *link[6];
    int step;
    char gap4[264];
    int delay, flags2, path, flags3, slot;
} Actor;

typedef struct {
    char pad[16];
    Vector pos;
    char gap[72];
    Actor *actor;
    char gap1[36];
    int *owner;
    char gap2[100];
    float yaw;
} Moby;

extern PathData *D_0028FE00[];
extern int D_002412AC, D_001A5F78[];
extern struct { char pad[136]; int groups[0]; } *D_0034F4EC[];
extern float D_001DBFEC, D_001DBFF0, D_001DBFE8;
extern int effect1a91FindInvalidLinked1a1bSlot_Metropolis(Moby *);
extern float vecDistance3_Metropolis(float *, float *);
extern int randomIntMod_Metropolis(int);
extern char *family2ObjectAllocOutgoingPacket_Metropolis(void);
extern int family2ObjectBuildPacketHeader_Metropolis(int, int, int, int, char *);
extern int family2ActorTargetFindNearbyUid_Metropolis(Moby *, int, int, int, float, float, float);
extern int family2ActorTargetResolveUidPosition_Metropolis(int, float *, int, int);
extern float randomFloatRange_Metropolis(float, float);
extern float angleAddWrapPi_Metropolis(float, float);
extern float vaFastCosf_Metropolis(float);
extern float vaFastSinf_Metropolis(float);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern float collSampleRaisedPointLineHit_Metropolis(float *, int, int, float);
extern int effect1a1bQueueRecreateFromMoby_Metropolis(void *, float *);
extern void *family2ObjectFindByUid_Metropolis(int);

void effect1a91DeferredSpawnOrRelinkChild_Metropolis(Moby *obj)
{
    Actor *p = obj->actor;
    int uid = *obj->owner;
    Vector target;
    PathData *path;
    int id;
    float radius, angle;
    char *packet, *cursor;

    switch (p->mode) {
    case 0:
        p->mode = 1;
        break;

    case 1:
        id = -1;
        p->slot = effect1a91FindInvalidLinked1a1bSlot_Metropolis(obj);
        if (p->path != -1) {
            path = D_0028FE00[p->path];
            if ((D_002412AC & 63) == (((int)obj >> 8) & 63)
                    && vecDistance3_Metropolis(obj->pos, path->points[p->index]) < 1.f
                    && !randomIntMod_Metropolis(1)) {
                if (!p->step)
                    p->step = 1;
                p->index += p->step;
                if (p->index < 0) {
                    p->index = 1;
                    p->step = 1;
                } else if (p->index >= path->count) {
                    p->step = -1;
                    p->index -= 2;
                }
                packet = family2ObjectAllocOutgoingPacket_Metropolis();
                if (!packet)
                    return;
                cursor = packet + family2ObjectBuildPacketHeader_Metropolis(1, uid, D_001A5F78[0] + 500, 1, packet);
                *(int *)cursor = p->index;
                cursor += 4;
                *(int *)packet = cursor - packet;
            }
        }

        if (p->slot != -1)
            id = family2ActorTargetFindNearbyUid_Metropolis(
                    obj, D_0034F4EC[0]->groups[p->group], 0, 0, p->range, -1.f, 10.f);
        if (id == -1 || !family2ActorTargetResolveUidPosition_Metropolis(id, target, -1, 0))
            break;

        p->child = -1;
        p->point[2] = 0.f;
        radius = randomFloatRange_Metropolis(3.5f, 5.f);
        angle = angleAddWrapPi_Metropolis(obj->yaw,
                randomFloatRange_Metropolis(D_001DBFEC, D_001DBFF0) * .017453292f);
        p->point[0] = vaFastCosf_Metropolis(angle) * radius;
        p->point[1] = vaFastSinf_Metropolis(angle) * radius;
        p->point[2] = 0.f;
        vecNormalizeToLength_Metropolis(p->point, p->point, radius);
        storeLoadedSumXYZ(p->point, p->point, obj->pos);
        p->point[2] += D_001DBFE8;
        p->point[2] = collSampleRaisedPointLineHit_Metropolis(p->point, 0, 0, .5f);
        p->timer = 0;
        p->mode = 2;

        packet = family2ObjectAllocOutgoingPacket_Metropolis();
        if (!packet)
            return;
        cursor = packet + family2ObjectBuildPacketHeader_Metropolis(1, uid, D_001A5F78[0] + 500, 0, packet);
        *(Point *)cursor = *(Point *)p->point;
        cursor += 12;
        *(int *)packet = cursor - packet;
        break;

    case 2:
        if (++p->timer > 50 && p->child == -1)
            p->child = effect1a1bQueueRecreateFromMoby_Metropolis(p->source[p->slot], p->point);
        if (p->timer > p->delay) {
            p->mode = 1;
            p->link[p->slot] = family2ObjectFindByUid_Metropolis(p->child);
        }
        break;
    }
}
