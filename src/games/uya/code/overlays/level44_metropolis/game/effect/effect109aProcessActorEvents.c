// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef struct Packet Packet;
struct Packet {
    int pad[2];
    int event[31];
    Packet *next;
};

extern int D_001A5E50[];
extern void family2ObjectQueueReleasePacket_Metropolis(int);
extern int family2ActorTargetResolveUidPosition_Metropolis(int, void *, int, int);
extern void vaSoundPlayByOClassFunc_Metropolis(int, int, u8 *, int);
extern int family2MobyGetLocalStateLatch_Metropolis(u8 *);
extern void sharedEffectBurstCreate_Metropolis(
    u8 *, int, int, int, int, int, int, int,
    int, int, int, int, int, int, int, int,
    int, int, int, int, int, int, int, int, int, int,
    float, float, float, float);
extern void effect109aPlayReleaseBurst_Metropolis(u8 *);
extern void family2ObjectReleaseForMobyAndQueuePacket_Metropolis(u8 *);
extern void mobySetStateAndRememberPrevious_Metropolis(u8 *, int, int);
extern void soundStopHandlesForOwner_Metropolis(u8 *, int);
extern Packet *family2ObjectFreeQueuedPacket_Metropolis(Packet *, Packet **);
extern float vecDistance3_Metropolis(u8 *, u8 *);

static inline void releaseActor(u8 *obj)
{
    family2ObjectReleaseForMobyAndQueuePacket_Metropolis(obj);
    mobySetStateAndRememberPrevious_Metropolis(obj, 37, -1);
    *(int *)(obj + 152) = 0;
    *(unsigned short *)(obj + 52) |= 0x41;
    *(unsigned short *)(obj + 52) &= ~0x1000;
    soundStopHandlesForOwner_Metropolis(obj, 1);
}

void effect109aProcessActorEvents_Metropolis(int uid, u8 *obj)
{
    u8 *data = *(u8 **)(obj + 104);
    u8 *guber = *(u8 **)(obj + 144);
    Packet *packet;
    UyaQuadword position;
    int result;

    if (data[62] == 2) {
        family2ObjectQueueReleasePacket_Metropolis(uid);
        releaseActor(obj);
        return;
    }

    packet = *(Packet **)(guber + 56);
    while (packet) {
        int *event = packet->event;

        if (D_001A5E50[74] < event[2]) {
            packet = packet->next;
            continue;
        }

        switch (event[0]) {
        case 1:
            result = family2ActorTargetResolveUidPosition_Metropolis(event[3], &position, -1, 0);
            if (result) {
                vaSoundPlayByOClassFunc_Metropolis(3, 0, obj, 0x109a);
                *(int *)(data + 560) = result;
                *(int *)(data + 692) = event[3];
            }
            break;
        case 2:
            if (!family2MobyGetLocalStateLatch_Metropolis(obj))
                sharedEffectBurstCreate_Metropolis(obj + 16, 0, 10, 4, 5, 5, 10, 0,
                    0, 1, 0, 0, 1, 0, 1, 0,
                    0x388ef7, 0x63f7, 0x407fff, 0x20ff, 0x8fff, 0x3064ff,
                    0x7f60a0ff, 0x280000ff, 0x3064ff, 0,
                    0.8f, 3.0f, 2.0f, 2.0f);
            effect109aPlayReleaseBurst_Metropolis(obj);
            releaseActor(obj);
            return;
        }
        packet = family2ObjectFreeQueuedPacket_Metropolis(packet, (Packet **)(guber + 56));
    }

    if (*(int *)(data + 692)) {
        *(short *)(data + 564) = 0;
        *(int *)(data + 560) = family2ActorTargetResolveUidPosition_Metropolis(
            *(int *)(data + 692), data + 544, *(int *)(data + 684), 0);
        if (*(int *)(data + 560) &&
            vecDistance3_Metropolis(obj + 16, data + 544) <= *(float *)(data + 580) + 5.0f &&
            vecDistance3_Metropolis(obj + 16, data + 704) < *(float *)(data + 580) * 3.0f)
            *(short *)(data + 564) = 1;
    }
}
