typedef struct {
    char pad[28];
    int flags;
    short left, top, right, bottom;
    char rest[8];
} Clip;
extern int D_002480FC, D_0024915C;
extern char *D_00249148[];
extern Clip D_259360[];
extern void renderApplyScissorRect_Metropolis(int, int, int, int, char *);
extern void func_1331A0(int, int);
extern void renderResolveClipVolumeQueueEntry_Metropolis(char *, int);

void renderFlushClipVolumeQueue_Metropolis(void)
{
    char *buffers[2];
    int i, current, next, index;

    if (!D_002480FC)
        return;
    buffers[0] = D_00249148[1 - D_0024915C];
    buffers[1] = buffers[0] + 0x40000;
    index = 0;
    next = -1;
    for (i = 31; i >= 0; i--) {
        Clip *c = &D_259360[i];
        if (c->flags & 4) {
            next = i;
            renderApplyScissorRect_Metropolis(c->left, c->top, c->right, c->bottom, buffers[index]);
            func_1331A0(0, 0);
        }
    }

    if (next == -1)
        return;
    current = next;
    while (current >= 0) {
        index = 1 - index;
        next = -1;
        for (i = current - 1; i >= 0; i--) {
            Clip *c = &D_259360[i];
            if (c->flags & 4) {
                next = i;
                renderApplyScissorRect_Metropolis(c->left, c->top, c->right, c->bottom, buffers[index]);
            }
        }

        renderResolveClipVolumeQueueEntry_Metropolis(buffers[1 - index], current);
        if (((Clip *)((unsigned)D_259360 + current * sizeof(Clip)))->flags & 1) {
            ((Clip *)((unsigned)D_259360 + current * sizeof(Clip)))->flags &= ~5;
            D_002480FC--;
        }
        if (next >= 0)
            func_1331A0(0, 0);
        current = next;
    }
}
