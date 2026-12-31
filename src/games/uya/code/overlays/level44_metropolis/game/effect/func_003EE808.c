// shelf-compile-profile: g8_opt_stack_ps2eeas

extern unsigned char D_259980[];
extern void renderRefreshProjectionScalars_Metropolis(void);

void func_003EE808(unsigned char *state, float scale)
{
    unsigned char *p = D_259980;

    *(int *)(state + 76) = 30;
    *(float *)(state + 72) = scale;

    *(float *)(p + 568) = 255.0f;
    *(float *)(p + 556) = scale * 1024.0f * 0.4f;
    *(float *)(p + 572) = 100.0f;
    *(int *)(p + 552) = 0;
    *(int *)(p + 592) = 255;
    *(int *)(p + 596) = 255;
    *(int *)(p + 600) = 255;
    renderRefreshProjectionScalars_Metropolis();
}
