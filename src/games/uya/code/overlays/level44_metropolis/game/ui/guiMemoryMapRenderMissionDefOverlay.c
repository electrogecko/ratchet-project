// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001D5A08

extern float D_259980[];
extern int D_001D5A08;
extern unsigned char *D_00242BD0;
extern void renderRefreshProjectionScalars_Metropolis(void);
extern void *vaGetMissionDef_Metropolis(int slot);

void guiMemoryMapRenderMissionDefOverlay_Metropolis(void)
{
    unsigned char *out;
    float saved = D_259980[44];

    D_259980[44] = 0.62f;
    renderRefreshProjectionScalars_Metropolis();
    vaGetMissionDef_Metropolis(D_001D5A08);

    out = D_00242BD0;
    *(int *)(out + 0x24da4) = 0;
    *(int *)(out + 0x24da8) = 0;
    D_259980[44] = saved;
    renderRefreshProjectionScalars_Metropolis();
}
