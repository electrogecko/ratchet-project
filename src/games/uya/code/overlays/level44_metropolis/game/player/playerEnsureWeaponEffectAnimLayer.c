// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned char u8;
typedef struct {
    u8 pad[6], sequence, previous;
    int flags;
    u8 pad1[12];
    void *resource;
    int pad2;
    u8 start, oldStart, end, oldEnd;
    float time, weight, rate;
    u8 pad3[2], state, pad4[5];
    void *pose, *lastPose;
} Layer;

typedef struct {
    u8 pad[1856];
    Layer *layers[2];
    u8 rest[7644];
    void *moby;
    u8 gap[88];
    u8 storage[2][960];
    u8 poses[2][2][1024];
} Player;

extern int D_00246268[2], D_002462C8[2];
extern u8 D_0026E850[];
extern void *D_0026DE00[];
extern Layer *func_0046B0A0(void *, int, void *, int);
extern void mobyAnimLayerAdvanceAndBuildPose_Metropolis(void *, Layer *);

void playerEnsureWeaponEffectAnimLayer_Metropolis(Player *player, int index, int seq, int end, int start)
{
    Layer *layer;

    if (player->layers[index])
        return;

    layer = func_0046B0A0(player->moby, D_00246268[index], player->storage[index], 960);
    player->layers[index] = layer;
    layer->flags = 0;
    layer->state = 0;
    /* Two 1024-byte pose buffers per layer. */
    layer->pose = (u8 *)player + (11520 + index * 2048);
    layer->oldEnd = layer->end = end;
    layer->oldStart = layer->start = start;
    layer->lastPose = (u8 *)player + (12544 + index * 2048);
    layer->sequence = seq;
    layer->previous = seq;
    layer->time = 0.0f;
    layer->weight = 0.0f;
    layer->rate = 0.0f;

    if (seq)
        layer->resource = D_0026DE00[D_0026E850[D_002462C8[index]]];

    mobyAnimLayerAdvanceAndBuildPose_Metropolis(player->moby, layer);
}
