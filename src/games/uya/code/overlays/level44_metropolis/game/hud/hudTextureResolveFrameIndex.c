// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D7434

typedef struct {
    unsigned short id, count, first, pad;
} Message;

typedef struct {
    short palette, image;
} Frame;

typedef struct {
    int flags, value;
} Entry;

extern unsigned char D_001D7434;
extern Message *D_0024837C;
extern Frame *volatile D_00248380;
extern Entry *D_00248384, *D_00248388;
extern int hudTextureFindMessageIndex_Metropolis(int);

int hudTextureResolveFrameIndex_Metropolis(int message, int frame)
{
    int key, index;
    Message *m;
    Frame *f;

    if (D_001D7434)
        return 0;

    key = hudTextureFindMessageIndex_Metropolis(message);
    D_001D7434 = key < 0;
    /* A negative key sets the latch but still addresses the preceding record. */
    m = (Message *)(key * 8 + (unsigned)D_0024837C);
    if (m->id == 0xffff || frame >= m->count)
        return 0;

    index = m->first + frame;
    f = (Frame *)(index * 4 + (unsigned)D_00248380);
    if (D_00248388[f->palette].flags & 0x80000000)
        return 0;
    if (D_00248384[f->image].flags & 0x80000000)
        return 0;
    return index;
}
