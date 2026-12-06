/* shelf-compile-profile: g8_o1_opt_stack */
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
extern s32 D_001D710C;

s32 fontInvalidateGsTextureCache_Metropolis(void) {
    s32 temp_v0;

    temp_v0 = *(s32 *)0x248048 - 1;
    D_001D710C = temp_v0;
    return temp_v0;
}
