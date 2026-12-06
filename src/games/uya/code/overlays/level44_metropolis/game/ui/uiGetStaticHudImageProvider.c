/* shelf-compile-profile: g8_opt_stack_nosplit */
typedef unsigned char u8;
typedef int s32;

extern s32 D_001DD150;
extern s32 D_001DD15C;
extern u8 D_00243988[];

s32 *uiGetStaticHudImageProvider_Metropolis(void) {
    if (D_001DD15C == 0) {
        *(u8 **)0x2489E4 = D_00243988;
        D_001DD150 = 1;
        D_001DD15C = 1;
    }
    return &D_001DD150;
}
