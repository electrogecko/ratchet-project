/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef short s16;
typedef int s32;

extern u8 D_249A80[][0x80];

void playerSoundSilencePatternGroup_Metropolis(s32 a0, u8 *a1) {
    s32 idx = 0;
    if (a1 != 0) {
        u8 v1 = *(u8 *)(a1 + 0x557);
        if (v1 == 0xFF) return;
        idx = (*(u8 *)(a1 + 0x54C) << 2) + v1;
    }
    {
        u8 *entry = D_249A80[idx];
        s32 i;
        for (i = 7; i >= 0; i--) {
            if (*(u8 *)(entry + 1) != 0) {
                *(u8 *)(entry + 1) = 0;
                *(s16 *)(entry + 6) = 0;
            }
            entry += 0x10;
        }
    }
}
