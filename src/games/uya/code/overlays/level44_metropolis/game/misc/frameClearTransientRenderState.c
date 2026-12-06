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
extern s32 D_001DC850;

void frameClearTransientRenderState_Metropolis(void) {
    *(s32 *)0x248088 = 0;
    *(s32 *)0x248090 = 0;
    *(s32 *)0x248094 = 0;
    *(s32 *)0x24808C = 0;
    *(s32 *)0x2480B8 = 0;
    D_001DC850 = 0;
}
