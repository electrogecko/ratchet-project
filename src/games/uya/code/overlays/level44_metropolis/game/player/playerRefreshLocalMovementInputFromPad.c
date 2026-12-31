// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

#define P_STICK_X         0x0110
#define P_STICK_Y         0x0114
#define P_CONTROL_SCHEME   0x2544
#define P_PAD     0x2534

extern float vaFastArcTan_Metropolis(float dy, float dx);
extern float vecLength3_Metropolis(const float *v);
extern void playerUpdateControlAssistTimer_Metropolis(unsigned char *p);
extern int padMapMaskForControlScheme_Metropolis(int mask, int scheme);
extern float playerMeasureClampedInputVectorLength_Metropolis(
    const unsigned char *p, const float *v);

void playerRefreshLocalMovementInputFromPad_Metropolis(unsigned char *p)
{
    unsigned char *pad;
    unsigned char *buttonPad;
    unsigned char *activityPad;
    unsigned char *analogPad;

    int mask;
    int bits;
    int verticalBits;
    int x;
    int right;
    int y;
    int down;
    float yaw;

    playerUpdateControlAssistTimer_Metropolis(p);

    mask = padMapMaskForControlScheme_Metropolis(4, *(int *)(p + P_CONTROL_SCHEME));
    buttonPad = *(unsigned char **)(p + P_PAD);
    if ((*(int *)(buttonPad + 0x1A0) & mask) == 0) {
        *(short *)(p + 0x0338) = 0;
    }

    activityPad = *(unsigned char **)(p + P_PAD);
    if (*(int *)(activityPad + 0x1D4) != 0) {
        *(int *)(p + 0x0300) = 0;
        *(int *)(p + 0x0304) = *(int *)(p + 0x0304) + 1;
    } else {
        *(int *)(p + 0x0304) = 0;
        *(int *)(p + 0x0300) = *(int *)(p + 0x0300) + 1;
    }

    analogPad = *(unsigned char **)(p + P_PAD);
    *(float *)(p + P_STICK_X) = *(const float *)(analogPad + 0x108);
    *(float *)(p + P_STICK_Y) = -*(const float *)(analogPad + 0x10C);

    *(float *)(p + 0x248C) =
        playerMeasureClampedInputVectorLength_Metropolis(
            p, (const float *)(p + P_STICK_X));

    if (vecLength3_Metropolis((const float *)(p + P_STICK_X)) < 0.25f) {
        pad = *(unsigned char **)(p + P_PAD);
        bits = *(int *)(pad + 0x1B0);

        right = (bits >> 13) & 1;
        x = (bits >> 15) & 1;
        x = right - x;
        *(float *)(p + P_STICK_X) = (float)x;

        verticalBits = *(int *)(pad + 0x1B0);
        down = (verticalBits >> 14) & 1;
        y = (verticalBits & 0x1000) ? (1 - down) : -down;
        *(float *)(p + P_STICK_Y) = (float)y;
    }

    *(float *)(p + 0x2468) = playerMeasureClampedInputVectorLength_Metropolis(
        p, (const float *)(p + P_STICK_X));
    yaw = vaFastArcTan_Metropolis(*(const float *)(p + P_STICK_X),
                                  *(const float *)(p + P_STICK_Y));
    *(float *)(p + 0x246C) = yaw;
}
