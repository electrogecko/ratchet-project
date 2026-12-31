// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct {
    unsigned char pad[164];
    unsigned char scheme[4];
} Config;

extern Config D_001A5990;

int padMapMaskForControlScheme_Metropolis(int mask, int player)
{
    if (D_001A5990.scheme[player]) {
        switch (mask) {
        case 64: return 68;
        case 4: return 1;
        case 8: return 2;
        }
    }
    return mask;
}
