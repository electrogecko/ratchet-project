// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
typedef int qword __attribute__((mode(TI)));

struct TrailSeg
{
    qword pos;
    qword dir;
    char pad20[0x10];
    int f30;
    int f34;
    int slotId;
    int f3c;
};

struct LavaPvar
{
    char pad0[0x24];
    int head;
    char pad28[0x8];
    int wrapped;
    int count;
    int lastHead;
    char pad3c[0x20];
    struct TrailSeg *segs;
};

extern void mode8ClearSlotState_Metropolis(int);
extern int func_004C3A10(char *, struct TrailSeg *, float, float, float);

void lavaGunAppendFlameTrailSegment_Metropolis(char *moby, qword *pos, qword *dir, int a3)
{
    struct LavaPvar *pvar = *(struct LavaPvar **)(moby + 0x68);
    struct TrailSeg *seg = &pvar->segs[pvar->head];
    seg->pos = *pos;
    seg->dir = *dir;
    if (seg->slotId >= 0)
    {
        mode8ClearSlotState_Metropolis(seg->slotId);
    }
    seg->slotId = func_004C3A10(moby, seg, 1.0f, 1.0f, 1.0f);
    seg->f30 = a3;
    seg->f3c = 1;
    seg->f34 = 0;
    pvar->lastHead = pvar->head;
    pvar->head++;
    if (pvar->head >= 0x23)
    {
        pvar->wrapped = 1;
        pvar->head = 0;
    }
    else if (pvar->wrapped != 1)
    {
        pvar->count++;
    }
}
