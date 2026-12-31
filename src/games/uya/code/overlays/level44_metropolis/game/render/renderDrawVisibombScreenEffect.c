// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D6DF8

typedef struct {
    int height;
    unsigned color;
    unsigned long blend;
} Band;
extern Band *D_001D6DF8;
extern short D_00228700[];
extern void vaVU0_addGSRegister_Metropolis(int, unsigned long);
extern void renderDrawSolidRect_Metropolis(int, int, int, int, unsigned long);

void renderDrawVisibombScreenEffect_Metropolis(void)
{
    int y = 0;
    int height = D_00228700[169];

    if (D_001D6DF8[0].blend)
        vaVU0_addGSRegister_Metropolis(66, D_001D6DF8[0].blend & 0xff000000ffUL);
    if (D_001D6DF8[0].color & 0xff000000)
        renderDrawSolidRect_Metropolis(0, height, 0, D_00228700[168], D_001D6DF8[0].color);

    while (y < height) {
        if (D_001D6DF8[1].blend)
            vaVU0_addGSRegister_Metropolis(66, D_001D6DF8[1].blend & 0xff000000ffUL);
        if (D_001D6DF8[1].color & 0xff000000) {
            int bottom = y + D_001D6DF8[1].height;
            bottom = bottom < height - 1 ? bottom : height - 1;
            renderDrawSolidRect_Metropolis(y, bottom, 0, D_00228700[168], D_001D6DF8[1].color);
        }
        y += D_001D6DF8[1].height;

        if (D_001D6DF8[2].blend)
            vaVU0_addGSRegister_Metropolis(66, D_001D6DF8[2].blend & 0xff000000ffUL);
        if (D_001D6DF8[2].color & 0xff000000) {
            int bottom = y + D_001D6DF8[2].height;
            bottom = bottom < height - 1 ? bottom : height - 1;
            renderDrawSolidRect_Metropolis(y, bottom, 0, D_00228700[168], D_001D6DF8[2].color);
        }
        y += D_001D6DF8[2].height;
    }
}
