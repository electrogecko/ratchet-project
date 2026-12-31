// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
// shelf-hoist-only: D_001DD808

typedef struct {
    char pad[20];
    unsigned short index, count;
    char tail[7];
    unsigned char flags;
} Tie;

extern Tie *D_00249064, *D_00249068, *D_002490B8[], *D_002490C8[];
extern int D_0025B954[], D_002B8F00[], *D_002412A0;
extern int D_00249074, *D_0024909C, D_00249090, D_00249094, D_001DD808;
extern int D_002490E8[], D_002490F8[], D_00249108[];

void ResetTieLightingCache_Metropolis(void)
{
    register Tie *tie __asm__("$5");
    int i;

    D_00249074 = D_0025B954[0];
    D_0024909C = D_002B8F00;
    D_00249090 = 0;
    D_00249094 = 0;
    D_001DD808 = 0;

    for (tie = D_00249064; tie != D_00249068; tie++) {
        tie->count = 0;
        tie->index = 65535;
        tie->flags = 255;
    }

    if (*D_002412A0 > 1) {
        for (i = 0; i < *D_002412A0; i++) {
            Tie *viewTie;

            D_002490E8[i] = 0;
            D_002490F8[i] = 0;
            D_00249108[i] = 0;

            for (viewTie = D_002490B8[i]; viewTie != D_002490C8[i]; viewTie++) {
                viewTie->count = 0;
                viewTie->index = 65535;
                viewTie->flags = 255;
            }
        }
    }
}
