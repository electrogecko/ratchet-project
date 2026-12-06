/* shelf-compile-profile: opt_stack */
typedef unsigned int u32;

int func_00194DB8(u32, int, int, int, int, u32);

int streamScratchInit_Metropolis(u32 *s, u32 a1, u32 a2, u32 a3)
{
    int r;

    s[13] = a1;
    s[16] = a2;
    s[0] = 0;
    s[1] = a3;
    s[12] = 0;
    s[14] = 0;
    s[15] = 0;
    s[17] = 0;
    s[20] = 0;
    s[22] = 0;
    s[23] = 0;
    if (a3 == 2) {
        s[19] = 0x6000;
    } else if (a3 == 3) {
        s[19] = 0x400;
    } else {
        s[19] = 0xc000;
    }
    r = func_00194DB8(s[19], 0x1000, 0x400, 0, 2, s[1]);
    s[18] = r;
    if (r < 0) {
        return 0;
    }
    return 1;
}
