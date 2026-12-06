/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef int s32;

extern u8 D_386820[];

void func_003F7AD0(u8 *moby)
{
    u8 *pvar = *(u8 **)(moby + 0x68);
    int row;

    if (*(s32 *)(pvar + 0x64) != -1) {
        moby[0x94] = (u8)*(s32 *)(pvar + 0x64);
        row = *(s32 *)(pvar + 0x68) * 96;
        *(s32 *)((D_386820 + row) + *(s32 *)(pvar + 0x64) * 4) = 0;
    }
}
