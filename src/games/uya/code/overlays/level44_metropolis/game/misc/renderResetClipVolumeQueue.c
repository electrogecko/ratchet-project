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
extern u8 D_259360[];

s32 renderResetClipVolumeQueue_Metropolis(void) {
    s32 temp_v0;

    temp_v0 = memFill32_Metropolis(&D_259360, 0, 0x600);
    *(s32 *)0x2480FC = 0;
    return temp_v0;
}
