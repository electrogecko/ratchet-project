/* shelf-compile-profile: g8_opt_stack */

typedef struct {
    char pad0[0x20];
    void *unk20;
    char pad24[0xC];
    int unk30;
} FadeState;

extern float D_001D7564;
extern FadeState D_003B6A60;
extern int D_001D7520;
extern unsigned char D_001D7515;

void levelStreamFadeResetRuntimeDrawState_Metropolis(void) {
    D_001D7564 = 1.0f;
    D_003B6A60.unk20 = &D_001D7520;
    D_003B6A60.unk30 = 1;
    D_001D7515 = 0;
}
