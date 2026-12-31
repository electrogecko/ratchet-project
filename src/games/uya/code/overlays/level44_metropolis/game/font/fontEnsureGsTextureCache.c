// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D710C D_001D7110 D_001D7114 D_001D7108 D_001D5D60

typedef struct {
    unsigned char palettes, textures, pad[46];
    unsigned char palMode[16], texMode[16];
    short sizes[16][2];
    int palOffset[16], texOffset[16];
} Font;

extern int D_001D710C, D_001D7110, D_001D7114, D_001D7108, D_001D5D60;
extern int D_00248048;
extern Font *D_002415D8[2];
extern int D_003A1180[][16], D_003A1100[][16];
extern int vaLoadPalToGs_Metropolis(void *, int);
extern int vaLoadTexToGs_Metropolis(void *, int, int, int);
extern void vaFontSet_Metropolis(int);

void fontEnsureGsTextureCache_Metropolis(void)
{
    int i, j;

    if (D_001D710C == D_00248048 && D_001D7110 && D_001D7114 && !D_001D7108)
        return;

    D_001D710C = D_00248048;
    D_001D7108 = 0;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < D_002415D8[i]->palettes; j++) {
            Font *font = D_002415D8[i];
            D_003A1180[i][j] = vaLoadPalToGs_Metropolis(
                (char *)font + font->palOffset[j], font->palMode[j] == 20 ? 20 : 19);
        }
        for (j = 0; j < D_002415D8[i]->textures; j++) {
            Font *font = D_002415D8[i];
            D_003A1100[i][j] = vaLoadTexToGs_Metropolis(
                (char *)font + font->texOffset[j], font->sizes[j][0], font->sizes[j][1],
                font->texMode[j] == 20 ? 20 : 19);
        }
    }

    vaFontSet_Metropolis(D_001D5D60);
}
