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
void streamCopyDisableCallbacks_Metropolis(void) {
    *(s32 *)0x2492A8 = 0;
}
