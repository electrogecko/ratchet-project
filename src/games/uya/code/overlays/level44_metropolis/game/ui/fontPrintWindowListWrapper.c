// shelf-compile-profile: g8_quadframe_eeas_loop6_g0

extern void fontPrintWindowList_Metropolis(
    float scale, void *window, const void *items, int itemCount,
    int selectedIndex, int textureId, const void *fontData,
    int *outWidth, int *outHeight);

/* The wrapper consumes textureId and fontData from t2 and t3. */
void fontPrintWindowListWrapper_Metropolis(
    float scale, void *window, const void *items, int itemCount,
    int selectedIndex, int effectTexture, const void *context, int textureId,
    const void *fontData, int *outWidth, int *outHeight)
{
    (void)effectTexture;
    (void)context;
    fontPrintWindowList_Metropolis(scale, window, items, itemCount, selectedIndex,
                                   (short)textureId, fontData, outWidth, outHeight);
}
