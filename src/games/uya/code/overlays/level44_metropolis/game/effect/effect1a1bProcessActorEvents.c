// shelf-compile-profile: g16_opt_stack_ps2eeas_g16

typedef unsigned char u8;
typedef struct Packet Packet;
struct Packet {
    int pad[2];
    int event[30];
    Packet *prev;
    Packet *next;
};
typedef struct { int uid; u8 pad[9556]; int *owner; } Player;

extern u8 D_001FE1A0[];
extern int D_001A5E50[];
extern u8 D_00242AB0[16];
extern void mobySetStateAndRememberPrevious_Metropolis(u8 *, int, int);
extern void mobyAnimBlendToSequence_Metropolis(u8 *, int, int, int);
extern int family2MobyGetLocalStateLatch_Metropolis(u8 *);
extern Packet *family2ObjectFreeQueuedPacket_Metropolis(Packet *, Packet **);
extern Player *vaGetMissionDef_Metropolis(int);
extern void family2MobySetLocalStateLatch_Metropolis(u8 *, int);
extern void family2MobyClearLocalStateLatch_Metropolis(u8 *, int, int);
extern void soundStopHandle_Metropolis(int);
extern void effectEmitDirectionalParticleBurst_Metropolis(u8 *, u8 *, u8 *, int, int, int,
        float, float, float, float, float, float, float, int, int, int, int, int, int);
extern void effectEmitImpactBurst_Metropolis(u8 *, int, const void *,
        float, float, float, float, int, float, float, float, float, int, int, int, int, int, int);
extern void family2ObjectReleaseForMobyAndQueuePacket_Metropolis(u8 *);
extern void soundStopHandlesForOwner_Metropolis(u8 *, int);
extern int family2ActorTargetResolveUidPosition_Metropolis(int, u8 *, int, int);

void effect1a1bProcessActorEvents_Metropolis(int uid, u8 *obj)
{
    register u8 *data __asm__("$22") = *(u8 **)(obj + 144);
    register Packet *packet __asm__("$18") = *(Packet **)(data + 56);
    u8 *p = *(u8 **)(obj + 104);
    int i;
    Player *player;

    while (packet) {
        int *event = packet->event;
        if (D_001A5E50[74] < event[2]) {
            packet = packet->next;
            continue;
        }

        switch (event[0]) {
        case 1:
            switch (event[3]) {
            case 0:
                mobySetStateAndRememberPrevious_Metropolis(obj, 7, -1);
                if (obj[67] != 2)
                    mobyAnimBlendToSequence_Metropolis(obj, 2, 0, 6);
                __builtin_memcpy(p + 544, packet->event + 4, 16);
                break;

            case 2:
                *(float *)(p + 560) = .8f;
                *(float *)(p + 568) = .5f;
                if (obj[67] != 2)
                    mobyAnimBlendToSequence_Metropolis(obj, 2, 0, 3);
                mobySetStateAndRememberPrevious_Metropolis(obj, 3, -1);
                if (!family2MobyGetLocalStateLatch_Metropolis(obj))
                    *(int *)(p + 676) = 1;
                break;

            case 3:
                mobySetStateAndRememberPrevious_Metropolis(obj, 4, -1);
                if (obj[67] != 3)
                    mobyAnimBlendToSequence_Metropolis(obj, 3, 0, 3);
                if (!family2MobyGetLocalStateLatch_Metropolis(obj))
                    *(int *)(p + 676) = 10;
                break;

            case 1:
                mobySetStateAndRememberPrevious_Metropolis(obj, 2, -1);
                *(float *)(p + 560) = .8f;
                *(float *)(p + 568) = .1f;
                if (obj[67] != 2)
                    mobyAnimBlendToSequence_Metropolis(obj, 2, 0, 6);
                *(int *)(p + 736) = packet->event[4];
                if (!family2MobyGetLocalStateLatch_Metropolis(obj)) {
                    *(int *)(p + 676) = 4;
                    *(int *)(p + 704) = *(int *)(p + 736);
                }
                /* The free list relinks this packet but retains its event tick. */
                packet = family2ObjectFreeQueuedPacket_Metropolis(packet, (Packet **)(data + 56));
                if (*(int *)(p + 736) != -1) {
                    for (i = 0; i < 4; ++i) {
                        player = vaGetMissionDef_Metropolis(i);
                        if (player->uid == *(int *)(p + 736))
                            family2MobySetLocalStateLatch_Metropolis(obj, event[2]);
                    }
                    /* Retail keeps this check even though the scan ends at four. */
                    if (i == 8)
                        family2MobyClearLocalStateLatch_Metropolis(obj, *player->owner, event[2]);
                }
                continue;
            }
            break;

        case 2:
            {
                int handle = *(int *)(p + 716);
                if (handle != -1) {
                    u8 *slot = D_001FE1A0 + handle * 128;
                    if (*(u8 **)(slot + 220) == obj && slot[208])
                        soundStopHandle_Metropolis(handle);
                }
                *(int *)(p + 716) = -1;
            }
            effectEmitDirectionalParticleBurst_Metropolis(obj, p + 688, obj + 16, 5, 2, 4,
                    2.f, 0.f, 2.f, 1.f, 9.f, 1.f, 0.f, -1, 0, 1, -1, 0, 0x1010001);
            effectEmitImpactBurst_Metropolis(obj, 15, D_00242AB0,
                    3.f, 6.f, 3.f, 6.f, 255, -1.f, -1.f, 1.f, 1.f, 180, 0, 0, 35, 0, 3);
            family2ObjectReleaseForMobyAndQueuePacket_Metropolis(obj);
            mobySetStateAndRememberPrevious_Metropolis(obj, 37, -1);
            *(int *)(obj + 152) = 0;
            *(unsigned short *)(obj + 52) |= 0x41;
            *(unsigned short *)(obj + 52) &= ~0x1000;
            soundStopHandlesForOwner_Metropolis(obj, 1);
            return;
        }
        packet = family2ObjectFreeQueuedPacket_Metropolis(packet, (Packet **)(data + 56));
    }
    if (*(int *)(p + 736))
        family2ActorTargetResolveUidPosition_Metropolis(*(int *)(p + 736), p + 720, -1, 0);
}
