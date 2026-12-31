// shelf-compile-profile: g8_opt_stack_fpu2_ps2eeas_g8

typedef unsigned char u8;
extern u8 D_0024A190[][1120];
extern u8 *vaGetMissionDef_Metropolis(int);
extern struct {
    u8 pad[164];
    u8 settings[8];
} D_1A5990;
extern int D_001A5AB0[][8];
extern int D_001A5A50[][8];
extern float D_242518[];

void cameraReadMissionLookRates_Metropolis(u8 *input, float *yaw, float *pitch)
{
    register u8 *ctx __asm__("$18") = input;
    int player = *(int *)(ctx + 148);
    u8 *slot = D_0024A190[player];
    u8 *state = *(u8 **)(ctx + 112) + 480;
    int index = *(int *)(vaGetMissionDef_Metropolis(player) + 9540);

    if (*(int *)(state + 16) & 1) {
        *yaw = 0.0f;
    } else {
        *yaw = *(float *)(*(u8 **)(slot + 308) + 256);
        if (!D_001A5AB0[D_1A5990.settings[index]][index]) *yaw = -*yaw;
    }

    if (*yaw == 0.0f) {
        if (*(float *)(state + 28) != 0.0f) *yaw = *(float *)(state + 28);
    } else {
        *(float *)(state + 20) = D_242518[*(int *)(ctx + 148)];
    }

    if (*(int *)(state + 16) & 2) {
        /* The disabled path still applies the scripted pitch. */
        *pitch = 0.0f;
        *pitch = *(float *)(state + 36) / 0.69813168f;
    } else {
        *pitch = -*(float *)(*(u8 **)(slot + 308) + 260);
        if (!D_001A5A50[D_1A5990.settings[index]][index]) *pitch = -*pitch;
        if (*pitch == 0.0f) *pitch = *(float *)(state + 36) / 0.69813168f;
    }
}
