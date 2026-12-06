/* shelf-compile-profile: opt_stack */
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
s32 uiTryResolveRadarMobyPosition_Metropolis(s32 arg0, s32 *arg1, s32 *arg2) {
    s32 var_s0;

    *arg1 = 0;
    var_s0 = 0;
    *arg2 = 0;
    if (arg0 >= 0) {
        var_s0 = 1;
        uiRadarProjectMobyPosition_Metropolis(*(s32 *)0x2485DC + (arg0 << 8));
    }
    return var_s0;
}
