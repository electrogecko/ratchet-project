typedef float Vector[4] __attribute__((aligned(16)));

typedef struct { int count, pad[3]; Vector points[0]; } Path;

typedef struct {
    char pad[672];
    int filter, gap[4], target, gap2[2];
    float radius;
    int unused, path, gap3[9], mode, gap4[27], state, gap5[2], index, last, gap6[26], direction;
} Controller;

typedef struct {
    char pad[16];
    Vector pos;
    char gap[72];
    Controller *ctrl;
    char gap2[36];
    int *handle;
} Moby;

typedef struct { char pad[296]; int tick; } Game;

extern Path *D_0028FE00[];
extern Game D_001A5E50;
extern int D_0024145C;
extern int family2ActorTargetFindNearbyUid_Metropolis(Moby *, int, int, float, int, float, float);
extern int *family2ObjectAllocOutgoingPacket_Metropolis(void);
extern int family2ObjectBuildPacketHeader_Metropolis(int, int, int, int, int *);
extern float vecDistance3_Metropolis(float *, float *);
extern int randomIntMod_Metropolis(int);
extern int family2ActorTargetResolveUidPosition_Metropolis(int, float *, int, int);
extern int randomIntRangeInclusive_Metropolis(int, int);

static inline float searchLimit(void)
{
    float limit = -1.f;

    if (D_0024145C == 45 || D_0024145C == 55)
        limit = 10.f;
    return limit;
}

static inline void setTarget(Controller *c, int uid, int id, int *packet)
{
    int *out = (int *)((char *)packet + family2ObjectBuildPacketHeader_Metropolis(
        1, id, D_001A5E50.tick + 500, 0, packet));

    *out++ = uid;
    *packet = (char *)out - (char *)packet;
    c->target = uid;
    c->state = 2;
}

void effect109fDeferredTargetSearch_Metropolis(Moby *m)
{
    Controller *c;
    int id, uid, next, old, i, nearest;
    Path *path;
    int *packet, *out;
    Vector point;
    float limit;

    if (!m)
        return;
    c = m->ctrl;
    id = *m->handle;
    if (!c->state)
        c->state = 1;

    switch (c->state) {
    case 1: {
        int count;
        Path *route;

        if (c->mode == -1)
            return;
        limit = searchLimit();
        uid = family2ActorTargetFindNearbyUid_Metropolis(
            m, c->mode, 0, c->radius, c->filter, -1.f, limit);
        if (uid != -1) {
            packet = family2ObjectAllocOutgoingPacket_Metropolis();
            if (!packet)
                return;
            setTarget(c, uid, id, packet);
            return;
        }

        /* Patrol in both directions when there is no target. */
        if (c->path == -1)
            return;
        route = D_0028FE00[c->path];
        if (c->last != -1 && !(vecDistance3_Metropolis(m->pos, route->points[c->last]) < 1.f))
            return;
        if (randomIntMod_Metropolis(99))
            return;

        if (!c->direction)
            c->direction = 1;
        count = route->count;
        next = c->last + c->direction;
        if (next > count - 1) {
            c->direction = -1;
            next = count - 2;
        }
        if (next < 0) {
            c->direction = 1;
            next = 0;
        }
        old = c->last;
        if (next == old)
            return;
        c->last = next;
        c->index = next;
        {
            int *update = family2ObjectAllocOutgoingPacket_Metropolis();
            if (!update)
                return;
            out = (int *)((char *)update + family2ObjectBuildPacketHeader_Metropolis(
                1, id, D_001A5E50.tick + 500, 3, update));
            *out++ = next;
            *out++ = old;
            *update = (char *)out - (char *)update;
        }
        break;
    }

    case 2: {
        path = 0;
        if (c->path != -1)
            path = D_0028FE00[c->path];
        limit = searchLimit();
        uid = family2ActorTargetFindNearbyUid_Metropolis(
            m, c->mode, 0, c->radius + 7.f, c->filter, -1.f, limit);
        __asm__("" : : : "memory");
        if (c->target != uid) {
            packet = family2ObjectAllocOutgoingPacket_Metropolis();
            if (!packet)
                return;
            setTarget(c, uid, id, packet);
        }
        if (uid == -1) {
            c->state = 1;
            return;
        }

        nearest = c->index;
        if (c->path == -1)
            return;
        if (path && vecDistance3_Metropolis(m->pos, path->points[nearest]) < 0.5f &&
            !randomIntMod_Metropolis(99)) {
            float best = 99999.f;

            if (!family2ActorTargetResolveUidPosition_Metropolis(c->target, point, -1, 1))
                return;
            for (i = 0; i < path->count; i++) {
                float dist = vecDistance3_Metropolis(point, path->points[i]);
                if (dist < best) {
                    best = dist;
                    nearest = i;
                }
            }
        }
        if (c->path != -1 && nearest != c->index) {
            int current = c->index;

            /* Move one waypoint toward the nearest point. */
            if (nearest < current)
                nearest = current - 1;
            else
                nearest = current + 1;
            c->index = nearest;
            c->last = nearest;
            packet = family2ObjectAllocOutgoingPacket_Metropolis();
            if (!packet)
                return;
            {
                int delay = 500 + randomIntRangeInclusive_Metropolis(0, 300);

                out = (int *)((char *)packet + family2ObjectBuildPacketHeader_Metropolis(
                    1, id, D_001A5E50.tick + delay, 2, packet));
            }
            *out++ = nearest;
            *packet = (char *)out - (char *)packet;
        }
        break;
    }
    }
}
