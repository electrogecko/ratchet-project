/* shelf-compile-profile: opt_stack */

/* UI Subsystem: HUD Image Provider Frame Resolution
 *
 * uiImageProviderResolveHudTextureFrame_Metropolis:
 *   Resolves a texture animation frame index via hudTextureResolveFrameIndex,
 *   caches the resolved index into the provider object's frame slot at offset +0x08,
 *   and returns whether a valid non-zero frame index was resolved (> 0).
 */

int hudTextureResolveFrameIndex_Metropolis(void *texture, int frame);

int uiImageProviderResolveHudTextureFrame_Metropolis(void *provider, void *texture, int frame);

int uiImageProviderResolveHudTextureFrame_Metropolis(void *provider, void *texture, int frame)
{
    int index = hudTextureResolveFrameIndex_Metropolis(texture, frame);
    *(int *)((char *)provider + 8) = index;
    return (unsigned int)index > 0;
}
