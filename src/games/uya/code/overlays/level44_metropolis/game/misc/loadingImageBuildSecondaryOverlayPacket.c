// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
extern char D_0022CA30[];
extern int D_00241608, D_0024160C, D_00241630, D_00241604;
extern void loadingGifEmitFramebufferSpriteSetup_Metropolis(char **, int, int, int, int, int, int, int);
extern void loadingGifEmitFramebufferBars_Metropolis(char **, int);
extern void loadingGifEmitFramebufferMask_Metropolis(char **, int, int, int, int, int, int, int, unsigned int);
extern void loadingGifEmitTextureSetupAndFullscreenQuad_Metropolis(char **, int, int, int, int, int, int);

void loadingImageBuildSecondaryOverlayPacket_Metropolis(void)
{
    char *p = D_0022CA30;
    loadingGifEmitFramebufferSpriteSetup_Metropolis(&p, D_00241608, D_0024160C, D_00241608 >> 6, 0, 0, (D_00241608 + 1) << 4, (D_0024160C + 1) << 4);
    loadingGifEmitFramebufferBars_Metropolis(&p, 1);
    loadingGifEmitFramebufferMask_Metropolis(&p, D_00241608, D_0024160C, D_00241608 >> 6, 0, 0, (D_00241608 + 1) << 4, (D_0024160C + 1) << 4, 0x00FF82FFU);
    loadingGifEmitTextureSetupAndFullscreenQuad_Metropolis(&p, D_00241630, 0x100, 0x100, 0, 1, 0x80);
    D_00241604 = p - D_0022CA30;
}
