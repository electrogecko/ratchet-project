// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned char u8;
typedef struct {
    float pos[4];
    float size;
    int pad[3];
    u8 *obj;
    u8 project, bucket, gap[10];
    float x, y;
    int pad2[2];
} Sprite;
typedef struct {
    Sprite items[14];
    int count;
} Queue;

extern Queue D_00253AC0;
extern int D_00240490, D_00240494, D_00240480, D_00240484, g_splitScreenLast;
extern void vaWorldSpaceToScreenSpace_Metropolis(float *, float *);
extern void effectDrawQueuedScreenSprite_Metropolis(Sprite *, float, float);

void effectDrawQueuedScreenSpritesForBucket_Metropolis(int bucket)
{
    int i;
    float point[4];
    Sprite *item;

    if (!D_00253AC0.count)
        return;

    for (i = 0; i < D_00253AC0.count; ++i) {
        item = &D_00253AC0.items[i];
        if (item->bucket != bucket || !item->obj || item->obj[32] == 254 || item->obj[32] == 253)
            continue;

        if (item->project) {
            vaWorldSpaceToScreenSpace_Metropolis(point, item->pos);
            point[0] = (point[0] - D_00240490) * 0.0625f;
            point[1] = (point[1] - D_00240494) * 0.0625f;
        } else {
            point[0] = D_00240480 * item->x;
            point[1] = D_00240484 * item->y;
        }
        if (g_splitScreenLast)
            item->size *= 0.75f;
        effectDrawQueuedScreenSprite_Metropolis(item, point[0], point[1]);
    }

    if (!g_splitScreenLast)
        D_00253AC0.count = 0;
}
