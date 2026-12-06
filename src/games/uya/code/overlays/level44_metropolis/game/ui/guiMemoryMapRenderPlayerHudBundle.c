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
s32 guiMemoryMapRenderPlayerHudBundle_Metropolis(s32 arg0, s32 arg1) {
    s32 temp_a1;

    temp_a1 = (arg1 * 0x230) + 0x45E0;
    return guiTextBracketWidgetRenderScaled_Metropolis(arg0 + temp_a1, temp_a1);
}
