// shelf-compile-profile: g8_ps2eeas

typedef unsigned int u128 __attribute__((mode(TI)));
typedef int s32;
typedef float f32;

void func_004B8010(char *a0, unsigned int a1, void *a2)
{
    switch (a1) {
    case 3:
        *(s32 *)(a0 + 0xC) = *(s32 *)a2;
        break;
    case 0:
        *(u128 *)(a0 + 0x40) = *(u128 *)a2;
        break;
    case 1:
        *(u128 *)(a0 + 0x50) = *(u128 *)a2;
        break;
    case 2:
        *(f32 *)(a0 + 0x8) = *(f32 *)a2;
        break;
    case 4:
        *(s32 *)(a0 + 0x10) = *(s32 *)a2;
        break;
    case 5:
        *(void **)(a0 + 0x14) = a2;
        break;
    case 6:
        *(s32 *)(a0 + 0x18) = *(s32 *)a2;
        break;
    }
}
