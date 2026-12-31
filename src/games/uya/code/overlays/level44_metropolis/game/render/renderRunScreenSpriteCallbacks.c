// shelf-compile-profile: g64_opt_stack_eeas_loop6_g0

typedef void (*RenderCallback)(void *arg);

extern int renderScreenSpriteCallbackCount_Metropolis;
extern RenderCallback renderScreenSpriteCallbackFuncs_Metropolis[4];
extern void *renderScreenSpriteCallbackArgs_Metropolis[4];

void renderRunScreenSpriteCallbacks_Metropolis(void)
{
    int i;

    for (i = 0; i < renderScreenSpriteCallbackCount_Metropolis; ++i)
        renderScreenSpriteCallbackFuncs_Metropolis[i](
            renderScreenSpriteCallbackArgs_Metropolis[i]);
}
