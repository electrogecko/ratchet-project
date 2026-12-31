// shelf-compile-profile: g32_opt_stack_ps2eeas_g32
// shelf-hoist-only: D_001D7F90 D_1D7F80 D_1D7F70 D_001D7EF8 D_001D7F40 D_1D7F58 D_1D7F48 D_001D7F08

extern int uiGetActiveGroupIndex_Metropolis(void);
extern int vaFastDecTimeInt_Metropolis(int *timer);
extern int vaWidgetSetVisible_Metropolis(int id, int visible);
extern int vaWidgetSetScale_Metropolis(int id, float x, float y);
extern int vaWidgetSetFrameContainerFlags_Metropolis(int id, int mask, int enabled);
extern int vaWidgetSetColor_Metropolis(int id, int color);
extern int *D_002412A0;
extern int D_001D7F90[4];
extern int D_1D7F80[4];
extern float D_1D7F70[4];
extern int D_001D7EF8[4];
extern unsigned char D_001D7F40[4];
extern int D_1D7F58[4];
extern float D_1D7F48[4];
extern unsigned char D_001D7F08[4];

void uiUpdatePlayerStatusHud_Metropolis(void)
{
    int group = uiGetActiveGroupIndex_Metropolis();

    vaFastDecTimeInt_Metropolis(&D_001D7F90[group]);
    if (!D_001D7F90[group]) {
        vaWidgetSetVisible_Metropolis(0x20019, 0);
        vaWidgetSetVisible_Metropolis(0x2001A, 0);
    }

    if (D_1D7F80[group]) {
        float scale;

        vaFastDecTimeInt_Metropolis(&D_1D7F80[group]);
        if (*D_002412A0 != 1) {
            if (*D_002412A0 == 2)
                scale = 0.45f;
            else
                scale = 0.332f;
        } else {
            scale = 0.234f;
        }
        vaWidgetSetScale_Metropolis(0x2000F, 0.0240000002f, scale * D_1D7F70[group]);
        vaWidgetSetVisible_Metropolis(0x2000C, 1);
    } else {
        vaWidgetSetVisible_Metropolis(0x2000C, 0);
    }

    if (D_001D7EF8[group]) {
        /* The active group is queried again for the display flag only. */
        if (D_001D7F40[uiGetActiveGroupIndex_Metropolis()]) {
            vaWidgetSetFrameContainerFlags_Metropolis(0x2000B, 1, 1);
            vaWidgetSetFrameContainerFlags_Metropolis(0x20005, 1, 0);
            vaWidgetSetColor_Metropolis(0x2000B, D_1D7F58[group]);
            vaWidgetSetScale_Metropolis(0x2000B, D_1D7F48[group] * 0.19f, 0.04f);
        } else {
            vaWidgetSetFrameContainerFlags_Metropolis(0x2000B, 1, 0);
            vaWidgetSetFrameContainerFlags_Metropolis(0x20005, 1, 1);
        }
        D_001D7EF8[group]--;
    } else {
        vaWidgetSetVisible_Metropolis(0x20001, 0);
        D_001D7F08[group] = 1;
    }
}
