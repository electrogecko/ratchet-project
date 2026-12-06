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
f32 func_00475208(f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3, f32 fparg4) {
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f3;

    temp_f1 = fparg0 - fparg1;
    temp_f3 = fparg4 * fparg4;
    temp_f0 = (fparg3 - fparg2) - temp_f1;
    return (temp_f0 * (temp_f3 * fparg4)) + ((temp_f1 - temp_f0) * temp_f3) + ((fparg2 - fparg0) * fparg4) + fparg1;
}
