// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct {
    int uid;
    char pad[524];
    float correction[4], pad1[4], position[4], rotation[4];
    char pad2[176];
    unsigned char active;
} Vehicle;

typedef struct {
    float position[3], rotation[3];
    int time, uid;
    unsigned char flags;
} Packet;

typedef struct {
    int pad, connection;
    char pad1[360];
    int blocked;
    char pad2[1632];
    unsigned char channel;
} Match;

extern Match D_001A5E50;
extern int D_00240734;
extern void memFill32_Metropolis(void *, int, int);
extern void func_14AD08(int, int, int, int, int, void *);

static inline void copyXYZ(float *out, const float *src)
{
    out[0] = src[0];
    out[1] = src[1];
    out[2] = src[2];
}

void vehicleChildSendTransformPacket_Metropolis(Vehicle *vehicle, int time, int reset, int extra, int correction)
{
    /* The retail send includes three untouched bytes after the flag byte. */
    Packet packet;

    if (correction) {
        memFill32_Metropolis(packet.position, 0, 12);
        copyXYZ(packet.rotation, vehicle->correction);
    } else {
        copyXYZ(packet.position, vehicle->position);
        copyXYZ(packet.rotation, vehicle->rotation);
    }

    packet.time = time;
    packet.uid = vehicle->uid;
    if (reset)
        packet.flags = 1;
    else if (correction)
        packet.flags = 4;
    else
        packet.flags = 0;
    if (vehicle->active)
        packet.flags |= 8;
    if (extra)
        packet.flags |= 2;

    if (!D_001A5E50.blocked)
        func_14AD08(D_001A5E50.channel | 16, D_001A5E50.connection, -1, D_00240734, sizeof(packet), &packet);
}
