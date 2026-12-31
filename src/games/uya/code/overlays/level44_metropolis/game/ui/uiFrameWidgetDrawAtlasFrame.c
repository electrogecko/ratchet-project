// shelf-compile-profile: g8_opt_stack_atlascolors_ps2eeas_g8

typedef struct { // 0x10
    /* 0x000 */ int a;
    /* 0x004 */ int b;
    /* 0x008 */ int c;
    /* 0x00c */ int d;
} Colors;

typedef struct { // 0x4c
    /* 0x000 */ char pad[32];
    /* 0x020 */ float dx;
    /* 0x024 */ float dy;
    /* 0x028 */ int shadow;
    /* 0x02c */ float angle;
    /* 0x030 */ int gap[2];
    /* 0x038 */ Colors corners;
    /* 0x048 */ unsigned short atlas;
    /* 0x04a */ unsigned short id;
} Widget;

typedef struct { // 0x10
    /* 0x000 */ float x;
    /* 0x004 */ float y;
    /* 0x008 */ float right;
    /* 0x00c */ float bottom;
} Rect;

extern float D_00245DB8, D_00245DBC;
extern int hudTextureResolveFrameIndex_Metropolis(int, int);
extern int uiWidgetHasPackedFlag_Metropolis(void *, int);
extern float angleWrapPi_Metropolis(float);
extern void hudTextureDrawFrameQuadRotatedColoredCorners_Metropolis(
    float, float, float, float, float, int, Colors *);

static inline void draw(int frame, float x, float y, float r, float bottom, float angle,
        Colors *in, Colors *out, Colors *tmp, int shadow)
{
    float w = (r - x) * .5f;
    float h = (bottom - y) * .5f;
    int a = in->a, b = in->b, c = in->c, d = in->d;

    /* Materialize all four channels even for a solid shadow. */
    if (shadow) {
        __asm__ ("" : "+r"(b), "+r"(c), "+r"(d) : "r"(a), "m"(*in));
    }
    tmp->a = a;
    tmp->b = b;
    tmp->c = c;
    tmp->d = d;
    *out = *tmp;

    hudTextureDrawFrameQuadRotatedColoredCorners_Metropolis(
        (int)((x + w) * D_00245DB8), (int)((y + h) * D_00245DBC),
        (int)(w * D_00245DB8), (int)(h * D_00245DBC), angleWrapPi_Metropolis(angle), frame, out);
}

void uiFrameWidgetDrawAtlasFrame_Metropolis(Widget *widget, Rect *rect)
{
    int frame = hudTextureResolveFrameIndex_Metropolis(widget->atlas, widget->id);
    Colors c, scratch, second;

    /* Snapshot the corners before querying the shadow flag. */
    scratch.a = widget->corners.a;
    scratch.b = widget->corners.b;
    scratch.c = widget->corners.c;
    scratch.d = widget->corners.d;
    c = scratch;

    if (uiWidgetHasPackedFlag_Metropolis(widget, 64)) {
        Colors third;

        scratch.a = scratch.b = scratch.c = scratch.d = widget->shadow;

        draw(frame, rect->x + widget->dx, rect->y + widget->dy, rect->right + widget->dx,
             rect->bottom + widget->dy, widget->angle, &scratch, &second, &third, 1);
    }

    draw(frame, rect->x, rect->y, rect->right, rect->bottom, widget->angle, &c, &scratch, &second, 0);
}
