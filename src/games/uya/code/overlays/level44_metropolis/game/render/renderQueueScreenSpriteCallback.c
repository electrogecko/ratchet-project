// shelf-compile-profile: g64_opt_stack_eeas_loop6_g0

typedef void (*RenderCallback)(void *arg);

extern int renderScreenSpriteCallbackCount_Metropolis;
extern RenderCallback renderScreenSpriteCallbackFuncs_Metropolis[4];
extern void *renderScreenSpriteCallbackArgs_Metropolis[4];

void renderQueueScreenSpriteCallback_Metropolis(
    RenderCallback callback, void *arg)
{
    int index = renderScreenSpriteCallbackCount_Metropolis;

    if (index < 4) {
        renderScreenSpriteCallbackFuncs_Metropolis[index] = callback;
        renderScreenSpriteCallbackArgs_Metropolis[index] = arg;
        renderScreenSpriteCallbackCount_Metropolis = index + 1;
    }
}
