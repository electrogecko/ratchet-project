// shelf-compile-profile: g8_opt_stack_widgetframe_ps2eeas_g8

typedef struct { // 0x10
    /* 0x00 */ int pad[2];
    /* 0x08 */ int w;
    /* 0x0c */ int h;
} Texture;

typedef struct Provider { // 0x08
    /* 0x00 */ int type;
    /* 0x04 */ Texture *(**methods)(struct Provider *);
} Provider;

typedef struct { // 0x54
    /* 0x00 */ char pad[32];
    /* 0x20 */ float dx;
    /* 0x24 */ float dy;
    /* 0x28 */ unsigned int shadow;
    /* 0x2c */ float angle;
    /* 0x30 */ char spare[8];
    /* 0x38 */ unsigned int color;
    /* 0x3c */ char tail[20];
    /* 0x50 */ Provider *provider;
} Widget;

extern float D_00245DB8, D_00245DBC;
extern int uiWidgetHasPackedFlag_Metropolis(void *, int);
extern unsigned long levelTextureBuildScratchFrameTex_Metropolis(Texture *);
extern void renderDrawUiTexturedRect_Metropolis(int, int, int, int, int, int, int, int,
        unsigned long, unsigned long, float);

static inline void draw(Texture *texture, float x, float y, float w, float h,
        unsigned int color, float angle)
{
    int du = texture->w;
    int dv = texture->h;
    unsigned long tex = levelTextureBuildScratchFrameTex_Metropolis(texture);

    renderDrawUiTexturedRect_Metropolis(x * D_00245DB8, y * D_00245DBC,
        w * D_00245DB8, h * D_00245DBC, 0, 0, du, dv, color, tex, angle);
}

int uiFrameWidgetDrawProviderFrame_Metropolis(Widget *widget, float *rect)
{
    Provider *p = widget->provider;
    unsigned int color;
    Texture *tex;
    int mismatch = p->type ^ 2;

    __asm__ ("" : "+r"(mismatch));
    if (!mismatch) {
        color = widget->color;

        if (uiWidgetHasPackedFlag_Metropolis(widget, 64)) {
            float dx = widget->dx;
            float dy = widget->dy;
            unsigned int shadow = widget->shadow;
            float x, y, right, bottom;

            tex = p->methods[6](p);
            x = rect[0] + dx;
            y = rect[1] + dy;
            right = rect[2] + dx;
            bottom = rect[3] + dy;
            draw(tex, x, y, right - x, bottom - y, shadow, widget->angle);
        }

        tex = p->methods[6](p);
        {
            register float x __asm__("$f21") = rect[0];
            register float y __asm__("$f22") = rect[1];
            register float bottom __asm__("$f23") = rect[3];
            register float right __asm__("$f20") = rect[2];

            draw(tex, x, y, right - x, bottom - y, color, widget->angle);
        }
    }
    return 0;
}
