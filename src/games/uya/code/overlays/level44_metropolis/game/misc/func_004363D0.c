/* shelf-compile-profile: shared */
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
f32 func_004363D0(f32 fparg0, f32 fparg1, f32 fparg2) {
    return (fparg0 * (1.0f - fparg2)) + (fparg1 * fparg2);
}
