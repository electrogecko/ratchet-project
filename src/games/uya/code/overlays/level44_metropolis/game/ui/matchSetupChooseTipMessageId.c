// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

extern void func_139328(unsigned char *clock);
extern void func_19D640(unsigned int seed);
extern int randomIntMod_Metropolis(int count);
extern struct {
    int reserved[93];
    int shown[6];
} D_001FC830;
extern struct {
    unsigned char pad[384];
    int mode;
    unsigned char rest[18];
    signed char teams, option;
} *D_002417C0;

int matchSetupChooseTipMessageId_Metropolis(void)
{
    unsigned char clock[16];
    unsigned int stamp;

    func_139328(clock);
    stamp = ((unsigned int)clock[1] << 24) | (clock[2] << 16) | (clock[3] << 8) | clock[5];
    func_19D640(stamp ^ *(volatile unsigned int *)0x10000800);

    /* Each ruleset gets one introductory tip before the random pool. */
    switch (D_002417C0->mode) {
    case 0:
        if (!D_002417C0->teams) {
            if (!D_001FC830.shown[0]) {
                D_001FC830.shown[0] = 1;
                return 6366;
            }
        } else if (!D_001FC830.shown[1]) {
            D_001FC830.shown[1] = 1;
            return 6367;
        }
        break;
    case 1:
        if (!D_002417C0->teams) {
            if (!D_001FC830.shown[2]) {
                D_001FC830.shown[2] = 1;
                return 6368;
            }
        } else if (!D_001FC830.shown[3]) {
            D_001FC830.shown[3] = 1;
            return 6369;
        }
        break;
    case 2:
        if (D_002417C0->option) {
            if (!D_001FC830.shown[4]) {
                D_001FC830.shown[4] = 1;
                return 6370;
            }
        } else if (!D_001FC830.shown[5]) {
            D_001FC830.shown[5] = 1;
            return 6371;
        }
        break;

    }
    return 6372 + randomIntMod_Metropolis(36);
}
