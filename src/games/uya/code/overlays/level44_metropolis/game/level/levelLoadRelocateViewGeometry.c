// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct {
    unsigned long data;
    short y, x, width, height;
} Rect;

typedef struct {
    int pointer;
    char pad[28];
} Part;

typedef struct {
    short count, flags, old;
    char pad[26];
    Part parts[1];
} Group;

typedef struct {
    int id;
    short loaded, groups;
    int unused;
    short count, pad;
    Rect *rects;
    int a, b, c;
    Group *list[1];
} Geometry;

extern Geometry *D_00248FA0;

static __inline__ int leadingBits(int value)
{
    int count;
    __asm__ ("plzcw %0,%1" : "=r" (count) : "r" (value));
    return count;
}

void levelLoadRelocateViewGeometry_Metropolis(Geometry *view)
{
    int i, j, k;
    int *src;

    D_00248FA0 = view;
    view->loaded = 1;
    view->rects = (Rect *)((int)view->rects + (int)view);
    view->a += (int)view;
    view->b += (int)view;
    if (view->c)
        view->c += (int)view;

    /* Read each four-word source rectangle before packing it in place. */
    src = (int *)D_00248FA0->rects;
    for (i = 0; i < D_00248FA0->count; i++) {
        int x = *src++ >> 4;
        int y = *src++ >> 4;
        int w = 30 - leadingBits(*src++);
        int h = 30 - leadingBits(*src++);

        D_00248FA0->rects[i].x = x;
        D_00248FA0->rects[i].y = y;
        D_00248FA0->rects[i].width = w;
        D_00248FA0->rects[i].height = h;
        D_00248FA0->rects[i].data = 0;
    }

    for (k = 0; k < D_00248FA0->groups; k++) {
        Group *g = (Group *)((int)D_00248FA0->list[k] + (int)view);

        if (!(g->flags & 1) && g->old) {
            g->flags = g->old;
            g->old = 0;
        }
        D_00248FA0->list[k] = g;
        /* The group header occupies one 32-byte slot ahead of the parts. */
        for (j = 0; j < g->count; j++)
            ((Part *)g)[j + 1].pointer += (int)view;
    }
}
