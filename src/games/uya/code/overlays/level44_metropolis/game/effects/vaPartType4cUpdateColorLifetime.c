/* shelf-compile-profile: g8_opt_stack */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
#ifndef NULL
#define NULL 0
#endif
extern s32 D_001D7E28;

s32 vaPartType4cUpdateColorLifetime_Metropolis(s32 arg0) {
    s32 var_v0;

    mobyDecrementPackedTimerByte_Metropolis(arg0 + 4, D_001D7E28);
    var_v0 = vaFastDecTimeShort_Metropolis(arg0 + 0xA);
    if (var_v0 != 0) {
        var_v0 = vaDeletePart_Metropolis(arg0);
    }
    return var_v0;
}
