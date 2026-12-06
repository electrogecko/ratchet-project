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
s32 func_19D650();                                  /* extern */

s32 randomIntRangeInclusive_Metropolis(s32 arg0, s32 arg1) {
    return (func_19D650() % (s32) ((arg1 - arg0) + 1)) + arg0;
}
