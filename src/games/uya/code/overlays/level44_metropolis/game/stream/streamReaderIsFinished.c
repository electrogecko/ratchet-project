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
s32 func_143370(s32);                               /* extern */

s32 streamReaderIsFinished_Metropolis(s32 arg0) {
    s32 var_v0;

    var_v0 = 0;
    if (streamReaderGetProducedByteCount_Metropolis() == 0) {
        var_v0 = func_143370(arg0) != 0;
    }
    return var_v0;
}
