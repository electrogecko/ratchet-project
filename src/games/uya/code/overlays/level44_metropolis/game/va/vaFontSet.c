// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001D5D60 D_001D7110 D_001D7114

extern int D_2415D8[2], D_2415E0[2], D_2415E8[2];
extern int D_002415C8, D_002415CC, D_002415D0, D_001D5D60;
extern unsigned char D_3A1100[][64], D_3A1180[][64];
extern unsigned char *D_001D7110, *D_001D7114;

void vaFontSet_Metropolis(int font)
{
    D_002415C8 = D_2415D8[font];
    D_002415CC = D_2415E0[font];
    D_002415D0 = D_2415E8[font];
    D_001D5D60 = font;
    D_001D7110 = D_3A1100[font];
    D_001D7114 = D_3A1180[font];
}
