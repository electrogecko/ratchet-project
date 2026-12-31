typedef struct {
    char pad[9540];
    int index;
} Player;

typedef struct { char data[2896]; } Bundle;

typedef struct {
    char pad[6304];
    Bundle bundles[4];
} Hud;

extern int D_00241298, *D_002412A0;
extern struct { char pad[0x1fca8]; Hud hud; } *D_00242BD0;
extern int D_001DADE4, D_001DADE8;
extern int D_003A18A0[][7];
extern Player *vaGetMissionDef_Metropolis(int);
extern void guiPlayerHudBundleUpdateOscillatingIconLayout_Metropolis(Bundle *);
extern void guiPlayerHudBundleRenderMissionDef_Metropolis(Bundle *);
extern unsigned guiPlayerHudBundleGetPrimaryAlpha_Metropolis(Bundle *);
extern void guiPlayerHudBundleDrawPlayerStatusOverlay_Metropolis(Hud *, int, int, int, unsigned);

static inline Hud *getHud(void)
{
    Hud *hud = &D_00242BD0->hud;
    __asm__ ("" : "+r"(hud));
    return hud;
}

int uiRenderMissionDefHudCallback_Metropolis(void)
{
    int i;
    int baseOffset;
    int stride;
    Player *player = vaGetMissionDef_Metropolis(D_00241298);

    if (*D_002412A0 > 1) {
        for (i = 0; i < 4; ++i)
            guiPlayerHudBundleUpdateOscillatingIconLayout_Metropolis(&getHud()->bundles[i]);
    }

    {
        register Hud *hud __asm__("$2") = (Hud *)D_00242BD0;
        register int index __asm__("$5") = D_00241298;

        /* Reload the active view after updating the four layouts. */
        __asm__ ("" : "+r"(index));
        stride = sizeof(Bundle);
        baseOffset = 0x1fca8;
        __asm__ ("" : "+r"(index));
        hud = (Hud *)((char *)hud + baseOffset);
        __asm__ ("" : "+r"(hud));
        guiPlayerHudBundleRenderMissionDef_Metropolis(
            (Bundle *)((char *)hud + 6304 + index * stride));
    }

    if (!D_003A18A0[player->index][0] && *D_002412A0 == 1) {
        Hud *hud = (Hud *)((char *)D_00242BD0 + baseOffset);
        unsigned alpha = guiPlayerHudBundleGetPrimaryAlpha_Metropolis(
            (Bundle *)((char *)hud + 6304 + D_00241298 * stride));
        guiPlayerHudBundleDrawPlayerStatusOverlay_Metropolis(
            hud, D_00241298, D_001DADE4, D_001DADE8, alpha >> 24);
    }
    return 0;
}
