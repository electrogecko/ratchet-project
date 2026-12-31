extern unsigned char *D_00242BD0;
extern int *D_002412A0;
extern void guiMemoryMapUpdatePlayerHudBundle_Metropolis(void *hud, int slot);

void uiUpdatePlayerHudBundles_Metropolis(void)
{
    int i;

    if (D_00242BD0) {
        for (i = 0; i < *D_002412A0; ++i)
            guiMemoryMapUpdatePlayerHudBundle_Metropolis(D_00242BD0 + 0x1FCA8, i);
    }
}
