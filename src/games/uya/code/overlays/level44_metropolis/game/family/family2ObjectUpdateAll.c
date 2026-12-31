// shelf-compile-profile: g8_opt_stack_noczd_ps2eeas_g8
// shelf-hoist-only: D_001DDD28

typedef unsigned char u8;
typedef struct {
    int pad[4];
    float pos[3];
    char pad1[76];
    void *data;
    char pad2[36];
    void *object;
    char pad3[22];
    short type;
} Moby;

typedef struct {
    int id;
    char pad[24];
    Moby *moby;
    int pad1[2];
    void (*update)(Moby *);
    void (*tick)(Moby *);
    u8 active, state;
    char pad2[18];
} Object;

extern Object D_00337360[50];
extern int D_002495F0, D_001DDD28, D_002412AC;
extern int D_001A5F78[];
extern void family2ObjectNoopMaintenance_Metropolis(void);
extern void family2ObjectDispatchPendingPackets_Metropolis(void);
extern void family2ObjectSendOutgoingPackets_Metropolis(int);
extern void mobyAnimTickMain_Metropolis(Moby *);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(Moby *);
extern void family2ObjectQueueReleasePacket_Metropolis(int);

void family2ObjectUpdateAll_Metropolis(void)
{
    int i;

    family2ObjectNoopMaintenance_Metropolis();
    D_002495F0 = 0;
    D_001DDD28 = D_001A5F78[0];
    family2ObjectDispatchPendingPackets_Metropolis();
    if (D_002412AC % 15 == 0)
        family2ObjectSendOutgoingPackets_Metropolis(5);

    for (i = 0; i < 50; ++i) {
        if (D_00337360[i].state != 1 || !D_00337360[i].moby ||
            !D_00337360[i].moby->object || !D_00337360[i].moby->data)
            continue;

        if (D_00337360[i].active && D_00337360[i].tick)
            D_00337360[i].tick(D_00337360[i].moby);
        if (D_00337360[i].update)
            D_00337360[i].update(D_00337360[i].moby);

        if (D_00337360[i].moby && D_00337360[i].moby->type == 0x109d) {
            mobyAnimTickMain_Metropolis(D_00337360[i].moby);
            mobyRefreshTransformBoundsAndGrid_Metropolis(D_00337360[i].moby);
        }

        if (D_00337360[i].moby->pos[0] < 2.0f || D_00337360[i].moby->pos[0] > 1021.0f ||
            D_00337360[i].moby->pos[1] < 2.0f || D_00337360[i].moby->pos[1] > 1021.0f ||
            D_00337360[i].moby->pos[2] < 2.0f || D_00337360[i].moby->pos[2] > 1021.0f)
            family2ObjectQueueReleasePacket_Metropolis(D_00337360[i].id);
    }

    family2ObjectNoopMaintenance_Metropolis();
}
