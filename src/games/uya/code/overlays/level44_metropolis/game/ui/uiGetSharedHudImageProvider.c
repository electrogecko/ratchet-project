/* shelf-compile-profile: g8_opt_stack_nosplit */
typedef unsigned char u8;
typedef int s32;

extern s32 D_001DD138;
extern s32 D_001DD144;
extern u8 D_002439E8[];

s32 *uiGetSharedHudImageProvider_Metropolis(void) {
    if (D_001DD144 == 0) {
        *(u8 **)0x2489CC = D_002439E8;
        D_001DD138 = 1;
        D_001DD144 = 1;
        *(s32 *)0x2489D0 = 0;
    }
    return &D_001DD138;
}
