// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D7340

typedef void (*Callback)(void);
extern struct { unsigned char pad[132]; void *block; } D_0025B940;
extern int D_225900[];
extern int D_1A5990[];
extern int D_0024145C;
extern unsigned char *D_001D7340;
extern void *func_11D534(void *dest, int fill, int size);
extern void uiApplyWideLayoutScaleMode_Metropolis(int mode);
extern void *cppPlacementNewReturnBlock_Metropolis(int size, void *block);
extern unsigned char *guiMemoryMapInit_Metropolis(void *block, int size);
extern void func_00469528(void);
extern void func_00469658(void);
extern void uiRenderMissionDefOverlay_Metropolis(void);
extern void uiUpdateHudMemoryMapBundles_Metropolis(void);

void uiInitHudMemoryMap_Metropolis(void)
{
    unsigned char *map;

    func_11D534(D_0025B940.block, 0xcd, 0x40000);

    /* Clear the twelve HUD entries before selecting the layout. */
    D_225900[104] = 0;
    D_225900[105] = 0;
    D_225900[106] = 0;
    D_225900[107] = 0;
    D_225900[108] = 0;
    D_225900[109] = 0;
    D_225900[110] = 0;
    D_225900[111] = 0;
    D_225900[112] = 0;
    D_225900[113] = 0;
    D_225900[114] = 0;
    D_225900[115] = 0;
    uiApplyWideLayoutScaleMode_Metropolis(D_1A5990[0]);

    map = guiMemoryMapInit_Metropolis(cppPlacementNewReturnBlock_Metropolis(
        0x24ee0, D_0025B940.block), 0x40000);
    D_001D7340 = map;

    /* Configuration 501 installs two empty callbacks. */
    if (D_0024145C == 501) {
        *(Callback *)(map + 0x24d9c) = func_00469528;
        *(Callback *)(map + 0x24da0) = func_00469658;
    } else {
        *(Callback *)(map + 0x24d9c) = uiRenderMissionDefOverlay_Metropolis;
        *(Callback *)(map + 0x24da0) = uiUpdateHudMemoryMapBundles_Metropolis;
    }
}
