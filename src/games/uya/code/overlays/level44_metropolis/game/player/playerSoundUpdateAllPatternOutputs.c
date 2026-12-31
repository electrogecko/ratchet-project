// shelf-compile-profile: g32_opt_stack_eeas_loop6_g32
// shelf-hoist-only: D_1D6C58

typedef struct {
    unsigned char bytes[0x5C0];
} Controller;

extern Controller D_225900[8];
extern int D_1D6C58[8];
extern unsigned char D_1A5A3E[];
extern int playerSoundTickPatternGroup_Metropolis(int *result, unsigned char *controller);

void playerSoundUpdateAllPatternOutputs_Metropolis(void)
{
    int result[2];
    int i;

    for (i = 0; i < 8; i++) {
        unsigned char *pad = D_225900[i].bytes;

        if (pad[0x558]) {
            playerSoundTickPatternGroup_Metropolis(result, pad);
            if (!D_1A5A3E[i])
                continue;

            D_1D6C58[i] += result[0];
            if (D_1D6C58[i] > 255) {
                D_1D6C58[i] -= 255;
                pad[0x188] = 1;
            } else {
                pad[0x188] = 0;
            }
            pad[0x189] = *(unsigned char *)&result[1];
        } else {
            pad[0x188] = 0;
            pad[0x189] = 0;
        }
    }
}
