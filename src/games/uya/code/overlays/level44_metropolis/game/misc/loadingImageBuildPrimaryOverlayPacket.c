// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D5D98 D_001DA4B8
extern char D_0022B590[];
extern int D_00241610, D_00241628, D_00241624, D_002415FC;
extern int D_001D5D98, D_001DA4B8;
extern void loadingGifEmitScaledSprite_Metropolis(char **, int, int, int, int, int, int);
extern void loadingGifEmitTilePair256_Metropolis(char **, int, int);
extern void loadingGifEmitTextureSetupAndFullscreenQuad_Metropolis(char **, int, int, int, int, int, int);

void loadingImageBuildPrimaryOverlayPacket_Metropolis(void)
{
    char *p = D_0022B590;
    loadingGifEmitScaledSprite_Metropolis(&p, D_00241610, 0x40, 0x40, D_00241628, 0x80, 0x80);
    loadingGifEmitScaledSprite_Metropolis(&p, D_00241628, 0x80, 0x80, D_00241624, 0x100, 0x100);
    loadingGifEmitTilePair256_Metropolis(&p, D_00241624, D_001D5D98);
    loadingGifEmitTextureSetupAndFullscreenQuad_Metropolis(&p, D_00241624, 0x100, 0x100, 1, 0, D_001DA4B8);
    D_002415FC = p - D_0022B590;
}
