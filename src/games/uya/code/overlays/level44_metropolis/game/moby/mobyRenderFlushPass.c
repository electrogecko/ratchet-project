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
extern u32 D_001DCD98;
extern u8 D_28F920[];

s32 mobyRenderFlushPass_Metropolis(void) {
    s32 var_v0;
    u32 var_v1;

    mobyRenderEmitWorldStateChain_Metropolis();
    mobyRenderUploadVuConstants_Metropolis();
    var_v1 = D_001DCD98;
    if (*(s32 *)0x248624 != 0) {
        mobyRenderFlushOverlayShapeList_Metropolis();
        var_v1 = *(u32 *)0x248628;
    }
    var_v0 = (u32) &D_28F920 < var_v1;
    if (var_v0 != 0) {
        var_v0 = mobyRenderFlushDeferredPacketList_Metropolis();
    }
    return var_v0;
}
