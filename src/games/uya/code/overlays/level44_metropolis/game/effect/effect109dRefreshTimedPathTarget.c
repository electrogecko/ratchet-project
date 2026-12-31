// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DB674

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef union { UyaQuadword q; float f[4]; } Vector;

typedef struct {
    u8 pad[112];
    float radius, height;
    u8 gap[152];
    Vector motion;
    u8 gap2[304];
    int remaining, unknown, retries;
    u8 gap3[88];
    int start;
    u8 gap4[24];
    Vector target, backup;
    u8 gap5[128];
    Vector saved, velocity;
} Path;

typedef struct {
    u8 pad[16];
    Vector pos;
    u8 mode, gap[71];
    Path *path;
    u8 gap2[132];
    Vector facing;
} Moby;

extern struct { u8 pad[296]; int time; } D_001A5E50;
extern float D_001DB674;
extern float vecLength_Metropolis(Vector *);
extern void effect109dClearSiblingMoby98IfVectorActive_Metropolis(Moby *);
extern void effect109dBuildPathCandidatePoint_Metropolis(Moby *, Vector *, float);
extern float effect109dLineProbeVisibilityFraction_Metropolis(Vector *, Vector *, float, int, Moby *);
extern int collisionSegmentIsClear_Metropolis(Vector *, Vector *, int);
extern float func_003E7CF0(float, int);
extern void func_003E7550(Vector *);
extern void effect109dRestoreSiblingMoby98FromClass_Metropolis(Moby *);
extern u8 *family2ObjectAllocOutgoingPacket_Metropolis(void);
extern int family2ObjectBuildPacketHeader_Metropolis(int, int, int, int, u8 *);

void effect109dRefreshTimedPathTarget_Metropolis(Moby *obj, int id, int send)
{
    Vector point, origin, temp;
    Path *path = obj->path;
    int ticks = (int)((path->start + (int)D_001DB674 - D_001A5E50.time) * .06f);
    float length, fraction;
    int clear;
    u8 *packet, *cursor;

    path->remaining = ticks;
    length = vecLength_Metropolis(&path->motion);
    if (ticks > 0) {
        effect109dClearSiblingMoby98IfVectorActive_Metropolis(obj);
        origin.q = obj->pos.q;
        origin.f[2] += path->radius + path->height;
        effect109dBuildPathCandidatePoint_Metropolis(obj, &point, 0.f);
        fraction = effect109dLineProbeVisibilityFraction_Metropolis(&origin, &point, path->radius, 0, obj);
        clear = collisionSegmentIsClear_Metropolis(&origin, &point, 0);

        if (fraction != 1.f || !clear) {
            effect109dBuildPathCandidatePoint_Metropolis(obj, &point, 0.f);
            fraction = effect109dLineProbeVisibilityFraction_Metropolis(&origin, &point, path->radius, 0, obj);
            clear = collisionSegmentIsClear_Metropolis(&origin, &point, 0);
            if ((fraction != 1.f || !clear) && path->retries == 1) {
                effect109dBuildPathCandidatePoint_Metropolis(obj, &point, func_003E7CF0(length, ticks));
                fraction = effect109dLineProbeVisibilityFraction_Metropolis(&origin, &point, path->radius, 0, obj);
                clear = collisionSegmentIsClear_Metropolis(&origin, &point, 0);
            }
        }

        if (fraction == 1.f && clear == 1) {
            point.f[2] = obj->pos.f[2];
            path->target.q = point.q;
            path->saved.q = obj->facing.q;
            path->velocity.q = path->motion.q;
            path->retries = 0;
        } else if (path->retries <= 0) {
            obj->mode = 23;
            path->target.q = path->backup.q;
            path->saved.q = obj->facing.q;
            path->velocity.q = path->motion.q;
            path->retries++;
        } else {
            path->target.q = obj->pos.q;
            path->saved.q = obj->facing.q;
            /* Publish the stationary target with zero motion. */
            point.q = path->target.q;
            clearQuadword(&path->motion);
            clearQuadword(&path->velocity);
            temp.q = obj->pos.q;
            func_003E7550(&temp);
            path->retries = 0;
        }

        effect109dRestoreSiblingMoby98FromClass_Metropolis(obj);
        if (send == 1 && obj->mode == 24) {
            packet = family2ObjectAllocOutgoingPacket_Metropolis();
            if (packet) {
                cursor = packet + family2ObjectBuildPacketHeader_Metropolis(
                    1, id, D_001A5E50.time + 100, 2, packet);
                __builtin_memcpy(cursor, &point, 16);
                cursor += 16;
                __builtin_memcpy(cursor, &obj->facing, 16);
                cursor += 16;
                __builtin_memcpy(cursor, &path->motion, 16);
                cursor += 16;
                *(int *)cursor = D_001A5E50.time;
                cursor += 4;
                *(int *)packet = cursor - packet;
            }
        }
    }
}
