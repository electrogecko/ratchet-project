// shelf-compile-profile: g16_opt_stack_ps2eeas_g16

typedef unsigned char u8;
typedef struct Packet Packet;
struct Packet {
    int pad[2];
    int event[31];
    Packet *next;
};

typedef struct { int x, y, z; } Point;
extern u8 D_001FE1A0[];
extern void soundStopHandle_Metropolis(int);
extern int D_001A5E50[];
extern u8 D_00242AB0[16];
extern void mobySetStateAndRememberPrevious_Metropolis(u8 *, int, int);
extern void effectEmitImpactBurst_Metropolis(float, float, float, float, float, float, float, float, u8 *, int, const void *, int, int, int, int, int, int, int);
extern void vaSoundMobyPlayFunc_Metropolis(int, int, u8 *);
extern void family2ObjectReleaseForMobyAndQueuePacket_Metropolis(u8 *);
extern int family2ObjectUnregisterActiveActorTarget_Metropolis(int);
extern void soundStopHandlesForOwner_Metropolis(u8 *, int);
extern Packet *family2ObjectFreeQueuedPacket_Metropolis(Packet *, Packet **);

void effect1a91ProcessActorEvents_Metropolis(int actorUid, u8 *obj)
{
    register u8 *data __asm__("$18") = *(u8 **)(obj + 144);
    register int uid __asm__("$21") = actorUid;
    Packet *packet = *(Packet **)(data + 56);
    u8 *p = *(u8 **)(obj + 104);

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
                mobySetStateAndRememberPrevious_Metropolis(obj, 2, -1);
                *(Point *)(p + 720) = *(Point *)(packet->event + 4);
                break;
            case 1:
                *(int *)(p + 1104) = packet->event[4];
                packet = family2ObjectFreeQueuedPacket_Metropolis(packet, (Packet **)(data + 56));
                continue;
            default:
                /* Retail rechecks this packet without advancing the queue. */
                continue;
            }
            break;
        case 2:
            effectEmitImpactBurst_Metropolis(3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f,
                obj, 15, D_00242AB0, 255, 180, 0, 0, 35, 0, 3);
            vaSoundMobyPlayFunc_Metropolis(2, 0, obj);
            {
                int handle = *(int *)(p + 684);
                if (handle != -1) {
                    u8 *slot = D_001FE1A0 + handle * 128;
                    if (*(u8 **)(slot + 220) == obj && slot[208])
                        soundStopHandle_Metropolis(handle);
                }
                *(int *)(p + 684) = -1;
            }
            family2ObjectReleaseForMobyAndQueuePacket_Metropolis(obj);
            family2ObjectUnregisterActiveActorTarget_Metropolis(uid);
            *(int *)(obj + 152) = 0;
            *(unsigned short *)(obj + 52) |= 0x41;
            *(unsigned short *)(obj + 52) &= ~0x1000;
            soundStopHandlesForOwner_Metropolis(obj, 1);
            mobySetStateAndRememberPrevious_Metropolis(obj, 37, -1);
            return;
        }
        packet = family2ObjectFreeQueuedPacket_Metropolis(packet, (Packet **)(data + 56));
    }
}
