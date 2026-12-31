// shelf-compile-profile: g8_opt_stack_fpu2_ps2eeas_g8
// shelf-hoist-only: D_001D5A08

typedef struct {
    char pad[20688];
    float *edges[4];
    float *corners[4];
} Hud;
extern int guiGetWideScaleFlag_Metropolis(void);
extern void guiSetWideScaleFlag_Metropolis(int flag);
extern int guiGetWideLayoutScaleMode_Metropolis(void);
extern void renderRefreshProjectionScalars_Metropolis(void);
/* EE passes color in a1 independently of the five FP arguments. This
   call site schedules color before width and height. */
extern void drawBracketPart(float *anim, float x, float y, int color,
                            float width, float height, float angle)
    __asm__("guiDrawAnimAtFrame_Metropolis");
extern int D_001D5A08, D_00241298, g_splitScreenLast;
extern void *D_00242BD0;
extern float D_259980[];

void guiDrawHudBracketCorners_Metropolis(Hud *hud, float top, float bottom, float left, float right, unsigned int opacity, unsigned int rgb)
{
    register unsigned int alpha __asm__("$17") = opacity;
    int wide = guiGetWideScaleFlag_Metropolis();
    float inset;
    float saved, scale, frame, x0, x1;
    register float vertical __asm__("$f21");

    /* Retail restores wide scaling only when the map is present. */
    guiSetWideScaleFlag_Metropolis(0);
    if (D_00242BD0) {
        saved = D_259980[44];
        D_259980[44] = 0.62f;
        renderRefreshProjectionScalars_Metropolis();

        frame = (bottom - top - 26.0f) / 112.0f;
        frame = frame * 0.31100002f + 0.0375f;
        scale = 1.0f;
        switch (g_splitScreenLast) {
        case 0: break;
        case 1: scale = 1.5f; break;
        case 2:
        case 3: scale = 2.0f; break;
        }
        vertical = guiGetWideLayoutScaleMode_Metropolis() == 1 ? 0.9f : 1.0f;
        vertical *= scale;
        inset = 16.0f;
        alpha <<= 24;
        alpha |= rgb;

        /* Runtime GP - 0x6ea8 is the same index as D_00241298. */
        drawBracketPart(hud->edges[D_001D5A08], left, top, alpha, -scale, vertical, frame);
        drawBracketPart(hud->edges[D_00241298], right, top, alpha, scale, vertical, frame);

        frame = (right - left - 150.0f) / 306.0f;
        frame = frame * 0.43300003f + 0.102f;
        x0 = left + inset;
        x1 = right - inset;
        drawBracketPart(hud->corners[D_00241298], x0, top, alpha, -scale, scale, frame);
        drawBracketPart(hud->corners[D_00241298], x1, top, alpha, scale, scale, frame);
        drawBracketPart(hud->corners[D_00241298], x0, bottom, alpha, -scale, -scale, frame);
        drawBracketPart(hud->corners[D_00241298], x1, bottom, alpha, scale, -scale, frame);

        D_259980[44] = saved;
        renderRefreshProjectionScalars_Metropolis();
        guiSetWideScaleFlag_Metropolis(wide);
    }
}
