// shelf-compile-profile: g8_opt_stack_noczd_nogcse_norerun_ps2eeas_g8

typedef struct { unsigned int a, b, c, d; } Colors;
typedef struct { float x, y, right, bottom; } Rect;

typedef struct Provider {
    int state;
    struct { int pad[2]; void (*set)(struct Provider *, int); } *ops;
} Provider;

typedef struct Widget {
    int pad[2];
    struct { int pad[8]; void (*getRect)(struct Widget *, int, Rect *, int); } *ops;
    char gap[20];
    float dx, dy;
    unsigned int shadow;
    int rest[3];
    Colors corners;
    unsigned short frame, id;
    unsigned char duration, tick, mode, flags;
    Provider *provider;
} Widget;

extern float D_00245DB8, D_00245DBC;
extern void uiWidgetAdjustRectNoop_Metropolis(Widget *, Rect *);
extern int uiFrameWidgetDrawProviderFrame_Metropolis(Widget *, Rect *);
extern void uiFrameWidgetDrawAtlasFrame_Metropolis(Widget *, Rect *);
extern int uiWidgetHasPackedFlag_Metropolis(Widget *, int);
extern void renderDrawScreenRectOutline_Metropolis(int, int, int, int, int, Colors *);

/* The bottom pair arrives in reverse storage order. */
static inline Colors colors(unsigned int a, unsigned int b, unsigned int d, unsigned int c)
{
    Colors out;

    out.d = d;
    out.a = a;
    out.b = b;
    out.c = c;

    return out;
}

void uiDrawFrameWidget_Metropolis(Widget *w, int context)
{
    Rect rect;
    int hidden = 0;
    unsigned int a = w->corners.a, b = w->corners.b, c = w->corners.c, d = w->corners.d;

    if (w->provider) {
        unsigned char aa = a >> 24, ab = b >> 24, ac = c >> 24, ad = d >> 24;

        switch (w->mode) {
        case 0:
            w->tick = 0;
            break;
        case 4:
            if (++w->tick > w->duration) {
                w->tick = w->duration;
                w->mode = 2;
            }
            goto fade;
        case 2:
            w->provider->ops->set(w->provider, w->frame - 1);
            w->mode = 3;
            /* Fall through to wait for the provider. */
        case 3:
            w->tick = w->duration;
            if ((w->provider->state ^ 2U) == 0U)
                w->mode = 1;
            aa = ab = ac = ad = 0;
            break;
        case 1:
            if (--w->tick == 0) {
                w->mode = 0;
                w->tick = 0;
            }
        fade:
            aa = aa * (w->duration - w->tick) / w->duration;
            ab = ab * (w->duration - w->tick) / w->duration;
            ac = ac * (w->duration - w->tick) / w->duration;
            ad = ad * (w->duration - w->tick) / w->duration;
            break;
        }

        {
            int clear = !aa && !ab && !ac && !ad;

            w->corners.a = ((unsigned int)aa << 24) | (a & 0xffffff);
            w->corners.b = ((unsigned int)ab << 24) | (b & 0xffffff);
            w->corners.c = ((unsigned int)ac << 24) | (c & 0xffffff);
            w->corners.d = ((unsigned int)ad << 24) | (d & 0xffffff);
            hidden = clear;
        }
    }

    w->ops->getRect(w, context, &rect, 1);
    uiWidgetAdjustRectNoop_Metropolis(w, &rect);

    if (!hidden) {
        int draw = 1;

        if (w->frame) {
            if (w->provider)
                draw = uiFrameWidgetDrawProviderFrame_Metropolis(w, &rect);
            else {
                uiFrameWidgetDrawAtlasFrame_Metropolis(w, &rect);
                draw = 0;
            }
        }

        if (draw) {
            Colors col;

            if (uiWidgetHasPackedFlag_Metropolis(w, 64)) {
                register float x __asm__("$f1") = (rect.x + w->dx);

                col.d = col.c = col.b = col.a = w->shadow;
                renderDrawScreenRectOutline_Metropolis(
                    (int)(x * D_00245DB8), (int)((rect.y + w->dy) * D_00245DBC),
                    (int)((rect.right + w->dx) * D_00245DB8), (int)((rect.bottom + w->dy) * D_00245DBC), 0, &col);
            }

            col = colors(w->corners.a, w->corners.b, w->corners.d, w->corners.c);
            renderDrawScreenRectOutline_Metropolis(
                    (int)(rect.x * D_00245DB8), (int)(rect.y * D_00245DBC),
                    (int)(rect.right * D_00245DB8), (int)(rect.bottom * D_00245DBC), 0, &col);
        }
    }

    if (w->provider) {
        w->corners.a = a;
        w->corners.b = b;
        w->corners.c = c;
        w->corners.d = d;
    }
}
