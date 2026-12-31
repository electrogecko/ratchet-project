// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
typedef struct {
    char pad[64];
    unsigned char mode, left, right, dirty;
    char gap[108];
    int source, volume;
} Mix;
extern Mix D_001FE1A0;
void soundSetBackendMixConfig_Metropolis(int source, int mode, int volume, int left, int right)
{
    D_001FE1A0.source = source;
    if (D_001FE1A0.mode != mode) {
        D_001FE1A0.mode = mode;
        D_001FE1A0.dirty |= 1;
    }
    if (D_001FE1A0.volume != volume) {
        D_001FE1A0.volume = volume;
        D_001FE1A0.dirty |= 4;
    }
    if (D_001FE1A0.left != left || D_001FE1A0.right != right) {
        D_001FE1A0.right = right;
        D_001FE1A0.left = left;
        D_001FE1A0.dirty |= 2;
    }
}

