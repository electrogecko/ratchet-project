// shelf-compile-profile: g8_opt_stack_viewportlayout_ps2eeas_g8
// shelf-hoist-only: D_001D7AA8

typedef struct { // 0x154
    /* 0x000 */ char pad[336];
    /* 0x150 */ short width;
    /* 0x152 */ short height;
} Display;

typedef struct { // 0x28
    /* 0x000 */ float left;
    /* 0x004 */ float right;
    /* 0x008 */ float top;
    /* 0x00c */ float bottom;
    /* 0x010 */ float width;
    /* 0x014 */ float height;
    /* 0x018 */ float x;
    /* 0x01c */ float y;
    /* 0x020 */ int mode;
    /* 0x024 */ float scale;
} Layout;

typedef struct { // 0x26c
    /* 0x000 */ char pad[176];
    /* 0x0b0 */ float scale;
    /* 0x0b4 */ char pad1[236];
    /* 0x1a0 */ float x;
    /* 0x1a4 */ float y;
    /* 0x1a8 */ char pad2[104];
    /* 0x210 */ float w;
    /* 0x214 */ float h;
    /* 0x218 */ float w4;
    /* 0x21c */ float h4;
    /* 0x220 */ char pad3[32];
    /* 0x240 */ int left;
    /* 0x244 */ int right;
    /* 0x248 */ int top;
    /* 0x24c */ int bottom;
    /* 0x250 */ char pad4[24];
    /* 0x268 */ int mode;
} Render;

extern Display D_00228700;
extern Layout D_003A0EC0[];
extern Render D_00259980;
extern int D_00240480, D_00240484, D_00240488, D_0024048C;
extern int D_00240490, D_00240494, D_00240498, D_0024049C;
extern int D_00241298, D_00243340[], D_001D7AA8;
extern void uiPropertySetDefaultScalePair_Metropolis(float, float);
extern void vaSetScissor_Metropolis(int, int, int, int);
extern void renderRefreshProjectionScalars_Metropolis(void);
extern void gfxUpdateTerrainLodDistances_Metropolis(int);

void renderApplyViewportLayout_Metropolis(int index)
{
    Layout *layout = &D_003A0EC0[index];
    Render *r;
    int x, y, cx, cy, left, right, top, bottom;

    D_00240480 = D_00228700.width * layout->width;
    D_00240484 = D_00228700.height * layout->height;
    uiPropertySetDefaultScalePair_Metropolis(D_00240480, D_00240484);

    x = D_00228700.width * (layout->x + 0.5f);
    y = D_00228700.height * (layout->y + 0.5f);
    D_00240488 = x;
    D_0024048C = y;

    /* Bias each center before subtracting the two half extents. */
    cx = x + 2048;
    cy = y + 2048;
    __asm__ ("" : "+r"(cx));
    __asm__ ("" : "+r"(cy));
    D_00240490 = (cx - (D_00228700.width >> 1) - (D_00240480 >> 1)) << 4;
    D_00240494 = (cy - (D_00228700.height >> 1) - (D_00240484 >> 1)) << 4;
    D_00240498 = D_00240490 + (D_00240480 << 4);
    D_0024049C = D_00240494 + (D_00240484 << 4);

    /* The scissor includes both endpoints. */
    right = (int)(D_00228700.width * layout->right) - 1;
    bottom = (int)(D_00228700.height * layout->bottom) - 1;
    left = D_00228700.width * layout->left;
    top = D_00228700.height * layout->top;
    r = &D_00259980;
    r->left = left;
    r->right = right;
    r->top = top;
    r->bottom = bottom;
    vaSetScissor_Metropolis(left, right, top, bottom);

    r->w = D_00228700.width * (layout->width * 0.5f);
    r->h = D_00228700.height * (layout->height * 0.5f);
    r->w4 = r->w * 4.f;
    r->h4 = r->h * 4.f;
    r->x = D_00228700.width * layout->x + 2048.f;
    r->y = D_00228700.height * layout->y + 2048.f;
    r->mode = layout->mode;
    r->scale *= layout->scale;
    renderRefreshProjectionScalars_Metropolis();

    D_001D7AA8 = D_00243340[D_00241298];
    gfxUpdateTerrainLodDistances_Metropolis(0);
}
