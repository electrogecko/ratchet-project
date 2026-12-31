// shelf-compile-profile: g8_opt_stack_vu0_childpackets_ps2eeas

#include "metropolis_vector.h"

typedef union { // 0x10
    /* 0x00 */ UyaQuadword q;
    /* 0x00 */ float f[4];
} Vector;

typedef struct { // 0x100
    /* 0x00 */ char bytes[256];
} Moby;

typedef struct { // 0x12c
    /* 0x000 */ char pad[296];
    /* 0x128 */ int time;
} Session;

extern Moby *D_002485DC;
extern int D_00248618;
extern short *D_0028EAA0[];
extern Session D_001A5E50;

extern int *family2ObjectAllocOutgoingPacket_Metropolis(void);
extern int func_197588(int);
extern int family2ObjectBuildPacketHeader_Metropolis(int, int, int, int, int *);
extern float vaFastCosf_Metropolis(float);
extern float vaFastSinf_Metropolis(float);
extern float angleAddWrapPi_Metropolis(float, float);
extern void family2ObjectQueueDeferredPayloadPacket_Metropolis(int, int, int *);

void effect109dGroupQueueCreateChildren_Metropolis(Vector *position, int group, int type, int *out,
        int unused, int owner, int flags)
{
    Vector center;
    float *origin = center.f;
    int ids[8], children[8];
    Vector offset;
    int *packet, *cursor;
    int i, id, parent, size;
    float angle;
    short *slot;
    Moby *child;

    __asm__ ("" : "+r"(origin));
    /* Retail leaves unused child slots and offset.w at their stack values. */
    __asm__ ("" : "=m"(children), "=m"(offset));
    center.q = position->q;
    packet = family2ObjectAllocOutgoingPacket_Metropolis();

    /* The high bit terminates the group after the current member. */
    slot = D_0028EAA0[group];
    i = 0;
    if ((group & 255) != 255 && group <= D_00248618 && slot) {
        do {
            child = &D_002485DC[*slot & 0x7fff];
            if (!child)
                break;
            ++slot;
            children[i++] = child - D_002485DC;
            if ((group & 255) == 255 || group > D_00248618 || !slot)
                break;
        } while (slot[-1] >= 0 || slot == D_0028EAA0[group]);
    }
    if (!packet)
        return;

    /* The center child alone carries the 1337 marker. */
    id = func_197588(2);
    parent = func_197588(2);
    ids[0] = id;
    size = family2ObjectBuildPacketHeader_Metropolis(0, id, D_001A5E50.time + 500, 4253, packet);
    cursor = (int *)((char *)packet + size);
    ((float *)cursor)[0] = origin[0];
    ((float *)cursor)[1] = origin[1];
    ((float *)cursor)[2] = origin[2];
    ((float *)cursor)[3] = origin[3];
    cursor[4] = type;
    cursor += 4;
    cursor[2] = 1337;
    cursor[1] = parent;
    cursor[3] = 0;
    cursor[4] = owner;
    cursor[5] = flags;
    cursor[6] = children[0];
    *packet = size + 44;
    out[0] = id;

    angle = 3.14159265f;
    for (i = 1; i < 5; ++i) {
        offset.f[0] = vaFastCosf_Metropolis(angle) * 2.f;
        offset.f[1] = vaFastSinf_Metropolis(angle) * 2.f;
        offset.f[2] = 0.f;
        angle = angleAddWrapPi_Metropolis(angle, .52359879f);
        addOffset(offset.f, offset.f, origin);
        __asm__ ("" : : "m"(offset));

        packet = family2ObjectAllocOutgoingPacket_Metropolis();
        if (!packet)
            return;

        id = func_197588(2);
        size = family2ObjectBuildPacketHeader_Metropolis(0, id, D_001A5E50.time + 500, 4253, packet);
        cursor = (int *)((char *)packet + size);
        ((float *)cursor)[0] = offset.f[0];
        ((float *)cursor)[1] = offset.f[1];
        ((float *)cursor)[2] = offset.f[2];
        ((float *)cursor)[3] = offset.f[3];
        cursor[4] = type;
        cursor[5] = parent;
        cursor[6] = 0;
        cursor[7] = 0;
        cursor[8] = owner;
        cursor[9] = flags;
        cursor[10] = children[i];
        out[i] = ids[i] = id;
        *packet = size + 44;
    }

    family2ObjectQueueDeferredPayloadPacket_Metropolis(parent, i, ids);
}
